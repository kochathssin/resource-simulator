//
// Created by kocha on 5/29/2025.
//

#ifndef IOTASKS_H
#define IOTASKS_H

#include <string>
#include <vector>
#include <bits/chrono.h>
#include "TransferRateController.h"

class IOTasks {
public:
    std::string name;
    std::vector<std::string> inputFiles;
    std::vector<std::string> outputFiles;
    size_t size;
    int time;
    bool finished;
    double elapsedtime;
    size_t wcontentlen = 0;
    size_t rcontentlen = 0;
    std::vector<size_t> readTR;
    std::vector<size_t> writeTR;
    TransferRateController readingController;
    TransferRateController writingController;

    IOTasks(std::string name, size_t size, int time, std::vector<std::string> inputFiles,
            std::vector<std::string> outputFiles, std::vector<size_t> readTR, std::vector<size_t> writeTR);

    void excute();

    double getElapsedTime();

    TransferRateController &getReadBandwidthController();

    TransferRateController &getWriteBandwidthController();

    std::string getName();
    void logProgress(std::chrono::time_point<std::chrono::system_clock> start, std::ofstream &logFile, double &samplerate);
};


#endif //IOTASKS_H
