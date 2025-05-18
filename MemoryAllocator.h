//
// Created by kocha on 5/5/2025.
//

#ifndef MEMORYALLOCATOR_H
#define MEMORYALLOCATOR_H

#include <string>

class MemoryAllocator {
public:
    std::string name;
    size_t memoryInbytes;
    std::string inputFile;
    std::string outputFile;

    MemoryAllocator(std::string name,size_t mem_size ,std::string inputFile, std::string outputFile);
    //~MemoryAllocator();
    void excute();
};
#endif //MEMORYALLOCATOR_H
