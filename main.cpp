#include <iostream>
#include <memory>
#include <string>
#include "parser.h"
#include "scheduler.h"
#include "system.h"

int main(){
    std::cout<<"Multi-Core CPU Scheduler Simulator\n";
    std::cout<<"Choose algorithm:\n1) FCFS\n2) SRTF (preemptive)\n3) Priority (preemptive)\n4) Round Robin (RR)\n";
    int choice = 0;
    while(true){
        std::cout<<"Enter choice (1-4): ";
        std::cin>>choice;
        if(choice >=1 && choice <=4) break;
    }

    std::string csvpath, spec;
    std::cout<<"Enter path to processes.csv: ";
    std::cin >> csvpath;
    std::cout<<"Enter path to spec.txt: ";
    std::cin >> spec;

    int cores=4, ios=1;
    parse_os_spec(spec, cores, ios);
    auto procs = parse_processes_csv(csvpath);
    if(procs.empty()){
        std::cout<<"No processes parsed. Exiting.\n";
        return 1;
    }

    std::unique_ptr<Scheduler> sched;
    int quantum = 4;
    if(choice==1) sched = std::make_unique<FCFS_Scheduler>();
    else if(choice==2) sched = std::make_unique<SRTF_Scheduler>();
    else if(choice==3) sched = std::make_unique<Priority_Scheduler>();
    else if(choice==4){
        std::cout<<"Enter RR quantum (integer > 0): ";
        std::cin >> quantum;
        if(quantum <= 0) quantum = 4;
        sched = std::make_unique<RR_Scheduler>(quantum);
    }

    System sim(cores, ios, std::move(sched), quantum);
    sim.loadProcesses(procs);
    sim.run();

    return 0;
}
