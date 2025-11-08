//
// Created by kocha on 5/7/2025.
//
#pragma main
#include "JsonParsers.h"
#include "MemoryAllocator.h"
#include "IOTasks.h"
#include <iostream>
#include <fstream>
#include "CPUTask.h"
#include <chrono>

int main() {
    //Parse configuration file
    JsonParsers parser;
    json config = parser.parseConfig("config.json");

    std::cout << "Starting ...\n";

    //check for workflows and tasks existance in config
    if (config.contains("workflows") && config["workflows"].contains("tasks")) {
        auto tasks = config["workflows"]["tasks"];
        std::cout << "Found " << tasks.size() << " tasks.\n";

        // Process each Task in the workflow
        for (auto &task: tasks) {
            std::string taskname = task["name"];
            std::vector<std::string> inputFiles = task["inputFiles"];
            std::vector<std::string> outputFiles = task["outputFiles"];

            // Initialization of logging file for I/O operations
            std::ofstream tracking(taskname + "IO.csv", std::ios::trunc);
            tracking.close();

            //I/O Task Simulation
            for (int i = 0; i < task["I/Ospecifcs"].size(); i++) {
                int time = task["I/Ospecifcs"][i]["time"]; // Duration in seconds
                // Parse read/write Transfer rates, which can be a single value or an array.
                const auto &rdTR = task["I/Ospecifcs"][i]["rdTR"];
                const auto &wrtTR = task["I/Ospecifcs"][i]["wrtTR"];
                std::vector<size_t> readTR;
                std::vector<size_t> writeTR;
                if (rdTR.is_array()) {
                    readTR = rdTR.get<std::vector<size_t> >();
                } else {
                    readTR.push_back(rdTR);
                }
                if (wrtTR.is_array()) {
                    writeTR = wrtTR.get<std::vector<size_t> >();
                } else {
                    writeTR.push_back(wrtTR);
                }
                // Execute I/O simulation
                IOTasks IOSim(taskname, time, inputFiles, outputFiles, readTR, writeTR);
                IOSim.execute();
                readTR.clear();
                writeTR.clear();
            }
            // Clean up output files after I/O simulation
            for (std::string file: outputFiles) {
                std::ofstream clean(file, std::ios::trunc);
                clean.close();
            }

            //Memory allocation Simuation
            MemoryAllocator memManager;

            std::ofstream filing(taskname + ".csv", std::ios::trunc);
            filing << "size" << "," << "time\n";
            auto start = std::chrono::high_resolution_clock::now();
            for (int i = 0; i < task["memory"].size(); i++) {
                size_t memorySize = task["memory"][i]["size"]; // Size in MB
                int time = task["memory"][i]["time"]; // Duration in seconds
                bool linear = task["memory"][i]["linear"]; // Linear allocation flag

                std::chrono::duration<double> startallocationtime;
                startallocationtime = std::chrono::high_resolution_clock::now() - start;
                memManager.writeToFile(filing, memManager.getCurrentTotalSize(), startallocationtime.count());
                memManager.logMemoryOperation(taskname, memorySize * 1024 * 1024);
                //Show memory allocation start in Console
                memManager.setLinear(linear); // Set linear flag
                memManager.excuteAllocation(memorySize * 1024 * 1024); // Execute Memory allocation
                // Calculate Timing and wait if necessary
                std::chrono::duration<double> elapsedtime;
                elapsedtime = std::chrono::high_resolution_clock::now() - start;
                auto allocationtime = elapsedtime - startallocationtime;

                if ((!linear) || (allocationtime.count() < time))
                    memManager.waitForTime(
                        (time - allocationtime.count()) * 1000);

                elapsedtime = std::chrono::high_resolution_clock::now() - start;
                allocationtime = elapsedtime - startallocationtime;
                std::cout << "Finished allocation in: " << allocationtime.count() << "seconds\n";
                memManager.writeToFile(filing, memorySize * 1024 * 1024, elapsedtime.count());
            }

            filing.close();
            memManager.cleanup();

            //CPU Workload Simulation
            for (int i = 0; i < task["CPUWork"].size(); i++) {
                double CPUpercent = task["CPUWork"][i]["intensity"]; // CPU utilization percentage
                int time = task["CPUWork"][i]["time"]; // Duration in seconds
                bool cycles = task["CPUWork"][i]["cycles"]; // cycles flag

                std::cout << "Running CPU Task with " + std::to_string(CPUpercent) + "Percent intensity for " +
                        std::to_string(time) + "s.\n";
                // Execute CPU Task
                CPUTask task(CPUpercent, time, cycles);
                task.run();
            }
        }
    }

    std::cout << "Simulation Finished.\n";

    return 0;
}
