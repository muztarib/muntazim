#ifndef PROCESS_H
#define PROCESS_H

#include <string>
#include <vector>

enum class BurstType { CPU, IO };
struct Burst { BurstType type; int length; };

class Process {
public:
  std::string pid;
  int arrival = 0;
  int priority = 0; // lower number = higher priority
  std::vector<Burst> bursts;

  int currentBurstIndex = 0;
  int remainingBurstTime = 0; // remaining time of current burst

  // bookkeeping flags
  bool inReady = false;   // true if currently in ready set
  bool running = false;   // true if currently assigned to a core


  int startTime = -1;
  int finishTime = -1;
  int waitingTime = 0;
  int lastEnqueuedTime = -1;
  int totalCpuExecuted = 0;
  int totalCpuTime = 0;


  int quantumRemaining = 0;

  Process() = default;
  Process(const std::string &pid_, int arrival_, int pr_);

  void initBurst();
  bool isFinished() const;
  bool currentIsCPU() const;
  int currentRemaining() const;
  void moveToNextBurst();
};

#endif