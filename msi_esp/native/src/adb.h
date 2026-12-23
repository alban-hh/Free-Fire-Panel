#pragma once

#include <cstdint>
#include <sstream>
#include <string>

namespace adb {

inline bool HasExpectedBuild(const std::string& output) {
    std::istringstream tokens(output);
    std::string token;
    while (tokens >> token) {
        if (token == "versionCode=2019121489") return true;
    }
    return false;
}

inline std::uint32_t ParseModuleBase(const std::string& maps) {
    std::istringstream lines(maps);
    std::string line;
    while (std::getline(lines, line)) {
        if (line.find("libil2cpp.so") == std::string::npos ||
            line.find("/arm/") == std::string::npos) continue;
        std::istringstream fields(line);
        std::string range, permissions, offset;
        if (!(fields >> range >> permissions >> offset) || offset != "00000000") continue;
        const auto dash = range.find('-');
        if (dash == std::string::npos) continue;
        try {
            return static_cast<std::uint32_t>(std::stoull(range.substr(0, dash), nullptr, 16));
        } catch (...) {}
    }
    return 0;
}

} // namespace adb
