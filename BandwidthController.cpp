//
// Created by kocha on 6/23/2025.
//

#include "BandwidthController.h"

#include <iostream>
#include <thread>

BandwidthController::BandwidthController() : currentBandwidth(1024*1024), bytesTransferred(0) {
    startTime = std::chrono::high_resolution_clock::now();
    lastUpdate = startTime;
}

void BandwidthController::setFixedBandwith(size_t bandwidth) {
    currentBandwidth = bandwidth;
}

void BandwidthController::updateBandwidth() {
    auto now = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double>(now - startTime).count();

    size_t newBandwidth = currentBandwidth;

    if (newBandwidth != currentBandwidth) {
        currentBandwidth = newBandwidth;
        std::cout << "Bandwidth updated to " << (currentBandwidth / 1024) << " KB/s at "
                  << elapsed << " seconds\n";
    }
}

void BandwidthController::throttle(size_t bytes) {
    updateBandwidth();

    auto now = std::chrono::high_resolution_clock::now();
    double timeSinceLastUpdate = std::chrono::duration<double>(now - lastUpdate).count();

    bytesTransferred += bytes;

    double expectedTime = static_cast<double>(bytes) / currentBandwidth;////??????????///

    if (timeSinceLastUpdate < expectedTime) {
        double sleepTime = expectedTime - timeSinceLastUpdate;
        std::this_thread::sleep_for(std::chrono::microseconds(static_cast<long long>(sleepTime * 1000000)));
    }

    lastUpdate = std::chrono::high_resolution_clock::now();
}


size_t BandwidthController::getBytesTransferred() const { return bytesTransferred; }
size_t BandwidthController::getCurrentBandwidth() const { return currentBandwidth; }

