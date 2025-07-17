//
// Created by kocha on 6/23/2025.
//

#ifndef TRANSFERRATECONTROLLER_H
#define TRANSFERRATECONTROLLER_H
#include <chrono>
/**
* @class TransferRateController
* @brief Controls data transfer rates
*/
class TransferRateController {
private:
    std::chrono::high_resolution_clock::time_point startTime; //Instantiation time
    size_t currentBandwidth; //Current transfer rate in bytes/s
    std::chrono::high_resolution_clock::time_point lastUpdate; //Last update timestamp
    size_t bytesTransferred; //Total bytes transferred

public:
    /**
    * @brief Constructor - initializes with default rates
    */
    TransferRateController();

    /**
    * @brief Sets transfer rate bandwidth
    * @param bandwidth Bandwidth in bytes per second
    */
    void setTransferRate(size_t bandwidth);

    /**
    * @brief Adds bytes to transfer counter
    * @param bytes Number of bytes transferred
    */
    void setBytestransfered(size_t bytes);

    /**
    * @return Current bandwidth in bytes per second
    */
    size_t getCurrentTransferRate() const;

    /**
    * @return Total bytes transferred
    */
    size_t getBytesTransferred() const;
};

#endif //TRANSFERRATECONTROLLER_H
