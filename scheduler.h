#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <memory>
#include <vector>
#include <deque>
#include <set>
#include <string>
#include "process.h"


class Scheduler {
public:
    virtual ~Scheduler() = default;
    virtual void addProcess(std::shared_ptr<Process> p, int currentTime) = 0;

    virtual std::vector<std::shared_ptr<Process>> pickProcesses(int n) = 0;
    virtual bool empty() const = 0;

    virtual int readyCount() const = 0;
};

// FCFS scheduler
class FCFS_Scheduler : public Scheduler {
public:
    std::deque<std::shared_ptr<Process>> q;
    void addProcess(std::shared_ptr<Process> p, int currentTime) override;
    std::vector<std::shared_ptr<Process>> pickProcesses(int n) override;
    bool empty() const override { return q.empty(); }
    int readyCount() const override { return (int)q.size(); }
};

// RR scheduler
class RR_Scheduler : public Scheduler {
public:
    std::deque<std::shared_ptr<Process>> q;
    int quantum = 4;
    RR_Scheduler(int q_ = 4) : quantum(q_) {}
    void addProcess(std::shared_ptr<Process> p, int currentTime) override;
    std::vector<std::shared_ptr<Process>> pickProcesses(int n) override;
    bool empty() const override { return q.empty(); }
    int readyCount() const override { return (int)q.size(); }
};


struct SRTFKey {
    int remaining;
    int arrival;
    std::string pid;
    bool operator<(const SRTFKey& o) const {
        if(remaining != o.remaining) return remaining < o.remaining;
        if(arrival != o.arrival) return arrival < o.arrival;
        return pid < o.pid;
    }
};
class SRTF_Scheduler : public Scheduler {
public:

    std::multiset<std::pair<SRTFKey, std::shared_ptr<Process>>> setReady;
    void addProcess(std::shared_ptr<Process> p, int currentTime) override;
    std::vector<std::shared_ptr<Process>> pickProcesses(int n) override;
    bool empty() const override { return setReady.empty(); }
    int readyCount() const override { return (int)setReady.size(); }
};


struct PrioKey {
    int pr;
    int arrival;
    std::string pid;
    bool operator<(const PrioKey& o) const {
        if(pr != o.pr) return pr < o.pr;
        if(arrival != o.arrival) return arrival < o.arrival;
        return pid < o.pid;
    }
};
class Priority_Scheduler : public Scheduler {
public:
    std::multiset<std::pair<PrioKey, std::shared_ptr<Process>>> setReady;
    void addProcess(std::shared_ptr<Process> p, int currentTime) override;
    std::vector<std::shared_ptr<Process>> pickProcesses(int n) override;
    bool empty() const override { return setReady.empty(); }
    int readyCount() const override { return (int)setReady.size(); }
};

#endif
