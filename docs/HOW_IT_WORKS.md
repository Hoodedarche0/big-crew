# How Big Crew works

Addresses are offsets from the start of `dirttown.exe`, build `8bc760ee0dcf`.

## What stops a fifth player

| Where | Address | The game's check | Big Crew |
| --- | --- | --- | --- |
| Host, when someone asks to join | `0xc1e23e` | lowest free number must be 3 or less | `max_players - 1` or less |
| Guest, when it gets its number | `0xbff9da` | number must be 1 to 3, or "its game is modified" | 1 to 7 |
| Anyone, when the player list arrives | `0xc1d230` | writes a warning if a number is over 3 | over 7 |

The guest check is why everyone needs the mod. A guest without it can still take one of the first 4 places, but will be refused any later one.

The other four changes only correct the "4" in the matching messages.

## What already handles 8

- The site always spawns 8 player bodies (`0xfcc660`).
- The player list clean-up only removes numbers over 7 (`0xbe3f63`).
- Player links (`0xc1db2d`), map marks and machine requests accept 0 to 7.
- The welcome sends two groups of 8 per-player records.
- The Steam lobby is created for 250 people.
- The crew bonus uses its last entry for bigger crews (`0x72cb10`).

## Still to confirm in a live session

- A fifth, sixth, seventh and eighth player joining, moving, driving and digging
- A player leaving and someone else taking the place
- Names, colours and the player list on screen for players 5 to 8
- Saving with 8 players, then loading with fewer
- Host upload and frame rate with everyone digging

## After a game update

1. Run `python tools/find_checks.py path/to/dirttown.exe`.
2. If all seven are found, put the new addresses and build id in `src/big-crew.cpp`, and the test addresses in `tests/test_against_game.cpp`.
3. Compare the code around each one. Jump distances usually change.
4. Run the tests before releasing.
