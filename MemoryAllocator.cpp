//
// Created by kocha on 5/5/2025.
//

#include "MemoryAllocator.h"
#include <iostream>
#include <chrono>
#include <memory>
#include <fstream>
#include <cstring>


    MemoryAllocator::MemoryAllocator(): currentTotalSize(0), linear(false) {}
    MemoryAllocator::MemoryAllocator(bool linear, int time): currentTotalSize(0), linear(linear), time(time) {}
    MemoryAllocator::~MemoryAllocator() {
        cleanup();
    }

void MemoryAllocator::excuteAllocation(size_t targetSize) {
        if (targetSize > currentTotalSize) {
            expandMemoryBlocks(targetSize);
        } else if (targetSize < currentTotalSize) {
            freeMemoryBlocks(targetSize);
        }
    }

void MemoryAllocator::waitForTime(int duration) {
        auto start = std::chrono::high_resolution_clock::now();
        while (std::chrono::high_resolution_clock::now() <= start + std::chrono::milliseconds((duration))) {
            // Wait loop
        }
    }

void MemoryAllocator::logMemoryOperation(const std::string& taskName, size_t memorySize) const {
        std::cout << "Executing memory allocator for: " << taskName
                  << " Allocating " << memorySize / (1024 * 1024) << " MB" << std::endl;
    }

void MemoryAllocator::writeToFile(std::ofstream& file, size_t memorySize, double time) const {
        file << std::to_string(memorySize) + "," + std::to_string(time) << std::endl;
    }

void MemoryAllocator::cleanup() {
        for (char* block : memoryBlocks) {
            delete[] block;
        }
        memoryBlocks.clear();
        blockSizes.clear();
        currentTotalSize = 0;
    }

size_t MemoryAllocator::getCurrentTotalSize() const {
        return currentTotalSize;
    };
void MemoryAllocator::expandMemoryBlocks(size_t targetSize) {
    size_t additionalMemory = targetSize - currentTotalSize;
    size_t lastBlockSize = additionalMemory % 100;
    size_t newBlockSize = (additionalMemory - lastBlockSize) / 100;
    size_t final_new_size = currentTotalSize + additionalMemory;
    try {
        char* newBlock = new char[lastBlockSize];
        memset(newBlock, 0, lastBlockSize);
        memoryBlocks.push_back(newBlock);
        blockSizes.push_back(lastBlockSize);
        currentTotalSize += lastBlockSize;
        while (currentTotalSize < final_new_size ) {
            if (linear) waitForTime((1000*time)/110);
            char* newBlock = new char[newBlockSize];
            memset(newBlock, 0, newBlockSize);
            memoryBlocks.push_back(newBlock);
            blockSizes.push_back(newBlockSize);
            currentTotalSize += newBlockSize;
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
}

void MemoryAllocator::freeMemoryBlocks(size_t targetSize) {
    size_t memoryToFree = currentTotalSize - targetSize;
    std::cout << memoryToFree / (1024 * 1024) << " MB" << std::endl;

    while (memoryToFree > 0 && !memoryBlocks.empty()) {
        size_t lastBlockSize = blockSizes.back();

        if (lastBlockSize <= memoryToFree) {
            // Remove entire block
            if (linear) waitForTime((1000*time)/110);
            delete[] memoryBlocks.back();
            memoryBlocks.pop_back();
            blockSizes.pop_back();
            currentTotalSize -= lastBlockSize;
            memoryToFree -= lastBlockSize;
        } else {
            // Resize the last block
            if (linear) waitForTime((1000*time)/110);
            size_t newBlockSize = lastBlockSize - memoryToFree;
            delete[] memoryBlocks.back();
            memoryBlocks.pop_back();
            blockSizes.pop_back();
            currentTotalSize -= lastBlockSize;

            char* newBlock = new char[newBlockSize];
            memset(newBlock, 0, newBlockSize);
            memoryBlocks.push_back(newBlock);
            blockSizes.push_back(newBlockSize);
            currentTotalSize += newBlockSize;
            memoryToFree = 0;
        }
    }
}
 void MemoryAllocator::setLinear(bool value) {
    linear = value;
}