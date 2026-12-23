#include "SharedClient.h"

#include <atomic>
#include <cstring>

namespace menu {

SharedClient::~SharedClient() {
    Close();
}

bool SharedClient::Open() {
    if (view_) return true;
    HANDLE mapping = OpenFileMappingW(FILE_MAP_READ | FILE_MAP_WRITE, FALSE, ffx::SHARED_NAME);
    if (!mapping) return false;
    auto* view = static_cast<ffx::SharedState*>(
        MapViewOfFile(mapping, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(ffx::SharedState)));
    if (!view) {
        CloseHandle(mapping);
        return false;
    }
    if (view->magic != ffx::SHARED_MAGIC || view->version != ffx::SHARED_VERSION) {
        UnmapViewOfFile(view);
        CloseHandle(mapping);
        return false;
    }
    mapping_ = mapping;
    view_ = view;
    return true;
}

void SharedClient::Close() {
    SetAim(false);
    if (view_) {
        UnmapViewOfFile(view_);
        view_ = nullptr;
    }
    if (mapping_) {
        CloseHandle(mapping_);
        mapping_ = nullptr;
    }
}

bool SharedClient::Read(ffx::SharedState& out) const {
    if (!view_) return false;
    for (int attempt = 0; attempt < 64; ++attempt) {
        const uint32_t first = *reinterpret_cast<volatile uint32_t*>(&view_->sequence);
        if (first & 1u) {
            SwitchToThread();
            continue;
        }
        std::atomic_thread_fence(std::memory_order_acquire);
        std::memcpy(&out, view_, sizeof(out));
        std::atomic_thread_fence(std::memory_order_acquire);
        const uint32_t second = *reinterpret_cast<volatile uint32_t*>(&view_->sequence);
        if (first == second && !(second & 1u) &&
            out.magic == ffx::SHARED_MAGIC && out.version == ffx::SHARED_VERSION) {
            return true;
        }
    }
    return false;
}

void SharedClient::SetMaxDistance(int meters) {
    if (!view_ || meters < 0) return;
    const uint32_t value = static_cast<uint32_t>(meters);
    if (view_->maxDistance != value) view_->maxDistance = value;
}

void SharedClient::SetAim(bool held) {
    if (!view_) return;
    if (held) {
        view_->aim.requestTick = GetTickCount64();
        std::atomic_thread_fence(std::memory_order_release);
        view_->aim.held = 1;
    } else {
        view_->aim.held = 0;
        std::atomic_thread_fence(std::memory_order_release);
        view_->aim.requestTick = 0;
    }
}

}
