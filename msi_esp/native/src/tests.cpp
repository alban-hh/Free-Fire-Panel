#include "esp_math.h"
#include "adb.h"

#include <cassert>
#include <cmath>
#include <iostream>

namespace {
bool Near(float a, float b) { return std::fabs(a - b) < 0.0001f; }
}

int main() {
    const std::string maps =
        "versionCode=2019121489 targetSdk=30\n"
        "8a000000-8a001000 r--p 00000000 00:00 0 /data/app/x/lib/arm/libil2cpp.so\n";
    assert(adb::HasExpectedBuild(maps));
    assert(adb::ParseModuleBase(maps) == 0x8a000000);
    assert(adb::ParseModuleBase("8a000000-8a001000 r-xp 00001000 00:00 0 /lib/arm/libil2cpp.so") == 0);
    assert(adb::ParseModuleBase("8a000000-8a001000 r--p 00000000 00:00 0 /lib/arm64/libil2cpp.so") == 0);
    assert(!adb::HasExpectedBuild("versionCode=2019129999"));
    assert(!adb::HasExpectedBuild("versionCode=20191214890"));

    const Vec2 projected = [&] {
        Matrix4 identity{};
        identity.m[0] = identity.m[5] = identity.m[10] = identity.m[15] = 1.f;
        Vec2 result{};
        assert(WorldToScreen(identity, {0, 0, 0}, 1920, 1080, result));
        assert(Near(result.x, 960) && Near(result.y, 540));
        assert(WorldToScreen(identity, {1, 0, 0}, 1920, 1080, result));
        assert(Near(result.x, 1920) && Near(result.y, 540));
        identity.m[15] = -1.f;
        assert(!WorldToScreen(identity, {0, 0, 0}, 1920, 1080, result));
        return result;
    }();
    (void)projected;

    const Vec3 unchanged = Rotate({0, 0, 0, 1}, {1, 2, 3});
    assert(Near(unchanged.x, 1) && Near(unchanged.y, 2) && Near(unchanged.z, 3));
    const Vec3 rotated = Rotate({0, 0, std::sin(3.14159265f / 4), std::cos(3.14159265f / 4)}, {1, 0, 0});
    assert(Near(rotated.x, 0) && Near(rotated.y, 1) && Near(rotated.z, 0));
    assert(Near(Distance({1, 2, 3}, {4, 6, 3}), 5));

    std::cout << "Offline math tests passed.\n";
    return 0;
}
