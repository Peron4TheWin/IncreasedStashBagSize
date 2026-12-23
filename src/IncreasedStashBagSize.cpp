// Increased Stash Bag Size - standalone ViceHook plugin for GTA VI 1.0.2.1.
// Keeps stash bags accepting loot by treating their contents as zero-volume
// during the game's capacity calculation. Always on, no menu, no config.
// Uses ViceHook hookInstall on the loot tag-lookup handler directly (no shared
// dispatch/code-cave patches, so it coexists with VIUltimate and other mods).

#include <windows.h>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdarg>

#include "main.h"

static constexpr uint32_t kGameBuild = 1794606036u;
// Handler of the bulk item-tag lookup (hash 0x3B4847F6025E2FB2).
static constexpr uintptr_t kTagLookupHandler = 0x03E8CA20;

static HMODULE g_self = nullptr;
static int g_hookId = -1;
static bool g_installed = false;
static char g_mods[MAX_PATH] = {};

typedef void (__fastcall *TagLookupFn)(void* ctx);
static TagLookupFn g_origTagLookup = nullptr;

static void modsDir() {
    char* p = nullptr; size_t len = 0;
    _dupenv_s(&p, &len, "LOCALAPPDATA");
    if (p) { snprintf(g_mods, sizeof(g_mods), "%s\\VODKA\\mods", p); free(p); }
    else strcpy(g_mods, ".");
}
static void logf(const char* fmt, ...) {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s\\IncreasedStashBagSize.log", g_mods);
    FILE* f = fopen(path, "a");
    if (!f) return;
    SYSTEMTIME st; GetLocalTime(&st);
    fprintf(f, "[%02d:%02d:%02d.%03d] ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    va_list ap; va_start(ap, fmt); vfprintf(f, fmt, ap); va_end(ap);
    fputc('\n', f); fclose(f);
}

static void __fastcall tagLookupDetour(void* ctx) {
    uint64_t* args = nullptr;
    int32_t* outIndex = nullptr;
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

    if (g_origTagLookup) g_origTagLookup(ctx);
    else return;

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
    void* base = getGameBase();
    uint32_t ver = getGameVersion();
    if (!base || ver != kGameBuild) {
        logf("waiting: base=%p version=%u expected=%u", base, ver, kGameBuild);
        return false;
    }
    void* target = reinterpret_cast<uint8_t*>(base) + kTagLookupHandler;
    static const uint8_t expected[6] = {0x56, 0x57, 0x48, 0x83, 0xEC, 0x38}; // push rsi; push rdi; sub rsp,38h
    if (memcmp(target, expected, 6) != 0) {
        const uint8_t* b = reinterpret_cast<const uint8_t*>(target);
        logf("tag handler bytes mismatch: %02X %02X %02X %02X %02X %02X (game %u)", b[0], b[1], b[2], b[3], b[4], b[5], ver);
        return false;
    }
    g_hookId = hookInstall(g_self, target, reinterpret_cast<void*>(&tagLookupDetour),
                           reinterpret_cast<void**>(&g_origTagLookup), expected, 6);
    if (g_hookId < 0 || !g_origTagLookup) {
        logf("hookInstall failed id=%d orig=%p (game %u)", g_hookId, reinterpret_cast<void*>(g_origTagLookup), ver);
        return false;
    }
    g_installed = true;
    logf("installed: game %u base %p handler %p hookId=%d orig=%p", ver, base, target, g_hookId, reinterpret_cast<void*>(g_origTagLookup));
    return true;
}

static void restoreHook() {
    if (!g_installed) return;
    hookRemove(g_hookId);
    g_origTagLookup = nullptr;
    g_hookId = -1;
    g_installed = false;
    logf("removed hook");
}

static void mainLoop() {
    modsDir();
    while (!g_installed) {
        if (!installHook()) WAIT(250);
    }
    for (;;) WAIT(1000);
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        g_self = module;
        scriptRegister(module, mainLoop);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(module);
        restoreHook();
    }
    return TRUE;
}
