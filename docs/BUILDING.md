# Building

You need Linux or WSL (Ubuntu 24.04 was used) with `clang-18` and `lld-18`.

1. **PS5 payload SDK.** Install [ps5-payload-sdk](https://github.com/ps5-payload-dev/sdk) to `/opt/ps5-payload-sdk`, or set `PS5_PAYLOAD_SDK` to where it is.
2. **Script compiler.** `gscc` turns the menu scripts into the format the game loads. Build it from TheRealRetro's repository:

   ```bash
   git clone https://github.com/TheRealRetro/BO2-PS5-Mod-Menu
   cd BO2-PS5-Mod-Menu
   git checkout d41c0912cfac8244129766598913510c00df3657
   bash deadops-ps5/host/build.sh
   ```

3. **Build the loader:**

   ```bash
   GSCC=/path/to/BO2-PS5-Mod-Menu/deadops-ps5/host/gscc bash build.sh
   ```

This writes `xyral-bo2-mp-v0.2.elf`.

## Testing

`bash test/run.sh` runs the loader against a pretend game on your PC. Build the menu first.

## Changing the menu

The menu is four scripts in `menu/`. Each one replaces the game script of the same name while the game is running:

| File | What's in it |
|---|---|
| `_development_dvars.gsc` | The menu itself: pages, options, colours, controls |
| `_ambientpackage.gsc`, `_sticky_grenade.gsc` | Most of the mods |
| `_rank.gsc` | The game's rank script with the menu's settings and startup added |

Edit them and build again. A function name the game doesn't have ends the match with a script error, so test on your own console before sharing a build.
