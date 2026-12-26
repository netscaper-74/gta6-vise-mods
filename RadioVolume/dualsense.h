// dualsense.h - reads a DualSense (or DualSense Edge) straight from Windows, without SDL3.
// Part of the Clancy version of LoronsoDev's RadioVolume - MIT License (see LICENSE)
//
// RadioVolume reads the pad through the runner's SDL3.dll. Clancy does not ship that file: it reads
// PlayStation pads itself. This opens the pad a second time, read-only and shared. Windows gives
// every reader its own copy of the pad's reports, so the game misses nothing.
#pragma once

#include <windows.h>
#include <setupapi.h>
#include <hidsdi.h>
#include <cstdint>
#include <cwctype>
#include <string>
#include <vector>

namespace ds {

constexpr size_t kUsbReport = 64, kBluetoothReport = 78;

// Whether a HID device path is a DualSense's. By cable the ids read "vid_054c&pid_0ce6", by
// Bluetooth "vid&0002054c_pid&0ce6"; the Edge is 0df2.
inline bool IsPadPath(const wchar_t* path) {
    std::wstring p(path);
    for (wchar_t& c : p) c = (wchar_t)towlower(c);
    if (p.find(L"vid_054c") == p.npos && p.find(L"vid&0002054c") == p.npos) return false;
    for (const wchar_t* pid : {L"pid_0ce6", L"pid&0ce6", L"pid_0df2", L"pid&0df2"})
        if (p.find(pid) != p.npos) return true;
    return false;
}

// The left stick pushed up / down counts as a button too, numbered past SDL3's own (which end at 25).
constexpr int kStickUp = 28, kStickDown = 29;

// Which of the two the stick at x, y presses (-1 .. 1, down is +): at least half way, and more up or
// down than sideways, so that steering does not count. -1: neither.
inline int StickButton(float x, float y) {
    const float ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
    if (ay < 0.5f || ay <= ax) return -1;
    return y < 0 ? kStickUp : kStickDown;
}

// The buttons held in one report, as bits numbered like SDL3's gamepad buttons (bit 0 = A / cross
// ... bit 14 = D-pad right), so the settings mean the same on every launcher.
inline uint32_t Buttons(const uint8_t* r, size_t n) {
    const uint8_t* b;                                              // d-pad + shapes, then shoulders
    const uint8_t* s;                                              // left stick: x, y (0 = left / up)
    if (n == kUsbReport && r[0] == 0x01) { b = r + 8; s = r + 1; }                // cable
    else if (n == kBluetoothReport && r[0] == 0x31) { b = r + 9; s = r + 2; }     // Bluetooth, full report
    else if ((n == 10 || n == kBluetoothReport) && r[0] == 0x01) { b = r + 5; s = r + 1; }  // Bluetooth, short report
    else return 0;

    uint32_t out = 0;
    auto set = [&](bool held, int button) { if (held) out |= 1u << button; };
    const int stick = StickButton((s[0] - 127.5f) / 127.5f, (s[1] - 127.5f) / 127.5f);
    if (stick >= 0) set(true, stick);
    const int hat = b[0] & 0x0F;                                   // 0 = up, clockwise, 8 = released
    set(hat == 7 || hat == 0 || hat == 1, 11);                     // d-pad up
    set(hat >= 3 && hat <= 5, 12);                                 // down
    set(hat >= 5 && hat <= 7, 13);                                 // left
    set(hat >= 1 && hat <= 3, 14);                                 // right
    set(b[0] & 0x20, 0);                                           // cross    = A
    set(b[0] & 0x40, 1);                                           // circle   = B
    set(b[0] & 0x10, 2);                                           // square   = X
    set(b[0] & 0x80, 3);                                           // triangle = Y
    set(b[1] & 0x10, 4);                                           // create   = View
    set(b[1] & 0x20, 6);                                           // options  = Menu
    set(b[1] & 0x40, 7);                                           // L3       = LS
    set(b[1] & 0x80, 8);                                           // R3       = RS
    set(b[1] & 0x01, 9);                                           // L1       = LB
    set(b[1] & 0x02, 10);                                          // R1       = RB
    return out;
}

// One pad, polled from a single thread. Nothing here ever waits for the pad.
struct Pad {
    HANDLE     file = INVALID_HANDLE_VALUE;
    OVERLAPPED ov{};
    uint8_t    report[kBluetoothReport] = {};
    DWORD      reportLen = 0;
    bool       reading = false, wasWanted = false;
    uint32_t   buttons = 0;
    ULONGLONG  searchAt = 0;

    bool IsOpen() const { return file != INVALID_HANDLE_VALUE; }
    bool Down(int b) const { return b >= 0 && b < 32 && ((buttons >> b) & 1); }

    bool OpenPath(const wchar_t* path) {
        HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                               OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
        if (h == INVALID_HANDLE_VALUE) return false;
        PHIDP_PREPARSED_DATA data = nullptr;
        HIDP_CAPS caps{};
        bool ok = HidD_GetPreparsedData(h, &data) && HidP_GetCaps(data, &caps) == HIDP_STATUS_SUCCESS;
        if (data) HidD_FreePreparsedData(data);
        ok = ok && (caps.InputReportByteLength == kUsbReport || caps.InputReportByteLength == kBluetoothReport);
        HANDLE ev = ok ? CreateEventW(nullptr, TRUE, FALSE, nullptr) : nullptr;
        if (!ev) { CloseHandle(h); return false; }
        file = h; ov = {}; ov.hEvent = ev; reportLen = caps.InputReportByteLength; reading = false;
        return true;
    }

    bool Open() {
        GUID hid; HidD_GetHidGuid(&hid);
        HDEVINFO list = SetupDiGetClassDevsW(&hid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
        if (list == INVALID_HANDLE_VALUE) return false;
        SP_DEVICE_INTERFACE_DATA it{}; it.cbSize = sizeof(it);
        for (DWORD i = 0; !IsOpen() && SetupDiEnumDeviceInterfaces(list, nullptr, &hid, i, &it); i++) {
            DWORD need = 0;
            SetupDiGetDeviceInterfaceDetailW(list, &it, nullptr, 0, &need, nullptr);
            if (need < sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W)) continue;
            std::vector<uint8_t> mem(need);
            auto* d = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(mem.data());
            d->cbSize = sizeof(*d);
            if (SetupDiGetDeviceInterfaceDetailW(list, &it, d, need, nullptr, nullptr) && IsPadPath(d->DevicePath))
                OpenPath(d->DevicePath);
        }
        SetupDiDestroyDeviceInfoList(list);
        return IsOpen();
    }

    void Close() {
        if (IsOpen()) {
            // Windows still writes into our buffer until a cancelled read has really ended
            if (reading) { DWORD n = 0; CancelIoEx(file, &ov); GetOverlappedResult(file, &ov, &n, TRUE); }
            CloseHandle(file);
            CloseHandle(ov.hEvent);
        }
        file = INVALID_HANDLE_VALUE; ov = {}; reading = false; buttons = 0;
    }

    // wanted: the pad matters right now (the radio wheel is open). Otherwise nothing is read. The pad
    // stays open between two uses; unplugged, it is looked for again at most once a second.
    void Poll(bool wanted, ULONGLONG now) {
        if (!wanted) { buttons = 0; wasWanted = false; return; }
        if (!IsOpen()) {
            if (now < searchAt) return;
            searchAt = now + 1000;
            if (!Open()) return;
        }
        if (!wasWanted) {                                          // what queued up meanwhile is old news
            wasWanted = true;
            if (reading && !Finish(nullptr)) return;
            HidD_FlushQueue(file);
        }
        for (int i = 0; i < 64; i++) {                             // up to the newest report
            DWORD n = 0;
            if (!reading) {
                ResetEvent(ov.hEvent);
                if (ReadFile(file, report, reportLen, &n, &ov)) { buttons = Buttons(report, n); continue; }
                if (GetLastError() != ERROR_IO_PENDING) { Close(); return; }
                reading = true;
            }
            if (!Finish(&n)) return;
            if (!reading && n) buttons = Buttons(report, n);
        }
    }

private:
    // Ends the read under way if its report is there. False: nothing more to do in this poll.
    bool Finish(DWORD* got) {
        DWORD n = 0;
        if (GetOverlappedResult(file, &ov, &n, FALSE)) { reading = false; if (got) *got = n; return true; }
        const DWORD e = GetLastError();
        if (e == ERROR_IO_INCOMPLETE) return got == nullptr;       // still waiting: fine before a flush
        reading = false;
        if (e != ERROR_OPERATION_ABORTED) Close();                 // unplugged
        return false;
    }
};

} // namespace ds
