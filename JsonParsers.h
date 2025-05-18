//
// Created by kocha on 5/5/2025.
//

#ifndef JSONPARSERS_H
#define JSONPARSERS_H

#include <string>
#include "nlohmann/json.hpp"


using json = nlohmann::json;
class JsonParsers {
    public:
    json parseConfig(const std::string& filename);
};

#endif //JSONPARSERS_H
