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
    int Duration;
    bool cycles;
    CPUTask(double targetCpuPercent, int Duration, bool cycles);
    void Run();
private:
    std::vector<std::thread> workers;
    void workerthread(int Duration);
    double GetMaxFlops();
    int getSystemCPUCount();
};



#endif //CPUTASK_H
