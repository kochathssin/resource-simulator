//
// Created by kocha on 6/23/2025.
//

#ifndef TRANSFERRATECONTROLLER_H
#define TRANSFERRATECONTROLLER_H
#include <chrono>

class TransferRateController {

private:
    std::chrono::high_resolution_clock::time_point startTime;
    size_t currentBandwidth;
    std::chrono::high_resolution_clock::time_point lastUpdate;
    size_t bytesTransferred;

public:
    TransferRateController();
    void setTransferRate(size_t bandwidth);
    void setBytestransfered(size_t bytes);
    size_t getCurrentTransferRate() const;
    size_t getBytesTransferred() const;
};

#endif //TRANSFERRATECONTROLLER_H
