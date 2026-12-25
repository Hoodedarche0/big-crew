// Big Crew: up to 8 players in a Dirt Town session instead of 4.
//
// The game already builds 8 player bodies for every site, and most of its network code
// accepts player numbers 0 to 7. Two checks stop a fifth player: the host's when someone
// asks to join, and the guest's when it is told its number. This mod raises both.
// Everyone in the session needs it. See docs/HOW_IT_WORKS.md.
#include "../sdk/mod_loader.h"

static const char kMod[] = "big-crew";
static const char kBuild[] = "8bc760ee0dcf";   // public, December 20 2026 (Steam 27535554)

MOD_LOADER_EXPORT int ModLoaderInit(const ModLoaderApi* api) {
    if (api->abi < 1) return 0;
    if (!ModLoaderSame(api->build_id, kBuild)) {
        api->Log(kMod, "This game build is not supported yet, so the limit stays at 4. Look for a mod update.");
        return 0;
    }
    // Host's limit, counting the host. 8 is the most the game has room for.
    const int players = api->ConfigInt(kMod, "max_players", 8, 4, 8);
    const uint8_t n = (uint8_t)players;

    const ModLoaderPatch patches[] = {
        // Host, on a join: cmp r13d, 3 ; jle accept ; test sil, sil ; jne "the game is full"
        { 0xc1e23e, 15, { 0x41,0x83,0xfd,0x03, 0x7e,0x09, 0x40,0x84,0xf6, 0x0f,0x85,0x25,0x49,0x00,0x00 },
                        { 0x41,0x83,0xfd,(uint8_t)(n - 1), 0x7e,0x09, 0x40,0x84,0xf6, 0x0f,0x85,0x25,0x49,0x00,0x00 } },
        // The number in the host's "the game is full" log line and message
        { 0xc22b7a, 5, { 0xba,0x04,0,0,0 }, { 0xba,n,0,0,0 } },
        { 0xc22ba8, 5, { 0xba,0x04,0,0,0 }, { 0xba,n,0,0,0 } },
        // Guest, on the welcome: lea eax, [r9-1] ; cmp eax, 2 ; ja "its game is modified"
        // Always 8, so a guest can join any host whatever its own setting is.
        { 0xbff9da, 13, { 0x41,0x8d,0x41,0xff, 0x83,0xf8,0x02, 0x0f,0x87,0x3c,0x03,0x00,0x00 },
                        { 0x41,0x8d,0x41,0xff, 0x83,0xf8,0x06, 0x0f,0x87,0x3c,0x03,0x00,0x00 } },
        { 0xbffd23, 6, { 0x41,0xb8,0x04,0,0,0 }, { 0x41,0xb8,0x08,0,0,0 } },
        // Roster warning: only a log line, but it would be written for players 5 to 8
        { 0xc1d230, 9, { 0x83,0xfe,0x03, 0x0f,0x87,0x57,0x20,0x00,0x00 },
                       { 0x83,0xfe,0x07, 0x0f,0x87,0x57,0x20,0x00,0x00 } },
        { 0xc1f293, 6, { 0x41,0xb8,0x04,0,0,0 }, { 0x41,0xb8,0x08,0,0,0 } },
    };
    if (!api->Patch(kMod, patches, sizeof(patches) / sizeof(patches[0]))) return 0;

    char text[] = "Player limit when you host: 8, counting you.";
    text[28] = (char)('0' + players);
    api->Log(kMod, text);
    return 1;
}
