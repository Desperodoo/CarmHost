#pragma once
#include <jsoncpp/json/json.h>

#include <fstream>

namespace carm {
inline std::string to_string(const Json::Value& data) {
    Json::StreamWriterBuilder builder;
    builder["indentation"] = "";
    return Json::writeString(builder, data);
}

inline void from_string(const std::string& data, Json::Value& root) {
    if (!Json::Reader().parse(data, root))
        throw std::runtime_error("Failed to parse JSON data: " + data);
}

inline void from_string(std::ifstream& file, Json::Value& root) {
    if (!Json::Reader().parse(file, root))
        throw std::runtime_error("Failed to parse JSON data from file");
}
}  // namespace carm
