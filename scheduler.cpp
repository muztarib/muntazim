#include "scheduler.h"
#include <algorithm>

// FCFS
void FCFS_Scheduler::addProcess(std::shared_ptr<Process> p, int currentTime){
    if(p->inReady) return;
    p->inReady = true;
    p->lastEnqueuedTime = currentTime;
    q.push_back(p);
}

std::vector<std::shared_ptr<Process>> FCFS_Scheduler::pickProcesses(int n){
    std::vector<std::shared_ptr<Process>> out;
    while(!q.empty() && (int)out.size() < n){
        auto p = q.front(); q.pop_front();
        p->inReady = false;
        out.push_back(p);
    }
    return out;
}

// RR
void RR_Scheduler::addProcess(std::shared_ptr<Process> p, int currentTime){
    if(p->inReady) return;
    p->inReady = true;
    p->lastEnqueuedTime = currentTime;
    q.push_back(p);
}

std::vector<std::shared_ptr<Process>> RR_Scheduler::pickProcesses(int n){
    std::vector<std::shared_ptr<Process>> out;
    while(!q.empty() && (int)out.size() < n){
        auto p = q.front(); q.pop_front();
        p->inReady = false;
        out.push_back(p);
    }
    return out;
}

// SRTF
void SRTF_Scheduler::addProcess(std::shared_ptr<Process> p, int currentTime){
    if(p->inReady) return;
    SRTFKey key{ p->remainingBurstTime, p->arrival, p->pid };
    setReady.insert({ key, p });
    p->inReady = true;
    p->lastEnqueuedTime = currentTime;
}

std::vector<std::shared_ptr<Process>> SRTF_Scheduler::pickProcesses(int n){
    std::vector<std::shared_ptr<Process>> out;
    while(!setReady.empty() && (int)out.size() < n){
        auto it = setReady.begin();
        auto p = it->second;
        setReady.erase(it);
        p->inReady = false;
        out.push_back(p);
    }
    return out;
}

// Priority
void Priority_Scheduler::addProcess(std::shared_ptr<Process> p, int currentTime){
    if(p->inReady) return;
    PrioKey key{ p->priority, p->arrival, p->pid };
    setReady.insert({ key, p });
    p->inReady = true;
    p->lastEnqueuedTime = currentTime;
}

std::vector<std::shared_ptr<Process>> Priority_Scheduler::pickProcesses(int n){
    std::vector<std::shared_ptr<Process>> out;
    while(!setReady.empty() && (int)out.size() < n){
        auto it = setReady.begin();
        auto p = it->second;
        setReady.erase(it);
        p->inReady = false;
        out.push_back(p);
    }
    return out;
}
