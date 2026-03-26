#include "process.h"
#include <numeric>

Process::Process(const std::string &pid_, int arrival_, int pr_){
    pid = pid_;
    arrival = arrival_;
    priority = pr_;
    inReady = false;
    running = false;
    currentBurstIndex = 0;
    remainingBurstTime = 0;
    quantumRemaining = 0;
}

void Process::initBurst(){
    if(currentBurstIndex < (int)bursts.size()){
        remainingBurstTime = bursts[currentBurstIndex].length;
    } else {
        remainingBurstTime = 0;
    }
    totalCpuTime = 0;
    for(auto &b: bursts) if(b.type == BurstType::CPU) totalCpuTime += b.length;
}

bool Process::isFinished() const { return currentBurstIndex >= (int)bursts.size(); }

bool Process::currentIsCPU() const {
    if(isFinished()) return false;
    return bursts[currentBurstIndex].type == BurstType::CPU;
}

int Process::currentRemaining() const { return remainingBurstTime; }

void Process::moveToNextBurst(){
    currentBurstIndex++;
    if(currentBurstIndex < (int)bursts.size()) remainingBurstTime = bursts[currentBurstIndex].length;
    else remainingBurstTime = 0;

    inReady = false;
    running = false;
    quantumRemaining = 0;
}
