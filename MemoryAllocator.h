//
// Created by kocha on 5/5/2025.
//

#ifndef MEMORYALLOCATOR_H
#define MEMORYALLOCATOR_H

#include <string>
#include <vector>
/**
* @brief Dynamic memory allocator with linear allocation support
*/
class MemoryAllocator {
private:
    std::vector<char *> memoryBlocks; //Pointers to allocated memory blocks
    std::vector<size_t> blockSizes; //Sizes of memory blocks
    size_t currentTotalSize; //Current total allocated memory in bytes
    bool linear; //Linear flag
    int time; //Duration in seconds
    /**
    * @brief Expands memory blocks to reach target size
    * @param targetSize Target memory size in bytes
    */
    void expandMemoryBlocks(size_t targetSize);

    /**
    * @brief Frees memory blocks to reach target size
    * @param targetSize Target memory size in bytes
    */
    void freeMemoryBlocks(size_t targetSize);

public:
    /**
    * @brief Default constructor
    */
    MemoryAllocator();

    /**
    * @brief Constructor with linear mode and time
    * @param linear Enable linear allocation timing
    * @param time Time parameter for operations
    */
    MemoryAllocator(bool linear, int time);

    /**
    * @brief Destructor, cleans up all allocated memory
    */
    ~MemoryAllocator();

    /**
    * @brief Executes allocation to reach target size
    * @param targetSize Target memory size in bytes
    */
    void excuteAllocation(size_t targetSize);

    /**
    * @brief Waits for specified duration
    * @param durationms Duration in milliseconds
    */
    void waitForTime(int durationms);

    /**
    * @brief Logs memory operation to console
    * @param taskname Name of the task
    * @param memorySize Size of memory in bytes
    */
    void logMemoryOperation(const std::string &taskname, size_t memorySize) const;

    /**
    * @brief Writes memory data to file
    * @param file Output file stream
    * @param memorySize Size of memory in bytes
    * @param time Time value
    */
    void writeToFile(std::ofstream &file, size_t memorySize, double time) const;

    /**
    * @brief Cleans up all allocated memory blocks
    */
    void cleanup();

    /**
    * @brief Gets current total allocated size
    * @return Total allocated memory in bytes
    */
    size_t getCurrentTotalSize() const;

    /**
    * @brief Sets linear allocation mode
    * @param linear Enable/disable linear mode
    */
    void setLinear(bool linear);
};
#endif //MEMORYALLOCATOR_H
