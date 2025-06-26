//
// Created by kocha on 5/5/2025.
//

#ifndef MEMORYALLOCATOR_H
#define MEMORYALLOCATOR_H

#include <string>
#include <vector>

class MemoryAllocator {

private:
    std::vector<char*> memoryBlocks;
    std::vector<size_t> blockSizes;
    size_t currentTotalSize;
    void expandMemoryBlocks(size_t targetSize);
    void freeMemoryBlocks(size_t targetSize);

public:
    MemoryAllocator();
    ~MemoryAllocator();
    void excuteAllocation(size_t targetSize);
    void waitForTime(int duration);
    void logMemoryOperation(const std::string& taskname, size_t memorySize) const;
    void writeToFile(std::ofstream& file, size_t memorySize, int time) const;
    void cleanup();
    size_t getCurrentTotalSize() const;
};
#endif //MEMORYALLOCATOR_H
