//
// Created by kocha on 6/23/2025.
//

#include "TransferRateController.h"

//
TransferRateController::TransferRateController() : currentBandwidth(1024), bytesTransferred(0) {
    startTime = std::chrono::high_resolution_clock::now();
    lastUpdate = startTime;
}

void TransferRateController::setTransferRate(size_t bandwidth) {
    currentBandwidth = bandwidth;
    lastUpdate = std::chrono::high_resolution_clock::now();
}

void TransferRateController::setBytestransfered(size_t bytes) {
    bytesTransferred += bytes;
    lastUpdate = std::chrono::high_resolution_clock::now();
}

size_t TransferRateController::getBytesTransferred() const { return bytesTransferred; }
size_t TransferRateController::getCurrentTransferRate() const { return currentBandwidth; }
