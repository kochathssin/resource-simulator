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
            std::string inputFile = task["inputFiles"][0];
            std::string outputFile = task["outputFiles"][0];

            //std::vector<std::thread> taskThreads;

            std::ofstream tracking(taskname + "IO.csv", std::ios::trunc);
            std::ofstream readBandwidthLog(taskname + "readBandwidth.csv", std::ios::trunc);
            std::ofstream writeBandwidthLog(taskname + "writeBandwidth.csv", std::ios::trunc);

            tracking.close();
            readBandwidthLog.close();
            writeBandwidthLog.close();

            // RAM Thread
            //if (task.contains("memory") && !task["memory"].empty()) {
                //taskThreads.emplace_back([&task, taskname]() {
                    MemoryAllocator memManager;

                    std::ofstream filing(taskname + ".csv", std::ios::app);

                    for (int i = 0; i < task["memory"].size(); i++) {
                        size_t memorySize = task["memory"][i]["size"];
                        int time = task["memory"][i]["time"];

                        if (time > 4 || time == 0) {
                            time = time - (i - 1) * 4;
                        }

                        memManager.logMemoryOperation(taskname, memorySize);
                        memManager.excuteAllocation(memorySize);
                        memManager.waitForTime(time);
                        memManager.writeToFile(filing, memorySize, task["memory"][i]["time"]);
                    }
                    filing.close();
               // });
            //}

            // I/O Operations Thread
            //if (task.contains("I/Ospecifcs") && !task["I/Ospecifcs"].empty()) {
                //taskThreads.emplace_back([&task, taskname, inputFile, outputFile]() {
                    for (int i = 0; i < task["I/Ospecifcs"].size(); i++) {
                        size_t memorySize = task["I/Ospecifcs"][i]["size"];
                        int time = task["I/Ospecifcs"][i]["time"];
                        size_t readbd = task["I/Ospecifcs"][i]["rdbdw"];
                        size_t writebd = task["I/Ospecifcs"][i]["wrtbdw"];
                        if (time > 2 || time == 0) time = time - (i - 1) * 2;
                        IOTasks IOSim(taskname, memorySize, time, inputFile, outputFile, readbd * 1024, writebd * 1024);
                        IOSim.excute();
                    }

                    std::ofstream clean(outputFile, std::ios::trunc);
                    clean.close();
               // });
            //}

            // CPU Operations Thread
            //if (task.contains("CPUWork") && !task["CPUWork"].empty()) {
                //taskThreads.emplace_back([&task, taskname]() {
                    for (int i = 0; i < task["CPUWork"].size(); i++) {
                        double CPUpercent = task["CPUWork"][i]["intensity"];
                        int time = task["CPUWork"][i]["time"];
                        //if (time > 4 || time == 0) time = time - (i-1)*4;
                        std::cout << "Running CPU Task with "+ std::to_string(CPUpercent) + "Percent intensity for "+std::to_string(time)+"s.\n";
                        CPUTask task(CPUpercent, time);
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