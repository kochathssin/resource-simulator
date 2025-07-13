//
// Created by kocha on 5/29/2025.
//

#ifndef CPUTASK_H
#define CPUTASK_H
#include <atomic>
#include <thread>
#include <vector>


class CPUTask {
public:
    double targetCpuPercent;
    int duration;
    bool cycles;
    CPUTask(double targetCpuPercent, int duration, bool cycles);
    void run();
private:
    std::vector<std::thread> workers;
    void workerthread(int duration);
    int getSystemCPUCount();
};



#endif //CPUTASK_H
