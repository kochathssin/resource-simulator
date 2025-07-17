//
// Created by kocha on 5/29/2025.
//

#include "CPUTask.h"
#include <chrono>
#include <thread>
#include <cmath>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

CPUTask::CPUTask(double targetCpuPercent, int duration, bool cycles): targetCpuPercent(targetCpuPercent),
                                                                      duration(duration), cycles(cycles) {
}

void CPUTask::run() {
    auto start = std::chrono::high_resolution_clock::now();
    int sleeptime;
    if (cycles) {
        sleeptime = duration * std::round(1000 * (100 - targetCpuPercent) / 100);
        std::this_thread::sleep_for(
            std::chrono::milliseconds((int) std::round(sleeptime)));
        this->workerthread(((int) std::round(duration * 1000 - sleeptime)));
    } else {
#ifdef _WIN32
        for (int i = 0; i < round(targetCpuPercent * getSystemCPUCount() / 100); ++i) {
            workers.emplace_back([this, i]() {
                DWORD_PTR affinityMask = 1 << i;
                SetThreadAffinityMask(GetCurrentThread(), affinityMask);
                this->workerthread(duration * 1000);
            });
        }
#else
                workers.emplace_back([this]() {
                this->workerthread(duration * 1000);
            });
        std::cout << "thread mode is unavailable on this platform!\n";
#endif
        for (auto &worker: workers) {
            worker.join();
        }
        workers.clear();
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;
    std::cout << "CPU Task completed in:" << diff.count() << "s!" << std::endl;
}

void CPUTask::workerthread(int durationms) {
    auto start = std::chrono::high_resolution_clock::now();
    auto end = start + std::chrono::milliseconds(durationms);

    while (std::chrono::high_resolution_clock::now() < end) {
        volatile double dummy = 0;
        for (int i = 0; i < 10000; ++i) {
            dummy += std::sin(i) + std::cos(i) + std::sqrt(i);
        }
    }
}

int CPUTask::getSystemCPUCount() {
#ifdef _WIN32
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    return sysInfo.dwNumberOfProcessors;
#else
    return 8;
#endif
}
