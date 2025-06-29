//
// Created by kocha on 5/29/2025.
//

#include "IOTasks.h"
#include <iostream>
#include <chrono>
#include <fstream>
#include <cstring>
#include <thread>
#include <filesystem>

IOTasks::IOTasks(std::string name, size_t size, int time, std::string inputFile, std::string outputFile,
                 size_t readBandwidth, size_t writeBandwidth)
    : name(name), size(size), time(time), inputFile(inputFile), outputFile(outputFile) {
    readBandwidthController.setFixedBandwith(readBandwidth);
    writeBandwidthController.setFixedBandwith(writeBandwidth);
}


void IOTasks::excute() {
    std::cout << "Strating I/O Simulation for " << name << "...\n";
    auto start = std::chrono::high_resolution_clock::now();
    auto endtime = start + std::chrono::seconds(time);
    double samplerate = 0;
    std::ifstream inFile(inputFile, std::ios::binary);
    std::ofstream outFile(outputFile, std::ios::binary);
    std::ofstream tracking(name + "IO.csv", std::ios::app);

    if (!inFile || !outFile) {
        std::cerr << "File open failed!" << std::endl;
        exit(2);
    }

    if (std::filesystem::file_size(name + "IO.csv") == 0) tracking << "BytesRead,BytesWritten,Time(s),ReadBandwidth(KB/s),WriteBandwidth(KB/s)\n";


    auto filesize = std::filesystem::file_size(outputFile);
    auto endsize = filesize + size;

    //const size_t bufferSize = 4096; // 4KB buffer
    //std::vector<char> buffer(bufferSize);

    while(std::chrono::high_resolution_clock::now() < endtime) {
        size_t bytesToRead = 0;
        size_t bytesToWrite = 0;
        std::string content;

        // Read from input file or generate dummy data
        if (std::getline(inFile, content) &&
            (std::filesystem::file_size(outputFile) < endsize)) {
            content += "\n";
            bytesToRead = content.size();
            bytesToWrite = content.size();

            // Apply read bandwidth throttling
            readBandwidthController.throttle(bytesToRead);
            rcontentlen += bytesToRead;

            // Apply write bandwidth throttling
            writeBandwidthController.throttle(bytesToWrite);

            outFile << content;
            wcontentlen += bytesToWrite;
        } else if ((std::filesystem::file_size(outputFile) < endsize) || (std::chrono::high_resolution_clock::now() < endtime)) {
            // Generate dummy data
            std::string dummyData = "aaaaaaaaaaaaaa\n";
            bytesToWrite = dummyData.size();

            // Apply write bandwidth throttling only (no read for dummy data)
            writeBandwidthController.throttle(bytesToWrite);

            outFile << dummyData;
            wcontentlen += bytesToWrite;
        }

        // Log progress
        if (bytesToRead > 0 || bytesToWrite > 0) {
            std::chrono::duration<double> sampletime = std::chrono::high_resolution_clock::now() - start;
            if (sampletime > std::chrono::duration<double>(samplerate)) {
                tracking << rcontentlen << "," << wcontentlen << ","
                        << (sampletime.count() + elapsedtime) << ","
                        << (readBandwidthController.getCurrentBandwidth() / 1024) << ","
                        << (writeBandwidthController.getCurrentBandwidth() / 1024) << "\n";
                samplerate = samplerate + 0.25;
            }
        }

        outFile.flush(); // Ensure data is written
    }

    inFile.close();
    outFile.close();
    tracking.close();


    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff2 = end - start;
    elapsedtime += diff2.count();

    std::cout << "Completed File I/O for " << name << " in " << diff2.count() << " seconds.\n";
    std::cout << "Total bytes read: " << readBandwidthController.getBytesTransferred() << "\n";
    std::cout << "Total bytes written: " << writeBandwidthController.getBytesTransferred() << "\n";

}


std::string IOTasks::getName() {
    return name;
}

