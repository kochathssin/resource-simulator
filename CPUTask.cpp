//
// Created by kocha on 5/29/2025.
//

#include "CPUTask.h"
#include <chrono>
#include <thread>
#include <cmath>
#include <iostream>
#include <windows.h>


CPUTask::CPUTask(double targetCpuPercent, int Duration): targetCpuPercent(targetCpuPercent), Duration(Duration) {}

void CPUTask::Run() {
    running = true;
    auto start = std::chrono::high_resolution_clock::now();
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
    running = false;
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;
    std::cout << "CPU Task completed in:" << diff.count() << "s!" << std::endl;
}

void CPUTask::workerthread(int Duration) {
    auto start = std::chrono::high_resolution_clock::now();
    auto end = start + std::chrono::seconds(Duration);
    while (std::chrono::high_resolution_clock::now() < end) {
        volatile double dummy = 0;
        for (int i = 0; i < 10000; ++i) {
            dummy += std::sin(i)+cos(i)+std::sqrt(i);
        }
    }
}

int CPUTask::getSystemCPUCount() {
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    return sysInfo.dwNumberOfProcessors;
}
