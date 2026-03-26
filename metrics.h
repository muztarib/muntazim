#ifndef METRICS_H
#define METRICS_H

#include <vector>
#include <memory>
#include "process.h"

struct Metrics {
    int totalTime = 0;
    int contextSwitches = 0;
    double cpuUtil = 0.0;
    std::vector<double> perCoreUtil;
    double avgWaiting = 0.0;
    double avgTurnaround = 0.0;
    double avgResponse = 0.0;
};

Metrics compute_metrics(const std::vector<std::shared_ptr<Process>> &procs, int totalTime, const std::vector<int> &busyPerCore);

#endif
