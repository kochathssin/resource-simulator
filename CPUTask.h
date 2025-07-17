//
// Created by kocha on 5/29/2025.
//

#ifndef CPUTASK_H
#define CPUTASK_H
#include <thread>
#include <vector>

/**
* @class CPUTask
* @brief Generates controlled computation workload for CPU simulation
* can run in two modes:
* Cycle mode: computes for the specified percentage of the duration and sleeps during the rest. In this case the sleep phase begins first.
* Thread mode: generates and pins compute threads to a specified number of the available CPU cores for parallel load. This mode works correctly only on Windows platforms.
*/
class CPUTask {
public:
    double targetCpuPercent; //Target CPU Load percentage (0-100)
    int duration; //Task Duration in secondes
    bool cycles; //True for cycles mode, false for thread mode
    /**
    * @brief Constructs a CPU task.
    * @param targetCpuPercent Desired CPU load percentage (0-100).
    * @param duration Duration in seconds.
    * @param cycles If true, uses cycle mode; if false, uses thread mode.
    */
    CPUTask(double targetCpuPercent, int duration, bool cycles);

    /**
    * @brief Runs the CPU load Task.
    */
    void run();
private:
    std::vector<std::thread> workers; //Worker threads for thred mode
    /**
    * @brief Worker thread function for CPU intensive computation
    * @param durationms Duration in milliseconds
    */
    void workerthread(int durationms);
    /**
    * @brief Gets system CPU core count, works correctly only on Windows platforms
    * @return Number of CPU cores if the simulation is running on a Windows platform and 8 for other platforms.
    */
    int getSystemCPUCount();
};

#endif //CPUTASK_H
