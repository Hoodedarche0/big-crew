// Runs the built big-crew.dll against a real dirttown.exe, on 64-bit Linux.
//
// The game is mapped as data and never started. The mod's own ModLoaderInit patches the copy
// in memory, then the game's join checks are executed for every player number.
// Usage: test_against_game <dirttown.exe> <big-crew.dll>
#include "pe_map.h"

static Image game; static PatchLedger ledger; static int limit = 8; static std::string log_text;
static bool W(void*, uint8_t* at, const uint8_t* b, uint32_t n) { memcpy(at, b, n); return true; }
static MS void Log(const char*, const char* t) { log_text = t; printf("  mod says: %s\n", t); }
static MS int Patch(const char*, const ModLoaderPatch* p, uint32_t n) {
    uint32_t at; const PatchResult r = ApplyPatches(&ledger, game.base, game.code_begin, game.code_end, p, n, W, 0, &at);
    if (r) printf("  patch result %d at %x\n", r, at);
    return r == PATCH_OK;
}
static MS int Config(const char*, const char*, int, int lo, int hi) { return limit < lo ? lo : limit > hi ? hi : limit; }

// The join checks in each version of the game: where each starts, and where it accepts and refuses.
struct Build { const char* id; uint32_t host[3], guest[3], message, trim; };
static const Build kBuilds[] = {
    { "8bc760ee0dcf", { 0xc1e23e, 0xc1e24d, 0xc22b72 }, { 0xbff9da, 0xbff9e7, 0xbffd23 }, 0xbffd23, 0xbe3f30 },
    { "d92831bb5c11", { 0xb68a7e, 0xb68a8d, 0xb6d0ad }, { 0xb63091, 0xb6309d, 0xb63754 }, 0xb6375d, 0xb34da0 },
};
static const Build* B;

// Runs game code from `at`; `yes` and `no` are where it goes when it accepts or refuses.
static bool Run(uint32_t at, uint32_t yes, uint32_t no, uint32_t slot) {
    uint8_t keep_yes[8], keep_no[8];
    static const uint8_t ret1[] = { 0xb8,1,0,0,0,0xc3 }, ret0[] = { 0x31,0xc0,0xc3 };
    memcpy(keep_yes, game.base + yes, 8); memcpy(keep_no, game.base + no, 8);
    memcpy(game.base + yes, ret1, 6); memcpy(game.base + no, ret0, 3);
    uint32_t out; void* go = game.base + at;
    // host check: r13d = the free number found, sil = this is a new player. guest check: r9d = the number given.
    // Newer version: r8d and dil for the host, ebp for the guest. All are set, so one call does for both.
    asm volatile("push %%rbp\n mov %1, %%r13d\n mov %1, %%r9d\n mov %1, %%r8d\n mov $1, %%esi\n mov $1, %%edi\n mov %1, %%ebp\n call *%2\n pop %%rbp"
                 : "=a"(out) : "b"(slot), "c"(go) : "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11", "r13", "cc", "memory");
    memcpy(game.base + yes, keep_yes, 8); memcpy(game.base + no, keep_no, 8);
    return out == 1;
}
static bool Host(uint32_t s) { return Run(B->host[0], B->host[1], B->host[2], s); }
static bool Guest(uint32_t s) { return Run(B->guest[0], B->guest[1], B->guest[2], s); }

int main(int c, char** v) {
    CHECK(c == 3);
    game = Map(v[1], true);
    printf("game build %s\n", game.build);
    for (auto& k : kBuilds) if (!strcmp(k.id, game.build)) B = &k;
    CHECK(B);
    Image mod = Map(v[2], false);
    auto init = (MS int (*)(const ModLoaderApi*))Export(mod, "ModLoaderInit");
    CHECK(init);
    ModLoaderApi api = { MOD_LOADER_ABI, game.build, game.base, (decltype(ModLoaderApi::Log))Log, (decltype(ModLoaderApi::Patch))Patch, (decltype(ModLoaderApi::ConfigInt))Config };

    puts("unmodified game:");
    for (uint32_t s = 1; s < 20; ++s) { CHECK(Host(s) == (s <= 3)); CHECK(Guest(s) == (s <= 3)); }
    CHECK(!Guest(0));
    puts("  host and guest accept players 1-3 and refuse 4 and up (0 is the host)");

    std::vector<uint8_t> stock(game.base + game.code_begin, game.base + game.code_end);
    api.build_id = "000000000000"; CHECK(!init(&api)); CHECK(!memcmp(stock.data(), game.base + game.code_begin, stock.size()));
    puts("  unknown build: nothing changed");
    api.build_id = game.build;
    game.base[B->message] ^= 1; CHECK(!init(&api)); game.base[B->message] ^= 1;
    CHECK(!memcmp(stock.data(), game.base + game.code_begin, stock.size()));
    puts("  one unexpected byte: nothing changed");

    for (limit = 4; limit <= 8; ++limit) {
        ledger.count = 0; memcpy(game.base + game.code_begin, stock.data(), stock.size());
        CHECK(init(&api));
        for (uint32_t s = 1; s < 20; ++s) { CHECK(Host(s) == ((int)s < limit)); CHECK(Guest(s) == (s <= 7)); }
        CHECK(!Guest(0));
        CHECK(log_text.find(": " + std::to_string(limit) + ",") != std::string::npos);
    }
    size_t changed = 0;
    for (size_t i = 0; i < stock.size(); ++i) changed += stock[i] != game.base[game.code_begin + i];
    printf("with the mod at 8: host and guest accept players 1-7 and refuse 8 and up; %zu bytes differ\n", changed);

    // The game's own roster clean-up keeps numbers 0-7.
    alignas(16) static uint8_t roster[8 * 0x78]; for (uint32_t i = 0; i < 8; ++i) *(uint32_t*)(roster + i * 0x78) = i;
    struct { void* p; uint64_t n, cap; } list = { roster, 8, 8 };
    auto trim = (MS uint64_t (*)(void*))(game.base + B->trim);
    CHECK(trim(&list) == 0 && list.n == 8);
    puts("the game's roster clean-up keeps all 8 players");
    puts("all passed");
}
