// FFMenu.exe - external menu and transparent ESP overlay for MSI App Player.
// The renderer and menu live in this normal Windows process. A small injected
// read-only helper (FFReader.dll) supplies a shared snapshot from the game.

#define _WIN32_WINNT 0x0A00
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <psapi.h>
#include <cstdint>
#include <cstdio>
#include <cwchar>
#include <cmath>
#include <cstring>
#include <algorithm>
#include <string>
#include <atomic>
#include "Shared.h"

using namespace ffx;

#pragma comment(lib, "psapi.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

namespace {

constexpr UINT_PTR TIMER_RENDER = 1;
constexpr int IDC_HEADER = 100;
constexpr int IDC_SUBTITLE = 101;
constexpr int IDC_STATUS = 102;
constexpr int IDC_ENABLE = 103;
constexpr int IDC_BOX = 104;
constexpr int IDC_SKELETON = 105;
constexpr int IDC_NAMES = 106;
constexpr int IDC_HEALTH = 107;
constexpr int IDC_TEAM = 108;
constexpr int IDC_STREAMER = 109;
constexpr int IDC_DIST_LABEL = 110;
constexpr int IDC_DIST = 111;
constexpr int IDC_DIST_HINT = 112;
constexpr int IDC_RECONNECT = 113;
constexpr int IDC_QUIT = 114;
constexpr int IDC_FOOTER = 115;
constexpr int IDC_LIBLINE = 116;
constexpr int IDC_AIMBOT = 117;

constexpr COLORREF COLOR_ENEMY = RGB(255, 78, 92);
constexpr COLORREF COLOR_TEAM = RGB(75, 235, 155);
constexpr COLORREF COLOR_KNOCKED = RGB(255, 190, 60);
constexpr COLORREF COLOR_SHADOW = RGB(0, 0, 0);

HFONT g_fontBody = nullptr;
HFONT g_fontHeader = nullptr;
HFONT g_fontSmall = nullptr;
HWND g_menu = nullptr;
HWND g_overlay = nullptr;
HWND g_target = nullptr;
DWORD g_targetPid = 0;
HANDLE g_mapping = nullptr;
SharedState *g_shared = nullptr;
SharedState g_snapshot{};
bool g_snapshotValid = false;
bool g_overlayShown = false;
bool g_wasStreamer = false;
uint64_t g_lastInjectTick = 0;
bool g_injectedForPid = false;
bool g_lastInjectionOk = false;
wchar_t g_readerDll[MAX_PATH]{};
int g_tickFrame = 0;
DWORD g_lastTargetPid = 0;

const wchar_t *StateName(uint32_t state) {
    switch (state) {
    case STATE_STARTING: return L"Starting";
    case STATE_WAITING_VM: return L"Waiting for VM handle";
    case STATE_SCANNING: return L"Scanning for libil2cpp.so";
    case STATE_IN_LOBBY: return L"In lobby";
    case STATE_IN_MATCH: return L"In match";
    case STATE_ERROR: return L"Reader error";
    default: return L"Unknown";
    }
}

bool IsChecked(int id) {
    return g_menu && SendMessageW(GetDlgItem(g_menu, id), BM_GETCHECK, 0, 0) == BST_CHECKED;
}

std::wstring Utf8ToWide(const char *input) {
    if (!input || !input[0]) return L"";
    int size = MultiByteToWideChar(CP_UTF8, 0, input, -1, nullptr, 0);
    if (size <= 1) return L"";
    std::wstring output(static_cast<size_t>(size - 1), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, input, -1, output.data(), size);
    return output;
}

void SetTextIfChanged(HWND control, const std::wstring &text) {
    wchar_t current[2048]{};
    GetWindowTextW(control, current, 2048);
    if (text != current) SetWindowTextW(control, text.c_str());
}

bool ProcessPathForPid(DWORD pid, wchar_t path[MAX_PATH]) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return false;
    DWORD size = MAX_PATH;
    bool ok = QueryFullProcessImageNameW(process, 0, path, &size) != 0;
    CloseHandle(process);
    return ok;
}

BOOL CALLBACK FindGameWindowProc(HWND window, LPARAM parameter) {
    wchar_t title[256]{};
    GetWindowTextW(window, title, 256);
    if (_wcsicmp(title, L"MSI App Player") != 0 || !IsWindowVisible(window)) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    wchar_t path[MAX_PATH]{};
    if (pid && ProcessPathForPid(pid, path)) {
        const wchar_t *name = wcsrchr(path, L'\\');
        if (name && _wcsicmp(name + 1, L"HD-Player.exe") == 0) {
            *reinterpret_cast<HWND *>(parameter) = window;
            return FALSE;
        }
    }
    return TRUE;
}

HWND FindGameWindow() {
    HWND result = nullptr;
    EnumWindows(FindGameWindowProc, reinterpret_cast<LPARAM>(&result));
    return result;
}

void ClearAimbotCommand() {
    if (!g_shared) return;
    g_shared->aim.held = 0;
    std::atomic_thread_fence(std::memory_order_release);
    g_shared->aim.requestTick = 0;
}

void CloseShared() {
    ClearAimbotCommand();
    if (g_shared) {
        UnmapViewOfFile(g_shared);
        g_shared = nullptr;
    }
    if (g_mapping) {
        CloseHandle(g_mapping);
        g_mapping = nullptr;
    }
    g_snapshotValid = false;
}

bool OpenShared() {
    if (g_shared) return true;
    HANDLE mapping = OpenFileMappingW(FILE_MAP_READ | FILE_MAP_WRITE, FALSE, SHARED_NAME);
    if (!mapping) return false;
    void *view = MapViewOfFile(mapping, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(SharedState));
    if (!view) {
        CloseHandle(mapping);
        return false;
    }
    auto *shared = static_cast<SharedState *>(view);
    if (shared->magic != SHARED_MAGIC || shared->version != SHARED_VERSION) {
        UnmapViewOfFile(view);
        CloseHandle(mapping);
        return false;
    }
    g_mapping = mapping;
    g_shared = shared;
    return true;
}

bool ReadSnapshot(SharedState &out) {
    if (!g_shared) return false;
    for (int attempt = 0; attempt < 64; ++attempt) {
        uint32_t first = *reinterpret_cast<volatile uint32_t *>(&g_shared->sequence);
        if (first & 1u) {
            SwitchToThread();
            continue;
        }
        std::atomic_thread_fence(std::memory_order_acquire);
        memcpy(&out, g_shared, sizeof(out));
        std::atomic_thread_fence(std::memory_order_acquire);
        uint32_t second = *reinterpret_cast<volatile uint32_t *>(&g_shared->sequence);
        if (first == second && !(second & 1u) &&
            out.magic == SHARED_MAGIC && out.version == SHARED_VERSION)
            return true;
    }
    return false;
}

bool RemoteModuleBase(HANDLE process, const wchar_t *wanted, uintptr_t &base) {
    HMODULE modules[2048]{};
    DWORD needed = 0;
    if (!EnumProcessModulesEx(process, modules, sizeof(modules), &needed, LIST_MODULES_ALL))
        return false;
    const DWORD count = needed / sizeof(HMODULE);
    for (DWORD i = 0; i < count; ++i) {
        wchar_t name[260]{};
        if (!GetModuleBaseNameW(process, modules[i], name, 260)) continue;
        if (_wcsicmp(name, wanted) == 0) {
            base = reinterpret_cast<uintptr_t>(modules[i]);
            return true;
        }
    }
    return false;
}

bool InjectReader(DWORD pid) {
    if (!g_readerDll[0] || GetFileAttributesW(g_readerDll) == INVALID_FILE_ATTRIBUTES)
        return false;
    HANDLE process = OpenProcess(PROCESS_CREATE_THREAD | PROCESS_VM_OPERATION | PROCESS_VM_WRITE |
                                 PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, pid);
    if (!process) return false;
    bool ok = false;
    const size_t pathBytes = (wcslen(g_readerDll) + 1) * sizeof(wchar_t);
    void *remotePath = VirtualAllocEx(process, nullptr, pathBytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (remotePath) {
        if (WriteProcessMemory(process, remotePath, g_readerDll, pathBytes, nullptr)) {
            uintptr_t remoteKernel32 = 0;
            HMODULE localKernel32 = GetModuleHandleW(L"kernel32.dll");
            if (localKernel32 && RemoteModuleBase(process, L"KERNEL32.DLL", remoteKernel32)) {
                const uintptr_t localBase = reinterpret_cast<uintptr_t>(localKernel32);
                const uintptr_t loadLibrary = reinterpret_cast<uintptr_t>(
                    GetProcAddress(localKernel32, "LoadLibraryW"));
                const uintptr_t remoteLoadLibrary = remoteKernel32 + (loadLibrary - localBase);
                HANDLE thread = CreateRemoteThread(
                    process, nullptr, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(remoteLoadLibrary),
                    remotePath, 0, nullptr);
                if (thread) {
                    WaitForSingleObject(thread, 5000);
                    DWORD exitCode = 0;
                    GetExitCodeThread(thread, &exitCode);
                    ok = exitCode != 0;
                    CloseHandle(thread);
                }
            }
        }
        VirtualFreeEx(process, remotePath, 0, MEM_RELEASE);
    }
    CloseHandle(process);
    return ok;
}

void UpdateStatusText() {
    if (!g_menu) return;
    std::wstring text;
    if (!g_target) {
        text = L"MSI Player (Pie64) not found.\nStart the emulator and Free Fire, then wait a second.";
    } else if (!g_shared) {
        wchar_t buf[256]{};
        swprintf_s(buf, L"MSI Player PID %lu found.\n%s", g_targetPid,
                   g_injectedForPid
                       ? (g_lastInjectionOk ? L"Reader injected — waiting for shared state..."
                                            : L"Injection failed — restart the menu as administrator.")
                       : L"Connecting / injecting the read-only reader...");
        text = buf;
    } else if (!g_snapshotValid) {
        text = L"Reader connected. Waiting for a clean snapshot...";
    } else {
        wchar_t buf[512]{};
        swprintf_s(buf, L"%s%s\n%s  •  %u enemies / %u players",
                   StateName(g_snapshot.state),
                   g_snapshot.state == STATE_ERROR ? L"" : L"",
                   Utf8ToWide(g_snapshot.status).c_str(),
                   g_snapshot.enemyCount, g_snapshot.playerCount);
        text = buf;
        if (g_snapshot.state == STATE_ERROR)
            text += L"  (code " + std::to_wstring(g_snapshot.errorCode) + L")";
    }
    SetTextIfChanged(GetDlgItem(g_menu, IDC_STATUS), text);

    wchar_t libline[256]{};
    if (g_shared && g_snapshotValid && g_snapshot.libil2cppBase) {
        swprintf_s(libline, L"libil2cpp 0x%08llX   •   GameFacade 0x%08llX   •   CPU %u",
                   static_cast<unsigned long long>(g_snapshot.libil2cppBase),
                   static_cast<unsigned long long>(g_snapshot.gameFacade),
                   g_snapshot.cpuId);
    } else if (g_shared) {
        wcsncpy_s(libline, L"Reader connected — offsets: FF 1.135.1 / 2019121489 / arm32", _TRUNCATE);
    } else {
        wcsncpy_s(libline, L"Reader DLL: FFReader.dll  •  overlay: external Win32/GDI", _TRUNCATE);
    }
    SetTextIfChanged(GetDlgItem(g_menu, IDC_LIBLINE), libline);
}

struct GameViewport {
    HWND window = nullptr;
    int width = 0;
    int height = 0;
    POINT origin{0, 0};
};

struct ViewportSearch {
    HWND best = nullptr;
    LONG bestArea = 0;
};

BOOL CALLBACK FindViewportProc(HWND window, LPARAM parameter) {
    if (!IsWindowVisible(window)) return TRUE;
    RECT client{};
    if (!GetClientRect(window, &client)) return TRUE;
    const LONG area = (client.right - client.left) * (client.bottom - client.top);
    auto *search = reinterpret_cast<ViewportSearch *>(parameter);
    if (area > search->bestArea) {
        search->bestArea = area;
        search->best = window;
    }
    return TRUE;
}

bool GetGameViewport(GameViewport &viewport) {
    if (!g_target || !IsWindow(g_target)) return false;
    ViewportSearch search{};
    EnumChildWindows(g_target, FindViewportProc, reinterpret_cast<LPARAM>(&search));
    HWND window = search.best ? search.best : g_target;
    RECT client{};
    if (!GetClientRect(window, &client) || client.right < 100 || client.bottom < 100) return false;
    POINT origin{client.left, client.top};
    ClientToScreen(window, &origin);
    viewport.window = window;
    viewport.width = client.right - client.left;
    viewport.height = client.bottom - client.top;
    viewport.origin = origin;
    return true;
}

void UpdateOverlayPlacement() {
    const bool enabled = IsChecked(IDC_ENABLE);
    const bool inMatch = g_snapshotValid && g_snapshot.state == STATE_IN_MATCH;
    const bool targetUsable = g_target && IsWindow(g_target) && IsWindowVisible(g_target) && !IsIconic(g_target);
    if (!enabled || !inMatch || !targetUsable) {
        if (g_overlayShown) {
            ShowWindow(g_overlay, SW_HIDE);
            g_overlayShown = false;
        }
        return;
    }
    GameViewport viewport;
    if (!GetGameViewport(viewport)) {
        if (g_overlayShown) {
            ShowWindow(g_overlay, SW_HIDE);
            g_overlayShown = false;
        }
        return;
    }
    RECT current{};
    const bool changed = !g_overlayShown || !GetWindowRect(g_overlay, &current) ||
                         current.left != viewport.origin.x || current.top != viewport.origin.y ||
                         current.right - current.left != viewport.width ||
                         current.bottom - current.top != viewport.height;
    if (changed) {
        SetWindowPos(g_overlay, HWND_TOPMOST, viewport.origin.x, viewport.origin.y,
                     viewport.width, viewport.height,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
        g_overlayShown = true;
        if (g_menu && IsWindowVisible(g_menu))
            SetWindowPos(g_menu, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    const bool streamer = IsChecked(IDC_STREAMER);
    if (streamer != g_wasStreamer) {
        SetWindowDisplayAffinity(g_overlay, streamer ? WDA_EXCLUDEFROMCAPTURE : WDA_NONE);
        g_wasStreamer = streamer;
    }
}

void ConnectionTick() {
    HWND game = FindGameWindow();
    if (!game) {
        g_target = nullptr;
        g_targetPid = 0;
        g_injectedForPid = false;
        g_lastInjectionOk = false;
        CloseShared();
        return;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(game, &pid);
    if (pid != g_targetPid) {
        CloseShared();
        g_targetPid = pid;
        g_injectedForPid = false;
        g_lastInjectionOk = false;
        g_lastInjectTick = 0;
    }
    g_target = game;
    if (g_shared && g_snapshotValid && g_snapshot.pid != 0 && g_snapshot.pid != pid) {
        CloseShared();
        g_injectedForPid = false;
        g_lastInjectionOk = false;
        g_lastInjectTick = 0;
    }
    if (!g_shared) {
        if (OpenShared()) return;
        if (!g_injectedForPid && GetTickCount64() - g_lastInjectTick > 3000) {
            g_lastInjectTick = GetTickCount64();
            g_lastInjectionOk = InjectReader(pid);
            g_injectedForPid = true;
            if (g_lastInjectionOk) OpenShared();
        }
    }
}

bool ProjectPoint(const float m[16], const Vec3 &p, int width, int height, float &x, float &y);
void UpdateAimbotCommand();

void RenderTick() {
    ++g_tickFrame;
    if (g_shared) {
        SharedState next{};
        if (ReadSnapshot(next)) {
            g_snapshot = next;
            g_snapshotValid = true;
        } else if (g_snapshotValid && g_snapshot.state != STATE_ERROR) {
            g_snapshotValid = false;
        }
    } else {
        g_snapshotValid = false;
    }
    UpdateAimbotCommand();
    if (g_tickFrame % 60 == 0) ConnectionTick();
    UpdateStatusText();
    UpdateOverlayPlacement();
    if (g_overlayShown) InvalidateRect(g_overlay, nullptr, FALSE);
}

bool ProjectPoint(const float m[16], const Vec3 &p, int width, int height, float &x, float &y) {
    const float cx = p.x * m[0] + p.y * m[4] + p.z * m[8] + m[12];
    const float cy = p.x * m[1] + p.y * m[5] + p.z * m[9] + m[13];
    const float cw = p.x * m[3] + p.y * m[7] + p.z * m[11] + m[15];
    if (cw < 0.001f) return false;
    x = static_cast<float>(width) * 0.5f + (cx / cw) * (static_cast<float>(width) * 0.5f);
    y = static_cast<float>(height) * 0.5f - (cy / cw) * (static_cast<float>(height) * 0.5f);
    return std::isfinite(x) && std::isfinite(y) && std::fabs(x) < 50000.0f && std::fabs(y) < 50000.0f;
}

void UpdateAimbotCommand() {
    if (!g_shared) return;
    bool active = g_snapshotValid && g_snapshot.state == STATE_IN_MATCH &&
                  g_snapshot.playerCount > 0 && IsChecked(IDC_ENABLE) &&
                  IsChecked(IDC_AIMBOT) && g_target && IsWindow(g_target);
    if (active) {
        HWND foreground = GetForegroundWindow();
        DWORD foregroundPid = 0;
        GetWindowThreadProcessId(foreground, &foregroundPid);
        if (foregroundPid != g_targetPid) active = false;
    }
    if (!active) {
        ClearAimbotCommand();
        return;
    }
    g_shared->aim.requestTick = GetTickCount64();
    std::atomic_thread_fence(std::memory_order_release);
    g_shared->aim.held = 1;
}

bool IsZeroVec(const Vec3 &v) {
    return std::fabs(v.x) < 0.0001f && std::fabs(v.y) < 0.0001f && std::fabs(v.z) < 0.0001f;
}

void DrawSpan(HDC dc, int x1, int y1, int x2, int y2, COLORREF color, int thickness) {
    HPEN pen = CreatePen(PS_SOLID, thickness, color);
    HGDIOBJ old = SelectObject(dc, pen);
    MoveToEx(dc, x1, y1, nullptr);
    LineTo(dc, x2, y2);
    SelectObject(dc, old);
    DeleteObject(pen);
}

void DrawColoredLine(HDC dc, float x1, float y1, float x2, float y2, COLORREF color) {
    const int ix1 = static_cast<int>(std::lround(x1)), iy1 = static_cast<int>(std::lround(y1));
    const int ix2 = static_cast<int>(std::lround(x2)), iy2 = static_cast<int>(std::lround(y2));
    DrawSpan(dc, ix1, iy1, ix2, iy2, COLOR_SHADOW, 5);
    DrawSpan(dc, ix1, iy1, ix2, iy2, color, 2);
}

void RenderOverlay(HDC dc, int width, int height) {
    RECT all{0, 0, width, height};
    HBRUSH black = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(dc, &all, black);
    DeleteObject(black);
    if (!g_snapshotValid || g_snapshot.state != STATE_IN_MATCH || g_snapshot.playerCount == 0)
        return;
    const bool showBoxes = IsChecked(IDC_BOX);
    const bool showSkeleton = IsChecked(IDC_SKELETON);
    const bool showNames = IsChecked(IDC_NAMES);
    const bool showHealth = IsChecked(IDC_HEALTH);
    const bool showTeam = IsChecked(IDC_TEAM);
    const int maxDistance = GetDlgItemInt(g_menu, IDC_DIST, nullptr, FALSE);
    float view[16]{};
    memcpy(view, g_snapshot.view, sizeof(view));

    const int count = std::min<int>(g_snapshot.playerCount, MAX_PLAYERS);
    HFONT oldFont = static_cast<HFONT>(SelectObject(dc, g_fontBody));
    SetBkMode(dc, TRANSPARENT);
    for (int i = 0; i < count; ++i) {
        const PlayerSnapshot &p = g_snapshot.players[i];
        if (p.flags & FLAG_TEAMMATE) {
            if (!showTeam) continue;
        }
        if (p.flags & FLAG_DEAD) continue;
        if (maxDistance > 0 && p.distance > static_cast<float>(maxDistance)) continue;
        const COLORREF color = (p.flags & FLAG_TEAMMATE) ? COLOR_TEAM :
                               (p.flags & FLAG_KNOCKED) ? COLOR_KNOCKED : COLOR_ENEMY;

        float sx[MAX_BONE_POINTS]{}, sy[MAX_BONE_POINTS]{};
        bool valid[MAX_BONE_POINTS]{};
        for (int b = 0; b < MAX_BONE_POINTS; ++b) {
            if (IsZeroVec(p.bones[b])) continue;
            valid[b] = ProjectPoint(view, p.bones[b], width, height, sx[b], sy[b]);
        }
        if (!valid[BONE_HEAD]) continue;
        float top = sy[BONE_HEAD];
        float bottom = top;
        for (int b = BONE_KNEE_A; b <= BONE_HAND_WEAPON; ++b)
            if (valid[b]) bottom = std::max(bottom, sy[b]);
        if (valid[BONE_HIPS]) bottom = std::max(bottom, sy[BONE_HIPS]);
        if (bottom < top + 8.0f) continue;
        float boxHeight = bottom - top;
        float boxWidth = boxHeight * 0.48f;
        float left = sx[BONE_HEAD] - boxWidth * 0.5f;
        float right = sx[BONE_HEAD] + boxWidth * 0.5f;
        float topY = top;
        float bottomY = bottom;
        if (right < -32 || left > width + 32 || bottomY < -32 || topY > height + 32) continue;

        if (maxDistance > 0 && p.distance > 0 && p.distance > maxDistance) continue;

        if (showSkeleton && (p.flags & FLAG_SKELETON_VALID)) {
            // TAPRO's documented skeleton: there is no usable neck bone, so
            // derive neck from the shoulder midpoint and derive two hip
            // sockets from the central hips + shoulder width.
            const Vec3 &a = p.bones[BONE_SHOULDER_A];
            const Vec3 &b = p.bones[BONE_SHOULDER_B];
            const Vec3 &hips = p.bones[BONE_HIPS];
            if (valid[BONE_SHOULDER_A] && valid[BONE_SHOULDER_B] && valid[BONE_HIPS]) {
                const Vec3 neckWorld{(a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f, (a.z + b.z) * 0.5f};
                const Vec3 side{(b.x - a.x) * 0.3f, (b.y - a.y) * 0.3f, (b.z - a.z) * 0.3f};
                const Vec3 hipA{hips.x - side.x, hips.y - side.y, hips.z - side.z};
                const Vec3 hipB{hips.x + side.x, hips.y + side.y, hips.z + side.z};
                float nx = 0, ny = 0, hax = 0, hay = 0, hbx = 0, hby = 0;
                if (ProjectPoint(view, neckWorld, width, height, nx, ny) &&
                    ProjectPoint(view, hipA, width, height, hax, hay) &&
                    ProjectPoint(view, hipB, width, height, hbx, hby)) {
                    DrawColoredLine(dc, sx[BONE_HEAD], sy[BONE_HEAD], nx, ny, color);
                    DrawColoredLine(dc, nx, ny, sx[BONE_HIPS], sy[BONE_HIPS], color);
                    if (valid[BONE_ELBOW_A] && valid[BONE_HAND_A]) {
                        DrawColoredLine(dc, nx, ny, sx[BONE_SHOULDER_A], sy[BONE_SHOULDER_A], color);
                        DrawColoredLine(dc, sx[BONE_SHOULDER_A], sy[BONE_SHOULDER_A],
                                        sx[BONE_ELBOW_A], sy[BONE_ELBOW_A], color);
                        DrawColoredLine(dc, sx[BONE_ELBOW_A], sy[BONE_ELBOW_A],
                                        sx[BONE_HAND_A], sy[BONE_HAND_A], color);
                    }
                    if (valid[BONE_ELBOW_B] && valid[BONE_HAND_B]) {
                        DrawColoredLine(dc, nx, ny, sx[BONE_SHOULDER_B], sy[BONE_SHOULDER_B], color);
                        DrawColoredLine(dc, sx[BONE_SHOULDER_B], sy[BONE_SHOULDER_B],
                                        sx[BONE_ELBOW_B], sy[BONE_ELBOW_B], color);
                        DrawColoredLine(dc, sx[BONE_ELBOW_B], sy[BONE_ELBOW_B],
                                        sx[BONE_HAND_B], sy[BONE_HAND_B], color);
                    }
                    if (valid[BONE_KNEE_A] && valid[BONE_FOOT_A]) {
                        DrawColoredLine(dc, sx[BONE_HIPS], sy[BONE_HIPS], hax, hay, color);
                        DrawColoredLine(dc, hax, hay, sx[BONE_KNEE_A], sy[BONE_KNEE_A], color);
                        DrawColoredLine(dc, sx[BONE_KNEE_A], sy[BONE_KNEE_A],
                                        sx[BONE_FOOT_A], sy[BONE_FOOT_A], color);
                    }
                    if (valid[BONE_KNEE_B] && valid[BONE_FOOT_B]) {
                        DrawColoredLine(dc, sx[BONE_HIPS], sy[BONE_HIPS], hbx, hby, color);
                        DrawColoredLine(dc, hbx, hby, sx[BONE_KNEE_B], sy[BONE_KNEE_B], color);
                        DrawColoredLine(dc, sx[BONE_KNEE_B], sy[BONE_KNEE_B],
                                        sx[BONE_FOOT_B], sy[BONE_FOOT_B], color);
                    }
                }
            }
        }

        if (showBoxes) {
            HPEN pen = CreatePen(PS_SOLID, 2, color);
            HGDIOBJ old = SelectObject(dc, pen);
            HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
            Rectangle(dc, static_cast<int>(left), static_cast<int>(topY),
                      static_cast<int>(right), static_cast<int>(bottomY));
            SelectObject(dc, oldBrush);
            SelectObject(dc, old);
            DeleteObject(pen);
        }

        if (showHealth && p.health > 0) {
            const int barX = static_cast<int>(left) - 8;
            const int barTop = static_cast<int>(topY);
            const int barBottom = static_cast<int>(bottomY);
            const int barHeight = std::max(1, barBottom - barTop);
            RECT back{barX, barTop, barX + 4, barBottom};
            RECT fill{barX, barBottom, barX + 4, barBottom};
            SetBkColor(dc, RGB(20, 20, 20));
            ExtTextOutW(dc, 0, 0, ETO_OPAQUE, &back, L"", 0, nullptr);
            const float ratio = std::min(1.0f, std::max(0.0f, static_cast<float>(p.health) / 200.0f));
            fill.top = barBottom - static_cast<int>(std::lround(barHeight * ratio));
            SetBkColor(dc, color);
            ExtTextOutW(dc, 0, 0, ETO_OPAQUE, &fill, L"", 0, nullptr);
        }

        const std::wstring name = showNames ? Utf8ToWide(p.name) : L"";
        if (!name.empty()) {
            SIZE textSize{};
            GetTextExtentPoint32W(dc, name.c_str(), static_cast<int>(name.size()), &textSize);
            const int textX = static_cast<int>((left + right) * 0.5f) - textSize.cx / 2;
            const int textY = static_cast<int>(topY) - textSize.cy - 4;
            SetTextColor(dc, RGB(0, 0, 0));
            TextOutW(dc, textX + 1, textY + 1, name.c_str(), static_cast<int>(name.size()));
            SetTextColor(dc, color);
            TextOutW(dc, textX, textY, name.c_str(), static_cast<int>(name.size()));
        }
    }
    SelectObject(dc, oldFont);
}

HWND CreateControl(const wchar_t *className, const wchar_t *text, DWORD style,
                   int x, int y, int width, int height, int id, HFONT font) {
    HWND control = CreateWindowExW(0, className, text, WS_CHILD | WS_VISIBLE | style,
                                   x, y, width, height, g_menu,
                                   reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
    if (control && font) SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    return control;
}

void CreateMenuControls(HWND window) {
    g_menu = window;
    CreateControl(L"STATIC", L"FF EXTERNAL  /  MSI APP PLAYER", SS_LEFT, 20, 14, 440, 32, IDC_HEADER, g_fontHeader);
    CreateControl(L"STATIC", L"Free Fire 1.135.1  •  build 2019121489  •  arm32", SS_LEFT, 21, 48, 440, 20,
                  IDC_SUBTITLE, g_fontSmall);
    HWND status = CreateControl(L"STATIC", L"Connecting...", SS_LEFT | SS_NOPREFIX | WS_BORDER,
                                20, 76, 440, 58, IDC_STATUS, g_fontBody);
    (void)status;
    CreateControl(L"BUTTON", L"Enable ESP (F8)", BS_AUTOCHECKBOX | WS_TABSTOP, 20, 146, 190, 24,
                  IDC_ENABLE, g_fontBody);
    CreateControl(L"BUTTON", L"Boxes", BS_AUTOCHECKBOX | WS_TABSTOP, 250, 146, 180, 24, IDC_BOX, g_fontBody);
    CreateControl(L"BUTTON", L"Skeleton", BS_AUTOCHECKBOX | WS_TABSTOP, 20, 174, 190, 24,
                  IDC_SKELETON, g_fontBody);
    CreateControl(L"BUTTON", L"Names", BS_AUTOCHECKBOX | WS_TABSTOP, 250, 174, 180, 24, IDC_NAMES, g_fontBody);
    CreateControl(L"BUTTON", L"Health", BS_AUTOCHECKBOX | WS_TABSTOP, 20, 202, 190, 24,
                  IDC_HEALTH, g_fontBody);
    CreateControl(L"BUTTON", L"Show teammates", BS_AUTOCHECKBOX | WS_TABSTOP, 250, 202, 180, 24,
                  IDC_TEAM, g_fontBody);
    CreateControl(L"BUTTON", L"Hide from screen capture", BS_AUTOCHECKBOX | WS_TABSTOP, 20, 230, 210, 24,
                  IDC_STREAMER, g_fontBody);
    CreateControl(L"BUTTON", L"Aimbot (auto)", BS_AUTOCHECKBOX | WS_TABSTOP, 250, 230, 180, 24,
                  IDC_AIMBOT, g_fontBody);
    CreateControl(L"STATIC", L"Max distance (m):", SS_LEFT, 20, 264, 120, 22, IDC_DIST_LABEL, g_fontBody);
    CreateControl(L"EDIT", L"350", ES_NUMBER | ES_LEFT | WS_BORDER | ES_AUTOHSCROLL,
                  142, 261, 55, 24, IDC_DIST, g_fontBody);
    CreateControl(L"STATIC", L"0 = all", SS_LEFT, 205, 264, 80, 22, IDC_DIST_HINT, g_fontSmall);
    CreateControl(L"BUTTON", L"Reconnect / Inject", BS_PUSHBUTTON | WS_TABSTOP, 20, 298, 190, 30,
                  IDC_RECONNECT, g_fontBody);
    CreateControl(L"BUTTON", L"Quit", BS_PUSHBUTTON | WS_TABSTOP, 220, 298, 100, 30, IDC_QUIT, g_fontBody);
    CreateControl(L"STATIC", L"Aimbot swaps all eligible enemy colliders to head; game aim assist does the rest.\r\n"
                             L"No anti-cheat bypass or detection guarantee.", SS_LEFT, 20, 342, 440, 44,
                  IDC_FOOTER, g_fontSmall);
    CreateControl(L"STATIC", L"", SS_LEFT, 20, 392, 440, 25, IDC_LIBLINE, g_fontSmall);

    SendMessageW(GetDlgItem(window, IDC_ENABLE), BM_SETCHECK, BST_CHECKED, 0);
    SendMessageW(GetDlgItem(window, IDC_BOX), BM_SETCHECK, BST_CHECKED, 0);
    SendMessageW(GetDlgItem(window, IDC_SKELETON), BM_SETCHECK, BST_CHECKED, 0);
    SendMessageW(GetDlgItem(window, IDC_NAMES), BM_SETCHECK, BST_CHECKED, 0);
    SendMessageW(GetDlgItem(window, IDC_HEALTH), BM_SETCHECK, BST_CHECKED, 0);
    SendMessageW(GetDlgItem(window, IDC_STREAMER), BM_SETCHECK, BST_UNCHECKED, 0);
    SendMessageW(GetDlgItem(window, IDC_AIMBOT), BM_SETCHECK, BST_UNCHECKED, 0);
}

void RegisterOverlayClass() {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = [](HWND window, UINT message, WPARAM wparam, LPARAM lparam) -> LRESULT {
        switch (message) {
        case WM_NCHITTEST: return HTTRANSPARENT;
        case WM_ERASEBKGND: return 1;
        case WM_PAINT: {
            PAINTSTRUCT paint{};
            HDC dc = BeginPaint(window, &paint);
            RECT rect{};
            GetClientRect(window, &rect);
            if (rect.right > 0 && rect.bottom > 0) RenderOverlay(dc, rect.right, rect.bottom);
            EndPaint(window, &paint);
            return 0;
        }
        default: return DefWindowProcW(window, message, wparam, lparam);
        }
    };
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"FFExternalOverlayWindow";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);
}

LRESULT CALLBACK MenuWindowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_CREATE: {
        g_menu = window;
        CreateMenuControls(window);
        RegisterOverlayClass();
        g_overlay = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE,
            L"FFExternalOverlayWindow", L"", WS_POPUP, 0, 0, 100, 100, nullptr, nullptr,
            GetModuleHandleW(nullptr), nullptr);
        if (g_overlay)
            SetLayeredWindowAttributes(g_overlay, RGB(0, 0, 0), 255, LWA_COLORKEY);
        SetTimer(window, TIMER_RENDER, 16, nullptr);
        ConnectionTick();
        UpdateStatusText();
        return 0;
    }
    case WM_TIMER:
        if (wparam == TIMER_RENDER) RenderTick();
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wparam)) {
        case IDC_RECONNECT:
            CloseShared();
            g_injectedForPid = false;
            g_lastInjectionOk = false;
            g_lastInjectTick = 0;
            ConnectionTick();
            UpdateStatusText();
            break;
        case IDC_QUIT:
            DestroyWindow(window);
            break;
        case IDC_ENABLE:
            if (HIWORD(wparam) == BN_CLICKED) UpdateOverlayPlacement();
            break;
        default:
            break;
        }
        return 0;
    case WM_HOTKEY:
        if (wparam == 1) {
            const bool current = IsChecked(IDC_ENABLE);
            SendMessageW(GetDlgItem(window, IDC_ENABLE), BM_SETCHECK, current ? BST_UNCHECKED : BST_CHECKED, 0);
            UpdateOverlayPlacement();
        }
        return 0;
    case WM_DESTROY:
        KillTimer(window, TIMER_RENDER);
        if (g_overlay) DestroyWindow(g_overlay);
        CloseShared();
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(window, message, wparam, lparam);
    }
}

bool RegisterMenuClass(HINSTANCE instance) {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = MenuWindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = L"FFExternalMenuWindow";
    return RegisterClassExW(&wc) != 0;
}

} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    wchar_t modulePath[MAX_PATH]{};
    GetModuleFileNameW(instance, modulePath, MAX_PATH);
    wchar_t *lastSlash = wcsrchr(modulePath, L'\\');
    if (lastSlash) {
        lastSlash[1] = 0;
        swprintf_s(g_readerDll, L"%sFFReader.dll", modulePath);
    }
    g_fontBody = CreateFontW(-16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                             OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                             DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    g_fontHeader = CreateFontW(-25, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                               DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    g_fontSmall = CreateFontW(-13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                              DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

    if (!RegisterMenuClass(instance)) {
        MessageBoxW(nullptr, L"Could not register the menu window.", L"FF External", MB_ICONERROR);
        return 1;
    }
    RECT windowRect{0, 0, 480, 428};
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    const DWORD exStyle = WS_EX_APPWINDOW | WS_EX_TOPMOST;
    AdjustWindowRectEx(&windowRect, style, FALSE, exStyle);
    HWND menu = CreateWindowExW(exStyle, L"FFExternalMenuWindow", L"FF External — MSI Player ESP",
                                style, CW_USEDEFAULT, CW_USEDEFAULT,
                                windowRect.right - windowRect.left, windowRect.bottom - windowRect.top,
                                nullptr, nullptr, instance, nullptr);
    if (!menu) {
        MessageBoxW(nullptr, L"Could not create the menu window.", L"FF External", MB_ICONERROR);
        return 1;
    }
    RegisterHotKey(menu, 1, 0, VK_F8);
    ShowWindow(menu, showCommand);
    UpdateWindow(menu);
    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    if (g_fontBody) DeleteObject(g_fontBody);
    if (g_fontHeader) DeleteObject(g_fontHeader);
    if (g_fontSmall) DeleteObject(g_fontSmall);
    return static_cast<int>(message.wParam);
}
