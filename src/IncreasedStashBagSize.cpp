// Increased Stash Bag Size - standalone ViceHook plugin for GTA VI 1.0.2.1.
// Keeps stash bags accepting loot by treating their contents as zero-volume
// during the game's capacity calculation. Always on, no menu, no config, no files.
// Built for game_scarlett_master.exe PE timestamp 1794606036 (Xbox 1.0.2.1).

#include <windows.h>
#include <cstdint>
#include <cstring>

#include "vicehook/main.h"

static constexpr uint32_t kGameBuild = 1794606036u;

// Native dispatch: the VM executes "vzeroupper; call r15" at 0x03DE750B.
static constexpr uintptr_t kDispatchSite = 0x03DE750B;
static constexpr uintptr_t kDispatchRet = 0x03DE7511;
static constexpr uintptr_t kCodeCave = 0x055E824C;
// Handler of the bulk item-tag lookup (hash 0x3B4847F6025E2FB2).
static constexpr uintptr_t kTagLookupHandler = 0x03E8CA20;

static uintptr_t g_base = 0;
static uint8_t g_siteOrig[6] = {};
static uint8_t g_caveOrig[32] = {};
static bool g_installed = false;

static void __fastcall nativeHook(void* ctx, uintptr_t handler) {
    uint64_t* args = nullptr;
    int32_t* outIndex = nullptr;
    if (handler == g_base + kTagLookupHandler) {
        __try {
            uint64_t* ap = *reinterpret_cast<uint64_t* const*>(ctx);
            // Only the 19-entry loot category query used for stash bags.
            if (ap && int32_t(uint32_t(ap[2])) == 0x13 && ap[3] >= 0x10000) {
                args = ap;
                outIndex = reinterpret_cast<int32_t*>(ap[3]);
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            args = nullptr;
            outIndex = nullptr;
        }
    }

    reinterpret_cast<void (__fastcall*)(void*)>(handler)(ctx);

    if (args) {
        __try {
            uint64_t* results = *reinterpret_cast<uint64_t* const*>(reinterpret_cast<const uint8_t*>(ctx) + 8);
            // Leave non-loot items untouched. Loot items get category 0, whose
            // volume is the smallest bucket the capacity bar uses.
            if (results && results[0] != 0 && outIndex) *outIndex = 0;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    }
}

static bool installHook() {
    if (g_installed) return true;
    g_base = reinterpret_cast<uintptr_t>(getGameBase());
    if (!g_base || getGameVersion() != kGameBuild) return false;

    uint8_t* site = reinterpret_cast<uint8_t*>(g_base + kDispatchSite);
    uint8_t* cave = reinterpret_cast<uint8_t*>(g_base + kCodeCave);
    static const uint8_t sitePat[6] = {0xC5, 0xF8, 0x77, 0x41, 0xFF, 0xD7};
    if (memcmp(site, sitePat, sizeof sitePat) != 0) return false;
    for (int i = 0; i < 32; ++i)
        if (cave[i] != 0xCC) return false;

    uint8_t stub[32] = {};
    size_t n = 0;
    stub[n++] = 0xC5; stub[n++] = 0xF8; stub[n++] = 0x77;  // vzeroupper
    const uint64_t retAddr = uint64_t(g_base + kDispatchRet);
    stub[n++] = 0x48; stub[n++] = 0xB8; memcpy(stub + n, &retAddr, 8); n += 8;  // mov rax, ret
    stub[n++] = 0x50;                                                           // push rax
    stub[n++] = 0x4C; stub[n++] = 0x89; stub[n++] = 0xFA;                       // mov rdx, r15
    const uint64_t hookAddr = uint64_t(reinterpret_cast<uintptr_t>(&nativeHook));
    stub[n++] = 0x48; stub[n++] = 0xB8; memcpy(stub + n, &hookAddr, 8); n += 8;  // mov rax, hook
    stub[n++] = 0xFF; stub[n++] = 0xE0;                                          // jmp rax

    DWORD oldProt = 0;
    if (!VirtualProtect(site, 6, PAGE_EXECUTE_READWRITE, &oldProt)) return false;
    memcpy(g_siteOrig, site, 6);
    uint8_t jmp[6];
    jmp[0] = 0xE9;
    const int32_t rel = int32_t((g_base + kCodeCave) - (g_base + kDispatchSite + 5));
    memcpy(jmp + 1, &rel, 4);
    jmp[5] = 0x90;
    memcpy(site, jmp, 6);
    FlushInstructionCache(GetCurrentProcess(), site, 6);
    VirtualProtect(site, 6, oldProt, &oldProt);

    if (!VirtualProtect(cave, 32, PAGE_EXECUTE_READWRITE, &oldProt)) {
        VirtualProtect(site, 6, PAGE_EXECUTE_READWRITE, &oldProt);
        memcpy(site, g_siteOrig, 6);
        FlushInstructionCache(GetCurrentProcess(), site, 6);
        VirtualProtect(site, 6, oldProt, &oldProt);
        return false;
    }
    memcpy(g_caveOrig, cave, 32);
    memcpy(cave, stub, n);
    FlushInstructionCache(GetCurrentProcess(), cave, n);
    VirtualProtect(cave, 32, oldProt, &oldProt);
    g_installed = true;
    return true;
}

static void restoreHook() {
    if (!g_installed) return;
    uint8_t* site = reinterpret_cast<uint8_t*>(g_base + kDispatchSite);
    uint8_t* cave = reinterpret_cast<uint8_t*>(g_base + kCodeCave);
    DWORD oldProt = 0;
    if (VirtualProtect(site, 6, PAGE_EXECUTE_READWRITE, &oldProt)) {
        memcpy(site, g_siteOrig, 6);
        FlushInstructionCache(GetCurrentProcess(), site, 6);
        VirtualProtect(site, 6, oldProt, &oldProt);
    }
    if (VirtualProtect(cave, 32, PAGE_EXECUTE_READWRITE, &oldProt)) {
        memcpy(cave, g_caveOrig, 32);
        FlushInstructionCache(GetCurrentProcess(), cave, 32);
        VirtualProtect(cave, 32, oldProt, &oldProt);
    }
    g_installed = false;
}

static void mainLoop() {
    while (!g_installed) {
        if (!installHook()) WAIT(250);
    }
    for (;;) WAIT(1000);
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        scriptRegister(module, mainLoop);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(module);
        restoreHook();
    }
    return TRUE;
}
