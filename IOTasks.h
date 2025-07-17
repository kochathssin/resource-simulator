//
// Created by kocha on 5/29/2025.
//

#ifndef IOTASKS_H
#define IOTASKS_H

#include <string>
#include <vector>
#include "TransferRateController.h"

/**
 * @class IOTasks
 * @brief Simulates I/O operations with configurable transfer rates
 * this class supports:
 *  Muli-file input/output
 *  Control over real-time transfer rates
 *  Logging real-time performance to CSV
 */
class IOTasks {
public:
    std::string name; //Task name
    std::vector<std::string> inputFiles; //Paths of input files
    std::vector<std::string> outputFiles; //Paths of output files
    int time; //Simulation duration
    double elapsedtime; //Total elapsed time
    size_t wcontentlen = 0; //Total bytes written
    size_t rcontentlen = 0; //Total bytes read
    std::vector<size_t> readTR; //Read rates (MB/s)
    std::vector<size_t> writeTR; //Write rates (MB/s)
    TransferRateController readingController; //Read rate controller
    TransferRateController writingController; //Write rate controller
    /**
    * @brief Constructor
    * @param name Task name or Task identifier
    * @param time Duration in seconds
    * @param inputFiles Input file paths
    * @param outputFiles Output file paths
    * @param readTR Read transfer rates (MB/s)
    * @param writeTR Write transfer rates (MB/s)
    */
    IOTasks(std::string name, int time, std::vector<std::string> inputFiles,
            std::vector<std::string> outputFiles, std::vector<size_t> readTR, std::vector<size_t> writeTR);

    /**
    * @brief Executes I/O simulation and logs performance to CSV
    */
    void execute();

    /**
    * @return Elapsed time in seconds
    */
    double getElapsedTime();

    /**
    * @return Reference to reading controller
    */
    TransferRateController &getReadBandwidthController();

    /**
    * @return Reference to writing controller
    */
    TransferRateController &getWriteBandwidthController();

    /**
    * @return Task name
    */
    std::string getName();

    /**
    * @brief Logs progress to CSV file
    * @param start Simulation start time
    * @param logFile CSV output file stream
    * @param samplerate Sample period
    */
    void logProgress(std::chrono::time_point<std::chrono::system_clock> start, std::ofstream &logFile,
                     double &samplerate);
};


#endif //IOTASKS_H
