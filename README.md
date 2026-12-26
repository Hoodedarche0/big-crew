<img src="assets/logo.png" width="128" alt="Big Crew logo: five construction workers in hard hats, side by side">

# Big Crew

Play [Dirt Town](https://store.steampowered.com/app/5275590/Dirt_Town/) co-op with up to **8 players** instead of 4.

> **Early test build.** Confirmed in a real session with **5 players**, all with the mod installed. The fifth player could also leave and rejoin. 6 to 8 players have not been tried yet.

| | |
| --- | --- |
| Game build | `8bc760ee0dcf` (public, December 20 2026, Steam 27535554) |
| Windows | 10 or 11, 64-bit |
| Needs | [Backhoe](https://github.com/Hoodedarche0/Backhoe), a free mod loader |
| Who installs it | **Everyone in the session**, host and guests |

## Install

1. Install [Backhoe](https://github.com/Hoodedarche0/Backhoe/releases/latest).
2. Download [`big-crew.zip`](https://github.com/Hoodedarche0/big-crew/releases/latest) and unzip it into the game's `mods` folder. You should end up with `mods\big-crew\big-crew.dll`.
3. Start the game and open `mods\mod-loader.log`. It should say `big-crew 0.1.2: active`. The Mods tab in Backhoe shows it too.
4. Host as usual. Friends join through Steam's normal **Join Game**.

Back up your saves before the first session with more than 4 players.

**Change the limit:** edit `max_players` (4 to 8) in `mods\big-crew\config.ini`, then restart. Only the host's setting matters.
**Remove it:** delete the `mods\big-crew` folder.

## Good to know

- **8 is the ceiling.** The game builds 8 player bodies and keeps per-player data in groups of 8. Going higher means rebuilding those parts.
- **Guests need it too.** The game refuses any player number above 4 on the guest's side as well.
- **Pay is shared further.** The crew bonus stops at 2x for 4 players. With 8, the same 2x is split 8 ways.
- **The host needs more upload.** Terrain changes go to every guest.
- **Game updates turn it off.** The mod only runs on the build above. On any other, the game plays normally with 4 players until the mod is updated.
- **The game menu may still say 4.** The mod changes the limit, not every piece of text.

## Help test it

These still need a real session: players 6 to 8 joining, a long session with 5 or more, and saving with a full crew then loading with fewer people. When you report a problem, include `mod-loader.log`, how many people were in, and who was hosting.

## How it works

Two checks stop a fifth player, one on the host and one on the guest. The mod raises both in memory and changes no files. Details are in [docs/HOW_IT_WORKS.md](docs/HOW_IT_WORKS.md).

## Build

```
winget install LLVM.LLVM
python build.py
```

The result is `dist\big-crew.zip`. To check it against your own copy of the game on Linux or WSL, run `tests/run.sh /path/to/dirttown.exe`. The `sdk` folder is a copy of the one in Backhoe.

## Licence

[MIT](LICENSE). Unofficial, and not connected to Skyturns. No game files or code from other mods are included, and none should be committed here.
