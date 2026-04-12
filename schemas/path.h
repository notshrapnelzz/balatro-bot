#pragma once
#include "../include/nlohmann/json.hpp"
#include "../include/magic_enum/magic_enum.hpp"
#include "common.h"
#include <string>

using json = nlohmann::json;

struct PathResult {
    std::string path;
    bool success;
};

void from_json(const json& j, PathResult& pr) {
    try {
        pr.path = j.at("path").get<std::string>();
        pr.success = j.at("success").get<bool>();
    }
    catch (std::exception& e) {
        throw std::runtime_error(e.what());
    }
}

void to_json(json& j, PathResult& pr) {
    j = json{
        {"path", pr.path},
        {"success", pr.success}  
    };
}