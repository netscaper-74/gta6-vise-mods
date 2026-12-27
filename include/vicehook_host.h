// ViceHook (Victory Bogdy) runs VISE plugins too, with two differences: it calls the game build "Xbox Series 1.0.2.1",
// and the game may be the program itself, with no larp-image-* or clancy-image-* module to look for.
#pragma once
#include <windows.h>
#include <psapi.h>
#include <string.h>
#include "vise.h"

constexpr uint32_t kGameStamp = 1794606036;  // 1.0.2.1

inline bool IsKnownBuild(const vise_target_image_info_v1& t) {
    return t.coff_timestamp == kGameStamp || (t.build.len == 7 && memcmp(t.build.data, "1.0.2.1", 7) == 0);
}

// A runner gives the game's own DLLs such names too (larp-image-<hash>.dll): only the game itself is large
// enough to hold what the mods read. `needs`: how far into it that is.
inline bool ReachesTo(HMODULE m, uint64_t needs) {
    MODULEINFO mi{};
    return GetModuleInformation(GetCurrentProcess(), m, &mi, sizeof(mi)) && mi.SizeOfImage > needs;
}

// The access itself, in a function of its own: every compiler then lets the caller's __except catch it.
template <class T> __declspec(noinline) void RawRead(uintptr_t a, T& o) { o = *(volatile T*)a; }
template <class T> __declspec(noinline) void RawWrite(uintptr_t a, T v) { *(volatile T*)a = v; }

// Where the host says the game is, only on a host that is not VISE itself; 0 if it is not the build these mods know.
// `needs`: how far into the game the mod reads.
inline uintptr_t HostGameImage(const vise_host_api_v1* host, uint64_t needs) {
    if (!host || !host->target_image || GetModuleHandleW(L"vise_core.dll")) return 0;
    vise_target_image_info_v1 t{};
    t.size = sizeof(t);
    if (host->target_image(host->ctx, &t) != VISE_OK || !t.base_address) return 0;
    return t.coff_timestamp == kGameStamp && t.image_size > needs ? (uintptr_t)t.base_address : 0;
}