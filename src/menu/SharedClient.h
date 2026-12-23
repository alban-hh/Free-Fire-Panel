#pragma once

#include <windows.h>
#include "shared/Shared.h"

namespace menu {

class SharedClient {
public:
    ~SharedClient();

    bool Open();
    void Close();
    bool IsOpen() const { return view_ != nullptr; }
    bool Read(ffx::SharedState& out) const;
    void SetAim(bool held);
    void SetMaxDistance(int meters);

private:
    HANDLE mapping_ = nullptr;
    ffx::SharedState* view_ = nullptr;
};

}
