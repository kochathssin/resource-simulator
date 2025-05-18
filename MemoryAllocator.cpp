//
// Created by kocha on 5/5/2025.
//

#include "MemoryAllocator.h"

#include <iostream>
#include <chrono>
#include <memory>
#include <fstream>
#include <cstring>


    MemoryAllocator::MemoryAllocator(std::string name,size_t mem_size ,std::string inputFile, std::string outputFile)
        : name(name), memoryInbytes(mem_size) ,inputFile(inputFile), outputFile(outputFile) {}

    void MemoryAllocator::excute() {
        std::cout << "Executing memory allocator for: " << name << " Allocating "<< memoryInbytes/ (1024*1024) << " MB" << std::endl;
        auto start = std::chrono::high_resolution_clock::now();

        char* heapmemory = (char*)malloc(memoryInbytes);
        if (!heapmemory) {
            std::cerr << "Memory allocation failed" << std::endl;
            exit(1);
        }

        memset(heapmemory, 131071,memoryInbytes);

        auto mid = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> diff = mid - start;
        std::cout << "Completed RAM allocating in "<< diff.count() << " seconds.\n";

        std::cout << "Strating I/O Simulation...\n";
        std::ifstream inFile(inputFile, std::ios::binary);
        std::ofstream outFile(outputFile, std::ios::binary);
        if (!inFile || !outFile) {
            free(heapmemory);
            std::cerr << "File open failed!" << std::endl;
            exit(2);
        }

        if (inFile && outFile) {
            std::string content;
            while (std::getline(inFile, content)) {
                outFile << content << "\n";
            }
        }

        free(heapmemory);
        inFile.close();
        outFile.close();

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> diff2 = end - mid;
        std::cout << "Completed File I/O in "<< diff2.count() << " seconds.\n";

};
