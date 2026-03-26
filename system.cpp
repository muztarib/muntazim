#include "system.h"
#include "metrics.h"
#include <algorithm>
#include <iostream>
#include <unordered_map>


System::System(int _cores, int io_devices, std::unique_ptr<Scheduler> sched, int rr_q)
: CORES(_cores), IO_DEVICES(io_devices), scheduler(std::move(sched)), rr_quantum(rr_q), logger("log.txt"){
    if(CORES < 1) CORES = 1;
    if(IO_DEVICES < 1) IO_DEVICES = 1;
    cores.resize(CORES);
    coreRemaining.resize(CORES, 0);
    busyPerCore.resize(CORES, 0);
    ioDevices.resize(IO_DEVICES);
}


void System::loadProcesses(const std::vector<std::shared_ptr<Process>> &plist){
    allProcesses = plist;

    for(auto &p : allProcesses) {
        p->initBurst();
        p->inReady = false;
        p->running = false;
    }
}

bool System::allDone() const {
    for(auto &p: allProcesses) if(!p->isFinished()) return false;
    return true;
}

void System::handleArrivals(int time){
    for(auto &p: allProcesses){
        if(p->arrival == time){
            if(p->currentIsCPU()){
                scheduler->addProcess(p, time);
                logger.log(time, p->pid + " arrived and added to ReadyQueue");
            } else {

                bool assigned = false;
                for(int i=0;i<IO_DEVICES;i++){
                    if(!ioDevices[i]){
                        ioDevices[i] = std::make_pair(p, p->remainingBurstTime);
                        logger.log(time, p->pid + " arrived and assigned to I/O" + std::to_string(i) + " (I/O burst " + std::to_string(p->remainingBurstTime) + ")");
                        assigned = true; break;
                    }
                }
                if(!assigned){
                    ioWaitQueue.push_back(p);
                    logger.log(time, p->pid + " arrived and queued for I/O (all devices busy)");
                }
            }
        }
    }
}

void System::advanceIO(int time){

    for(int i=0;i<IO_DEVICES;i++){
        if(ioDevices[i]){
            auto &pr = ioDevices[i].value();
            pr.second -= 1;
            if(pr.second <= 0){
                auto p = pr.first;
                ioDevices[i].reset();
                p->moveToNextBurst();
                if(p->isFinished()){
                    p->finishTime = time;
                    logger.log(time, p->pid + " completed all bursts");
                } else {
                    scheduler->addProcess(p, time);
                    logger.log(time, p->pid + " I/O completed and returned to ReadyQueue");
                }
            }
        }
    }
    for(int i=0;i<IO_DEVICES && !ioWaitQueue.empty(); ++i){
        if(!ioDevices[i]){
            auto p = ioWaitQueue.front(); ioWaitQueue.pop_front();
            ioDevices[i] = std::make_pair(p, p->remainingBurstTime);
            logger.log(time, p->pid + " -> I/O" + std::to_string(i) + " (I/O burst " + std::to_string(p->remainingBurstTime) + ")");
        }
    }
}

void System::advanceCPU(int time){
    for(int i=0;i<CORES;i++){
        if(cores[i]){
            auto p = cores[i].value();
            p->remainingBurstTime -= 1;
            p->totalCpuExecuted += 1;
            busyPerCore[i] += 1;
            coreRemaining[i] = p->remainingBurstTime;

            if(p->quantumRemaining > 0) p->quantumRemaining -= 1;

            if(p->remainingBurstTime <= 0){
                logger.log(time, std::string("CPU") + std::to_string(i) + " -> " + p->pid + " finished CPU burst");
                p->running = false;
                cores[i].reset(); coreRemaining[i] = 0;

                p->moveToNextBurst();
                if(p->isFinished()){
                    p->finishTime = time;
                    logger.log(time, p->pid + " completed all bursts");
                } else {

                    bool assigned = false;
                    for(int j=0;j<IO_DEVICES;j++){
                        if(!ioDevices[j]){
                            ioDevices[j] = std::make_pair(p, p->remainingBurstTime);
                            logger.log(time, p->pid + " -> I/O" + std::to_string(j) + " (I/O burst " + std::to_string(p->remainingBurstTime) + ")");
                            assigned = true; break;
                        }
                    }
                    if(!assigned){
                        ioWaitQueue.push_back(p);
                        logger.log(time, p->pid + " queued for I/O (all devices busy)");
                    }
                }
            } else {

                RR_Scheduler* rrptr = dynamic_cast<RR_Scheduler*>(scheduler.get());
                if(rrptr){
                    if(p->quantumRemaining == 0 && p->currentIsCPU() && p->remainingBurstTime > 0){

                        p->running = false;
                        cores[i].reset(); coreRemaining[i] = 0;
                        scheduler->addProcess(p, time);
                        contextSwitches++;
                        logger.log(time, p->pid + " preempted on CPU" + std::to_string(i) + " (quantum expired)");
                    }
                }
            }
        }
    }
}

void System::dispatchCPUs(int time){

    bool isPreemptivePriorityOrSRTF = (dynamic_cast<SRTF_Scheduler*>(scheduler.get()) != nullptr)
                                      || (dynamic_cast<Priority_Scheduler*>(scheduler.get()) != nullptr);

    if(isPreemptivePriorityOrSRTF){

        for(int i=0;i<CORES;i++){
            if(cores[i]){
                auto p = cores[i].value();
                if(!p->inReady){
                    scheduler->addProcess(p, time);
                }
            }
        }


        auto chosen = scheduler->pickProcesses(CORES);


        std::unordered_map<std::string, std::shared_ptr<Process>> chosenMap;
        for(auto &p : chosen) chosenMap[p->pid] = p;


        for(int i=0;i<CORES;i++){
            if(cores[i]){
                auto cur = cores[i].value();
                if(chosenMap.find(cur->pid) == chosenMap.end()){

                    cur->running = false;
                    cores[i].reset(); coreRemaining[i] = 0;
                    contextSwitches++;
                    logger.log(time, cur->pid + " preempted from CPU" + std::to_string(i));
                } else {

                    chosenMap.erase(cur->pid);
                }
            }
        }


        for(int i=0;i<CORES && !chosenMap.empty(); ++i){
            if(!cores[i]){
                auto it = chosenMap.begin();
                auto p = it->second;
                chosenMap.erase(it);
                p->running = true;
                p->inReady = false;
                if(p->startTime < 0) p->startTime = time;
                p->waitingTime += (time - p->lastEnqueuedTime);

                RR_Scheduler* rrptr = dynamic_cast<RR_Scheduler*>(scheduler.get());
                if(rrptr) p->quantumRemaining = std::min(rrptr->quantum, p->remainingBurstTime);
                cores[i] = p;
                coreRemaining[i] = p->remainingBurstTime;
                contextSwitches++;
                logger.log(time, std::string("CPU") + std::to_string(i) + " <- " + p->pid + " (CPU burst " + std::to_string(p->remainingBurstTime) + ")");
            }
        }

    } else {

        int freeCores = 0;
        for(int i=0;i<CORES;i++) if(!cores[i]) freeCores++;
        if(freeCores <= 0) return;
        auto chosen = scheduler->pickProcesses(freeCores);
        int idx = 0;
        for(int i=0;i<CORES && idx < (int)chosen.size(); ++i){
            if(!cores[i]){
                auto p = chosen[idx++];
                p->running = true;
                p->inReady = false;
                if(p->startTime < 0) p->startTime = time;
                p->waitingTime += (time - p->lastEnqueuedTime);
                // RR quantum if applicable
                RR_Scheduler* rrptr = dynamic_cast<RR_Scheduler*>(scheduler.get());
                if(rrptr) p->quantumRemaining = std::min(rrptr->quantum, p->remainingBurstTime);
                cores[i] = p;
                coreRemaining[i] = p->remainingBurstTime;
                contextSwitches++;
                logger.log(time, std::string("CPU") + std::to_string(i) + " <- " + p->pid + " (CPU burst " + std::to_string(p->remainingBurstTime) + ")");
            }
        }
    }
}

void System::run(){
    int time = 0;

    while(!allDone()){

        handleArrivals(time);


        advanceIO(time);


        dispatchCPUs(time);


        advanceCPU(time);


        time++;

    }


    Metrics m = compute_metrics(allProcesses, time, busyPerCore);
    std::cout<<"===== CPU Scheduling Simulation Summary =====\n";
    std::cout<<"Total Simulation Time: "<<time<<"\n";
    int completed = 0; for(auto &p: allProcesses) if(p->isFinished()) completed++;
    std::cout<<"Processes Completed: "<<completed<<"\n";
    std::cout<<"Context Switches: "<<contextSwitches<<"\n";
    std::cout<<"CPU Utilization: "<<m.cpuUtil<<"%\n";
    std::cout<<"Average Waiting Time: "<<m.avgWaiting<<"\n";
    std::cout<<"Average Turnaround Time: "<<m.avgTurnaround<<"\n";
    for(size_t i=0;i<m.perCoreUtil.size();i++){
        std::cout<<"Core "<<i<<" Util: "<<m.perCoreUtil[i]<<"%\n";
    }
    logger.log(time, "All processes completed. The simulation ended.");
}
