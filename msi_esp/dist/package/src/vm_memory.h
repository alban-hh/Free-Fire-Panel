#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class VmMemory {
public:
    VmMemory() = default;
    ~VmMemory();

    bool Initialize(std::string& error);
    void Shutdown();
    bool Ready() const;
    bool ReadBytes(std::uint64_t guestAddress, void* output, std::size_t size);

    template <typename T>
    bool Read(std::uint64_t address, T& output) {
        static_assert(std::is_trivially_copyable_v<T>);
        return ReadBytes(address, &output, sizeof(T));
    }

    template <typename T>
    T Read(std::uint64_t address) {
        T value{};
        Read(address, value);
        return value;
    }

    std::uint32_t ReadPointer32(std::uint64_t address) { return Read<std::uint32_t>(address); }

private:
    bool Translate(std::uint64_t guestAddress, std::uint64_t& physical);
    void* vm_{};
    std::vector<void*> cpus_;
};
