//
// Created by kocha on 5/7/2025.
//

#pragma main
#include "JsonParsers.h"
#include "MemoryAllocator.h"
#include "IOTasks.h"
#include <iostream>
#include <fstream>
#include <bits/ostream.tcc>
#include "CPUTask.h"
#include <chrono>

/*
std::mutex cout_mutex;
void safe_cout(const std::string& message){
    std::lock_guard<std::mutex> lock(cout_mutex);
    std::cout <<  message << std::endl;
}*/

int main() {
    JsonParsers parser;
    json config = parser.parseConfig("config.json");

    std::cout << "Starting ...\n";

    if (config.contains("workflows") && config["workflows"].contains("tasks")) {
        auto tasks = config["workflows"]["tasks"];
        std::cout << "Found " << tasks.size() << " tasks.\n";
        std::this_thread::sleep_for(std::chrono::seconds(1));

        for (auto &task: tasks) {
            std::string taskname = task["name"];
            std::vector<std::string> inputFiles = task["inputFiles"];
            std::vector<std::string> outputFiles = task["outputFiles"];

            //std::vector<std::thread> taskThreads;

            std::ofstream tracking(taskname + "IO.csv", std::ios::trunc);
            std::ofstream readBandwidthLog(taskname + "readBandwidth.csv", std::ios::trunc);
            std::ofstream writeBandwidthLog(taskname + "writeBandwidth.csv", std::ios::trunc);

            tracking.close();
            readBandwidthLog.close();
            writeBandwidthLog.close();

            // I/O Operations Thread
            //if (task.contains("I/Ospecifcs") && !task["I/Ospecifcs"].empty()) {
            //taskThreads.emplace_back([&task, taskname, inputFile, outputFile]() {
            for (int i = 0; i < task["I/Ospecifcs"].size(); i++) {
                size_t memorySize = task["I/Ospecifcs"][i]["size_limit"];
                int time = task["I/Ospecifcs"][i]["time"];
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
                if (time > 2 || time == 0) time = time - (i - 1) * 2;
                IOTasks IOSim(taskname, memorySize, time, inputFiles, outputFiles, readTR, writeTR);
                IOSim.excute();
                readTR.clear();
                //readTR.shrink_to_fit();
                writeTR.clear();
                //writeTR.shrink_to_fit();
            }
            for (std::string file: outputFiles) {
                std::ofstream clean(file, std::ios::trunc);
                clean.close();
            }
            // });
            //}

            // RAM Thread
             //if (task.contains("memory") && !task["memory"].empty()) {
                 //taskThreads.emplace_back([&task, taskname]() {
                     MemoryAllocator memManager;

                     std::ofstream filing(taskname + ".csv", std::ios::trunc);
                     filing <<"size" << "," << "time\n";
                     auto start = std::chrono::high_resolution_clock::now();
                     for (int i = 0; i < task["memory"].size(); i++) {
                         size_t memorySize = task["memory"][i]["size"];
                         int time = task["memory"][i]["time"];
                         bool linear = task["memory"][i]["linear"];
                         if (time > 4 || time == 0) {
                             time = time - (i - 1) * 4;
                         }
                         std::chrono::duration<double> startallocationtime;
                         startallocationtime = std::chrono::high_resolution_clock::now() - start;
                         memManager.writeToFile(filing, memManager.getCurrentTotalSize(), startallocationtime.count());
                         memManager.logMemoryOperation(taskname, memorySize);
                         memManager.setLinear(linear);
                         memManager.excuteAllocation(memorySize);
                         std::chrono::duration<double> elapsedtime;
                         elapsedtime = std::chrono::high_resolution_clock::now() - start;
                         auto allocationtime = elapsedtime - startallocationtime;
                         if ((!linear) || (allocationtime.count() < time)) memManager.waitForTime((time - allocationtime.count())*1000);
                         elapsedtime = std::chrono::high_resolution_clock::now() - start;
                         allocationtime = elapsedtime - startallocationtime;
                         std::cout <<"Finished allocation in: " << allocationtime.count() << "seconds\n";
                         memManager.writeToFile(filing, memorySize, elapsedtime.count());
                     }
                     filing.close();
                     memManager.cleanup();
                // });
             //}


                        // CPU Operations Thread
                        //if (task.contains("CPUWork") && !task["CPUWork"].empty()) {
                            //taskThreads.emplace_back([&task, taskname]() {
                                for (int i = 0; i < task["CPUWork"].size(); i++) {
                                    double CPUpercent = task["CPUWork"][i]["intensity"];
                                    int time = task["CPUWork"][i]["time"];
                                    bool cycles = task["CPUWork"][i]["cycles"];
                                    //if (time > 4 || time == 0) time = time - (i-1)*4;
                                    std::cout << "Running CPU Task with "+ std::to_string(CPUpercent) + "Percent intensity for "+std::to_string(time)+"s.\n";
                                    CPUTask task(CPUpercent, time, cycles);
                                    task.Run();
                                }
                            //});
                       // }

            /**for (auto &thread: taskThreads) {
                if (thread.joinable()) {
                    thread.join();
                }
            }*/
        }
    }
    std::cout << "Simulation Finished.\n";

    return 0;
}
