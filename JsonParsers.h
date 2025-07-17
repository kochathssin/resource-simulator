//
// Created by kocha on 5/5/2025.
//

#ifndef JSONPARSERS_H
#define JSONPARSERS_H

#include <string>
#include "nlohmann/json.hpp"

using json = nlohmann::json;

/**
* @brief JSON configuration file parser utility
*/
class JsonParsers {
public:
    /**
    * @brief Parses JSON configuration from file
    * @param filename Path to JSON configuration file
    * @return Parsed JSON object
    * @throws std::runtime_error if file cannot be opened
    */
    json parseConfig(const std::string &filename);
};

#endif //JSONPARSERS_H
