#pragma once

#include <cstdint>

namespace shared {

inline constexpr wchar_t kBridgeName[] = L"Local\\MsiEspBridgeV1";
inline constexpr std::uint32_t kMagic = 0x4D534531; // MSE1
inline constexpr std::uint32_t kVersion = 1;
inline constexpr std::uint32_t kProfileNormal32 = 1;

#pragma pack(push, 8)
struct Bridge {
    volatile std::uint32_t magic;
    volatile std::uint32_t version;
    volatile std::uint32_t profile;
    volatile std::uint32_t exitRequested;
    volatile std::uint64_t heartbeatMs;
    volatile std::uint64_t il2cppBase;
    volatile std::uint32_t espEnabled;
    volatile std::uint32_t boxes;
    volatile std::uint32_t skeleton;
    volatile std::uint32_t healthBars;
    volatile std::uint32_t snaplines;
    volatile std::uint32_t visibleOnly;
    volatile std::uint32_t streamerMode;
    volatile float maxDistance;
    volatile std::uint32_t playersRead;
    volatile std::uint32_t readerReady;
    volatile std::uint32_t stage;
    volatile std::uint32_t reserved[5];
};
#pragma pack(pop)

enum Stage : std::uint32_t {
    stageInjected = 1,
    stageWaitingForVm = 2,
    stageReaderReady = 3,
    stageReading = 4,
    stageError = 100
};

} // namespace shared
