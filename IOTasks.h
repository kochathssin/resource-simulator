//
// Created by kocha on 5/29/2025.
//

#ifndef IOTASKS_H
#define IOTASKS_H

#include <string>
#include <bits/chrono.h>

#include "BandwidthController.h"

class IOTasks {
public:
    std::string name;
    std::string inputFile;
    std::string outputFile;
    size_t size;
    int time;
    bool finished;
    double elapsedtime;
    size_t wcontentlen = 0;
    size_t rcontentlen = 0;

    BandwidthController readBandwidthController;
    BandwidthController writeBandwidthController;

    IOTasks(std::string name,size_t size,int time, std::string inputFile, std::string outputFile, size_t readBandwith, size_t writeBandwith);
    //~IOTasks();
    void excute();
    double getElapsedTime();

    void setReadBandwith(size_t readBandwith);
    void setWriteBandwith(size_t writeBandwith);


    BandwidthController& getReadBandwidthController();
    BandwidthController& getWriteBandwidthController();

    std::string getName();


};



#endif //IOTASKS_H
