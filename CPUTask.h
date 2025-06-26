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
    CPUTask(double targetCpuPercent, int Duration);
    void Run();
private:
    std::vector<std::thread> workers;
    std::atomic<bool> running{false};
    int getSystemCPUCount();
    void workerthread(int Duration);
};



#endif //CPUTASK_H
