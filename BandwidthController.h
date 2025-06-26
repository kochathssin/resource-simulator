//
// Created by kocha on 6/23/2025.
//

#ifndef BANDWIDTHCONTROLLER_H
#define BANDWIDTHCONTROLLER_H
#include <chrono>



class BandwidthController {

private:
    std::chrono::high_resolution_clock::time_point startTime;
    size_t currentBandwidth;
    std::chrono::high_resolution_clock::time_point lastUpdate;
    size_t bytesTransferred;

public:
    BandwidthController();
    void setFixedBandwith(size_t bandwidth);
    void updateBandwidth();
    void throttle(size_t bytes);
    size_t getCurrentBandwidth() const;
    size_t getBytesTransferred() const;
    size_t getCurrentThroughput();
};



#endif //BANDWIDTHCONTROLLER_H
