//
// Created by kocha on 5/7/2025.
//

#pragma main
#include "JsonParsers.h"
#include "MemoryAllocator.h"
#include <iostream>
#include <bits/ostream.tcc>

int main() {
    JsonParsers parser;
    json config = parser.parseConfig("C:/Users/kocha/CLionProjects/projektseminar-kom/config.json");

    std::cout << "Starting ...\n";

    if (config.contains("workflows") && config["workflows"].contains("tasks")) {
        auto tasks = config["workflows"]["tasks"];
        std::cout << "Found " << tasks.size() << " tasks.\n";

        for (auto& task : tasks) {
            std::string taskname = task["name"];
            size_t memorySize = task["memory"];
            std::string inputFile = task["inputFiles"][0];
            std::string outputFile = task["outputFiles"][0];

            MemoryAllocator memTask(taskname, memorySize, inputFile, outputFile);
            memTask.excute();
        }
    }else {
        std::cerr << "No workflows found!\n";
    }

    std::cout << "Simulation Finished.\n";

    return 0;
}
