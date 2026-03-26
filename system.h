#ifndef SYSTEM_H
#define SYSTEM_H

#include <vector>
#include <memory>
#include <optional>
#include <deque>
#include <unordered_map>
#include "process.h"
#include "scheduler.h"
#include "logger.h"

class System {
public:
    System(int cores, int io_devices, std::unique_ptr<Scheduler> sched, int rr_quantum = 4);
    void loadProcesses(const std::vector<std::shared_ptr<Process>> &plist);
    void run();
private:
    int CORES;
    int IO_DEVICES;
    std::unique_ptr<Scheduler> scheduler;
    int rr_quantum;

    std::vector<std::optional<std::shared_ptr<Process>>> cores; // running processes
    std::vector<int> coreRemaining; // remaining time on core's current CPU burst
    std::vector<int> busyPerCore;

    std::vector<std::optional<std::pair<std::shared_ptr<Process>, int>>> ioDevices;
    std::deque<std::shared_ptr<Process>> ioWaitQueue;

    std::vector<std::shared_ptr<Process>> allProcesses;
    Logger logger;
    int contextSwitches = 0;

    void handleArrivals(int time);
    void advanceIO(int time);
    void advanceCPU(int time);
    void dispatchCPUs(int time);
    bool allDone() const;
};

#endif