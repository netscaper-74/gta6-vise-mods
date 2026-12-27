#include "RadioVolume.cpp"
#include <cstdio>
static int fails = 0;
static void check(const char* n, long long got, long long want) { printf("%s %s (got %lld want %lld)\n", got == want ? "PASS" : "FAIL", n, got, want); if (got != want) fails++; }
static void checks(const char* n, const char* got, const char* want) { bool ok = strcmp(got, want) == 0; printf("%s %s (got %s want %s)\n", ok ? "PASS" : "FAIL", n, got, want); if (!ok) fails++; }
int main() {
    GetTempPathA(MAX_PATH, g_iniPath); strcat_s(g_iniPath, "rv_test.ini"); DeleteFileA(g_iniPath);
    LoadSettings(true);
    check("default file created", GetFileAttributesA(g_iniPath) != INVALID_FILE_ATTRIBUTES, 1);
    check("on by default", g_enabled.load(), 1);
    WritePrivateProfileStringA("RadioVolume", "Enabled", "0", g_iniPath); LoadSettings(true);
    check("switched off", g_enabled.load(), 0);
    { g_held = true; OnTick(nullptr, 0); check("switched off: the wheel hint goes away", g_held.load(), 0); }
    WritePrivateProfileStringA("RadioVolume", "Enabled", nullptr, g_iniPath); LoadSettings(true);
    check("a file from an older version: on", g_enabled.load(), 1);
    check("default hold = DPadLeft (13)", g_padHold.code, 13);
    checks("default up icon", g_padUp.icon, "btn_y");
    checks("default down icon", g_padDown.icon, "btn_b");
    check("default key hold = Q", g_keyHold.code, 'Q');
    check("default key up = VK_UP", g_keyUp.code, VK_UP);
    WritePrivateProfileStringA("RadioVolume", "PadUp", "rb", g_iniPath);
    WritePrivateProfileStringA("RadioVolume", "PadDown", "LB", g_iniPath);
    WritePrivateProfileStringA("RadioVolume", "KeyUp", "pageup", g_iniPath);
    WritePrivateProfileStringA("RadioVolume", "KeyDown", "x", g_iniPath);
    WritePrivateProfileStringA("RadioVolume", "PadHold", "Banana", g_iniPath);   // not a setting any more: ignored
    LoadSettings(true);
    check("PadUp = RB (10)", g_padUp.code, 10); checks("PadUp icon", g_padUp.icon, "btn_rb");
    check("PadDown = LB (9)", g_padDown.code, 9);
    check("KeyUp = PageUp", g_keyUp.code, VK_PRIOR);
    check("KeyDown = X", g_keyDown.code, 'X'); checks("KeyDown name", g_keyDown.name, "X");
    check("PadHold in the file is ignored (fixed DPadLeft)", g_padHold.code, 13);
    DeleteFileA(g_iniPath);
    check("hold is fixed to DPadLeft", g_padHold.code, 13);
    check("hold key is fixed to Q", g_keyHold.code, 'Q');
    DeleteFileA(g_iniPath);
    // ViceHook (Victory Bogdy): its own name for the build, and the game as the program itself
    {
        static vise_target_image_info_v1 t; static vise_status_t st;
        t = {}; t.size = sizeof(t); t.coff_timestamp = kGameStamp; t.base_address = 0x140000000; t.image_size = 0xB06D000; st = VISE_OK;
        vise_host_api_v1 h{}; h.size = sizeof(h);
        h.target_image = [](void*, vise_target_image_info_v1* o) -> vise_status_t { *o = t; return st; };
        auto name = [](const char* n) { t.build = {n, strlen(n)}; };
        name("Xbox Series 1.0.2.1");
        check("ViceHook: build known", IsKnownBuild(t), 1);
        check("ViceHook: the game's address", (long long)HostGameImage(&h, 0x9F15E9C), 0x140000000);
        check("ViceHook: never past the end of the game", (long long)HostGameImage(&h, 0xB06D000), 0);
        st = VISE_ERR_UNAVAILABLE; check("ViceHook: game not there yet", (long long)HostGameImage(&h, 16), 0); st = VISE_OK;
        t.coff_timestamp = 5; name("Xbox Series 1.0.3.0");
        check("another build refused", IsKnownBuild(t), 0);
        check("another build: no address", (long long)HostGameImage(&h, 16), 0);
        t.coff_timestamp = 0; name("1.0.2.1"); check("VISE: build known", IsKnownBuild(t), 1);
    }
    // the game's own DLLs carry the same kind of name in the runner's cache: they are not the game
    {
        char from[MAX_PATH], to[MAX_PATH];
        GetSystemDirectoryA(from, MAX_PATH); strcat_s(from, "\\version.dll");
        GetTempPathA(MAX_PATH, to); strcat_s(to, "larp-image-0000000000000001.dll");
        CopyFileA(from, to, FALSE);
        HMODULE m = LoadLibraryA(to);
        check("a small larp-image is loaded", m != nullptr, 1);
        check("a small larp-image is not the game", (long long)FindLarpImage(), 0);
        if (m) FreeLibrary(m);
        DeleteFileA(to);
    }
    { int v = 0; check("an address with nothing there: refused, no crash", ReadInt(16, v), 0); check("the same when writing", WriteInt(16, 1), 0); }
    // the whole way, as in Victory Bogdy: the game's place comes from the host
    {
        static uint8_t* game = (uint8_t*)VirtualAlloc(nullptr, 0xB06D000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        static vise_host_api_v1 h{}; h.size = sizeof(h);
        h.log = [](void*, vise_log_level_t, vise_str_view_t) {};
        h.target_image = [](void*, vise_target_image_info_v1* o) -> vise_status_t {
            o->coff_timestamp = kGameStamp; o->base_address = (uint64_t)game; o->image_size = 0xB06D000;
            o->build = {"Xbox Series 1.0.2.1", 19}; return VISE_OK; };
        *(int*)(game + kVolumeOffset) = 7;
        g_host = &h; g_enabled = true; g_base = 0; g_disabled = false; g_iniCheckAt = ~0ull;
        OnTick(nullptr, 0);
        check("ViceHook: the mod reads the game's volume", g_volume.load(), 7);
        check("ViceHook: the mod stays on", g_disabled.load(), 0);
        check("ViceHook: it can write the volume", WriteInt(g_base + kVolumeOffset, 8) && *(int*)(game + kVolumeOffset) == 8, 1);
        g_host = nullptr; g_base = 0; g_iniCheckAt = 0;
    }
    check("image: larp name", IsGameImage(L"larp-image-b99f876b74d4a77f.dll"), 1);
    check("image: Clancy name", IsGameImage(L"clancy-image-b99f876b74d4a77f.dll"), 1);
    check("image: Clancy name, other case", IsGameImage(L"Clancy-Image-b99f876b74d4a77f.DLL"), 1);
    check("image: not the runner itself", IsGameImage(L"clancy.exe"), 0);
    check("image: not another dll", IsGameImage(L"vise_core.dll"), 0);

    // the DualSense, read without SDL3
    check("path: cable", ds::IsPadPath(L"\\\\?\\hid#vid_054c&pid_0ce6&mi_03#a&1&0&0000#{4d1e55b2}"), 1);
    check("path: Bluetooth", ds::IsPadPath(L"\\\\?\\HID#{00001124-0000-1000-8000-00805F9B34FB}_VID&0002054C_PID&0CE6#b&1&0&0000#{4d1e55b2}"), 1);
    check("path: DualSense Edge", ds::IsPadPath(L"\\\\?\\hid#vid_054c&pid_0df2&mi_03#a&1&0&0000#{4d1e55b2}"), 1);
    check("path: an Xbox pad", ds::IsPadPath(L"\\\\?\\hid#vid_045e&pid_0b12&ig_00#a&1&0&0000#{4d1e55b2}"), 0);
    check("path: another Sony device", ds::IsPadPath(L"\\\\?\\hid#vid_054c&pid_0e5e#a&1&0&0000#{4d1e55b2}"), 0);
    unsigned char r[78] = {};
    r[0] = 0x01; r[8] = 0x08;        check("cable: nothing held", ds::Buttons(r, 64), 0);
    r[8] = 0x06;                     check("cable: d-pad left", ds::Buttons(r, 64), 1 << 13);
    r[8] = 0x80 | 0x06;              check("cable: d-pad left + triangle (Y)", ds::Buttons(r, 64), (1 << 13) | (1 << 3));
    r[8] = 0x40 | 0x06;              check("cable: d-pad left + circle (B)", ds::Buttons(r, 64), (1 << 13) | (1 << 1));
    r[8] = 0x07;                     check("cable: d-pad up-left is both", ds::Buttons(r, 64), (1 << 13) | (1 << 11));
    r[8] = 0x08; r[9] = 0x01 | 0x02; check("cable: L1 + R1", ds::Buttons(r, 64), (1 << 9) | (1 << 10));
    memset(r, 0, sizeof(r)); r[0] = 0x31; r[9] = 0x80 | 0x06;
    check("Bluetooth: d-pad left + triangle", ds::Buttons(r, 78), (1 << 13) | (1 << 3));
    memset(r, 0, sizeof(r)); r[0] = 0x01; r[5] = 0x40 | 0x06;
    check("Bluetooth, short report: d-pad left + circle", ds::Buttons(r, 78), (1 << 13) | (1 << 1));
    r[0] = 0x05;                     check("other reports are ignored", ds::Buttons(r, 64), 0);

    // the left stick as volume up / down
    const int up = 1 << ds::kStickUp, down = 1 << ds::kStickDown, left = 1 << 13;
    memset(r, 0, sizeof(r)); r[0] = 0x01; r[1] = 0x80; r[2] = 0x80; r[8] = 0x06;
    check("cable: stick at rest", ds::Buttons(r, 64), left);
    r[2] = 0x00;                     check("cable: d-pad left + stick up", ds::Buttons(r, 64), left | up);
    r[2] = 0xFF;                     check("cable: d-pad left + stick down", ds::Buttons(r, 64), left | down);
    r[2] = 0x58;                     check("cable: stick a little up is nothing", ds::Buttons(r, 64), left);
    r[1] = 0x00; r[2] = 0x20;        check("cable: steering left, a bit up, is nothing", ds::Buttons(r, 64), left);
    memset(r, 0, sizeof(r)); r[0] = 0x31; r[2] = 0x80; r[3] = 0xFF; r[9] = 0x06;
    check("Bluetooth: d-pad left + stick down", ds::Buttons(r, 78), left | down);
    memset(r, 0, sizeof(r)); r[0] = 0x01; r[1] = 0x80; r[2] = 0x00; r[5] = 0x06;
    check("Bluetooth, short report: d-pad left + stick up", ds::Buttons(r, 78), left | up);
    WritePrivateProfileStringA("RadioVolume", "PadUp", "LStickUp", g_iniPath);
    WritePrivateProfileStringA("RadioVolume", "PadDown", "LStickDown", g_iniPath);
    LoadSettings(true);
    check("PadUp = LStickUp", g_padUp.code, ds::kStickUp);       checks("PadUp icon", g_padUp.icon, "btn_ls_up");
    check("PadDown = LStickDown", g_padDown.code, ds::kStickDown); checks("PadDown icon", g_padDown.icon, "btn_ls_down");
    DeleteFileA(g_iniPath);
    // the same through SDL3 (other launchers): axis 0 = x, 1 = y, down is +
    static int16_t ax[2];
    g_pad = &ax; pAxis = [](void*, int a) -> int16_t { return ax[a]; };
    pButton = [](void*, int) { return false; };
    ax[1] = -32768;                  check("SDL3: stick up", PadDown(ds::kStickUp), 1); check("SDL3: up is not down", PadDown(ds::kStickDown), 0);
    ax[1] = 32767;                   check("SDL3: stick down", PadDown(ds::kStickDown), 1);
    ax[0] = 32767; ax[1] = 20000;    check("SDL3: steering right is nothing", PadDown(ds::kStickDown), 0);
    g_pad = nullptr; pAxis = nullptr; pButton = nullptr;

    ds::Pad none; none.Poll(false, 1);
    check("wheel closed: the pad is not even opened", none.IsOpen(), 0);
    check("no pad, no button", none.Down(13), 0);
    printf("%s\n", fails ? "SOME FAILED" : "ALL PASSED"); return fails;
}
