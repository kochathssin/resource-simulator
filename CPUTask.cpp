//
// Created by kocha on 5/29/2025.
//

#include "CPUTask.h"
#include <chrono>
#include <thread>
#include <cmath>
#include <iostream>
#include <windows.h>


CPUTask::CPUTask(double targetCpuPercent, int Duration, bool cycles): targetCpuPercent(targetCpuPercent),
                                                                      Duration(Duration), cycles(cycles) {}

void CPUTask::Run() {
    auto start = std::chrono::high_resolution_clock::now();
    if (cycles) {
        this->workerthread((Duration * 1000));
    } else {
        for (int i = 0; i < round(targetCpuPercent * getSystemCPUCount() / 100); ++i) {
            workers.emplace_back([this, i]() {
                DWORD_PTR affinityMask = 1 << i;
                SetThreadAffinityMask(GetCurrentThread(), affinityMask);
                this->workerthread(Duration);
            });
        }
        for (auto &worker: workers) {
            worker.join();
        }
        workers.clear();
    }
    std::this_thread::sleep_for(std::chrono::milliseconds((int) ((1 - targetCpuPercent / 100) * Duration * 1000)));
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;
    std::cout << "CPU Task completed in:" << diff.count() << "s!" << std::endl;
}

void CPUTask::workerthread(int Durationms) {
    auto start = std::chrono::high_resolution_clock::now();
    auto end = start + std::chrono::milliseconds(Durationms);
    double maxflops = this->GetMaxFlops();
    double settedflops = maxflops * targetCpuPercent / 100;
    double sleeptime = (1 / settedflops) - (1 / maxflops);

    while (std::chrono::high_resolution_clock::now() < end) {
        volatile double dummy = 0;
        for (int i = 0; i < 10000; ++i) {
            dummy += std::sin(i) + cos(i) + std::sqrt(i);
            std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(sleeptime * 1000)));
        }
    }
}

int CPUTask::getSystemCPUCount() {
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    return sysInfo.dwNumberOfProcessors;
}

double CPUTask::GetMaxFlops() {
    int i = 0;
    volatile double dummy = 0;
    auto start = std::chrono::high_resolution_clock::now();
    while (i < 5) {
        dummy += std::sin(i) + cos(i) + std::sqrt(i);
        i++;
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;
    return 10 / diff.count();
}
