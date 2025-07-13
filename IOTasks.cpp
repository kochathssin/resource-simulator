//
// Created by kocha on 5/29/2025.
//

#include "IOTasks.h"
#include <iostream>
#include <chrono>
#include <fstream>
#include <thread>
#include <filesystem>

IOTasks::IOTasks(std::string name, int time, std::vector<std::string> inputFiles,
                 std::vector<std::string> outputFiles,
                std::vector<size_t> readTransferRate, std::vector<size_t> writeTransferRate)
    : name(name), time(time), inputFiles(inputFiles), outputFiles(outputFiles) {
    readTR = readTransferRate;
    writeTR = writeTransferRate;
    rcontentlen = 0;
    wcontentlen = 0;
}


void IOTasks::excute() {
    std::cout << "Strating I/O Simulation for " << name << "...\n";
    auto start = std::chrono::high_resolution_clock::now();
    auto endtime = start + std::chrono::seconds(time);
    double samplerate = 0;

    std::ofstream tracking(name + "IO.csv", std::ios::app);
    if (std::filesystem::file_size(name + "IO.csv") == 0)
        tracking << "BytesRead,BytesWritten,Time(s),ReadBandwidth(KB/s),WriteBandwidth(KB/s)\n";
    std::vector<char> content;
    while (std::chrono::high_resolution_clock::now() < endtime) {
        size_t bytesToRead = 0;
        size_t bytesToWrite = 0;
        int i = 0;
        // read from files
        for (std::string inputFile: inputFiles) {
            readingController.setTransferRate(readTR.at(i)*1024*1024);
            //if (i < readTR.size()-1) i++;
            std::ifstream inFile(inputFile, std::ios::binary);
            if (!inFile) {
                std::cerr << "File open failed!" << std::endl;
                exit(2);
            }
            std::vector<char> content ((readingController.getCurrentTransferRate() * time - rcontentlen)/2);
            content.resize((readingController.getCurrentTransferRate() * time - rcontentlen)/2);
            if  ((std::chrono::high_resolution_clock::now() < endtime) && (
                    rcontentlen <= readingController.getCurrentTransferRate() * time )) {
                    inFile.read(content.data(), (readingController.getCurrentTransferRate() * time - rcontentlen)/2);
                    bytesToRead = (readingController.getCurrentTransferRate()  * time - rcontentlen)/2;
                    readingController.setBytestransfered(bytesToRead);
                    rcontentlen += bytesToRead;
            }
            this->logProgress(start, tracking, samplerate);
            inFile.close();
        }

        int j = 0;
        //write dummy data into files
        for (std::string outputFile: outputFiles) {
            writingController.setTransferRate(writeTR.at(j)*1024*1024);
            if (j < readTR.size()-1) j++;
            std::ofstream outFile(outputFile, std::ios::binary);
            if (!outFile) {
                std::cerr << "File open failed!" << std::endl;
                exit(2);
            }
            size_t endsize = std::filesystem::file_size(outputFile) + 1024*1024;

            if ((wcontentlen <= writingController.getCurrentTransferRate() * time) && (
                    (std::filesystem::file_size(outputFile) < endsize) && (
                        std::chrono::high_resolution_clock::now() < endtime))) {
                // Generate dummy data
                size_t sizeOfBytes = (writingController.getCurrentTransferRate()  * time - wcontentlen)/2;
                std::string dummyData (sizeOfBytes,'a');
                bytesToWrite = dummyData.size();
                // update bytes transferred
                writingController.setBytestransfered(bytesToWrite);
                outFile << dummyData;
                wcontentlen += bytesToWrite;
            }
            this->logProgress(start, tracking, samplerate);
            outFile.close();
        }
    }

    tracking.close();

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff2 = end - start;
    elapsedtime += diff2.count();

    std::cout << "Completed File I/O for " << name << " in " << diff2.count() << " seconds.\n";
    std::cout << "Total bytes read: " << readingController.getBytesTransferred() << "\n";
    std::cout << "Total bytes written: " << writingController.getBytesTransferred() << "\n";
}


std::string IOTasks::getName() {
    return name;
}

double IOTasks::getElapsedTime() {
    return elapsedtime;
}
void IOTasks::logProgress(std::chrono::time_point<std::chrono::system_clock> start, std::ofstream &tracking, double &samplerate) {
    std::chrono::duration<double> sampletime = std::chrono::high_resolution_clock::now() - start;
    if (sampletime > std::chrono::duration<double>(samplerate)) {
        tracking << rcontentlen/(1024*1024) << "," << wcontentlen/(1024*1024) << ","
                << (sampletime.count() + elapsedtime) << ","
                << (readingController.getCurrentTransferRate() / (1024*1024)) << ","
                << (writingController.getCurrentTransferRate() / (1024*1024)) << "\n";
        samplerate = samplerate + 0.00025;
    }
}

