#include "metrics.h"

Metrics compute_metrics(const std::vector<std::shared_ptr<Process>> &procs, int totalTime, const std::vector<int> &busyPerCore){
    Metrics m;
    m.totalTime = totalTime;
    int cores = (int)busyPerCore.size();
    m.perCoreUtil.resize(cores);
    long long sumBusy = 0;
    for(int i=0;i<cores;i++){
        m.perCoreUtil[i] = (double)busyPerCore[i] / (double) (totalTime > 0 ? totalTime : 1) * 100.0;
        sumBusy += busyPerCore[i];
    }
    m.cpuUtil = (double)sumBusy / (double)(cores * (totalTime > 0 ? totalTime : 1)) * 100.0;
    double sumWait=0, sumTurn=0, sumResp=0;
    for(auto &p: procs){
        int turnaround = (p->finishTime >= 0 ? p->finishTime - p->arrival : 0);
        sumTurn += turnaround;
        sumWait += p->waitingTime;
        int resp = (p->startTime>=0) ? (p->startTime - p->arrival) : 0;
        sumResp += resp;
    }
    int n = (int)procs.size();
    if(n>0){
        m.avgWaiting = sumWait / n;
        m.avgTurnaround = sumTurn / n;
        m.avgResponse = sumResp / n;
    }
    return m;
}
