//
// Created by kocha on 5/5/2025.
//

#include "JsonParsers.h"
#include <iostream>
#include <fstream>
#include "nlohmann/json.hpp"

json JsonParsers::parseConfig(const std::string &filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file!");
    }
    json config;
    file >> config;
    return config;
};
