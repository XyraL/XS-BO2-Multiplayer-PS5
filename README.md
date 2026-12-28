<h1 align="center">Black Ops II Multiplayer Mod Menu for PS5 (BO2)</h1>

<p align="center">A <strong>Black Ops II Multiplayer</strong> mod menu for jailbroken <strong>PS5</strong> consoles. Send one file from your PC with NetCat GUI, start Multiplayer, open the menu.</p>

<p align="center">
  <a href="https://github.com/XyraL/XS-BO2-Multiplayer-PS5/releases"><img src="https://img.shields.io/github/v/release/XyraL/XS-BO2-Multiplayer-PS5?include_prereleases&style=flat-square&color=00d6ff&label=release" alt="Latest release"></a>
  <img src="https://img.shields.io/badge/PS5%20firmware-14.40-55dcff?style=flat-square" alt="PS5 firmware 14.40">
  <img src="https://img.shields.io/badge/BO2-PPSA34502%20%7C%2001.010.000-a889ff?style=flat-square" alt="Black Ops II PPSA34502 version 01.010.000">
  <img src="https://img.shields.io/badge/mode-offline%20%26%20private-30d158?style=flat-square" alt="Offline and private matches">
  <a href="https://discord.gg/XRURAw4TM2"><img src="https://img.shields.io/badge/support-discord-5865F2?style=flat-square" alt="Support on Discord"></a>
</p>

<p align="center">
  <a href="https://github.com/XyraL/XS-BO2-Multiplayer-PS5/releases">Download</a> &nbsp;·&nbsp;
  <a href="https://xyralscripts.dev/xs-bo2-multiplayer-ps5">Website</a> &nbsp;·&nbsp;
  <a href="#how-to-inject-it">How to inject it</a> &nbsp;·&nbsp;
  <a href="#controls">Controls</a> &nbsp;·&nbsp;
  <a href="#problems">Problems</a> &nbsp;·&nbsp;
  <a href="https://discord.gg/XRURAw4TM2">Discord</a>
</p>

---

This is an older Multiplayer menu, Jiggy Menu v4.5 by JiggyMods, updated to run on the native PS5 version of Black Ops II. XyraLScripts takes older jailbreak mods and gets them working on current PS5 firmware and game versions.

Playing Zombies instead? Use [XS-BO2-Zombies-PS5](https://github.com/XyraL/XS-BO2-Zombies-PS5).

> [!WARNING]
> **Offline, bot and private matches only.** Stay signed out of PSN and don't take this into public matches. Modding online can get your account or console banned. The menu is set not to start in public matches, but that hasn't been tested, so don't rely on it.

> [!NOTE]
> **v0.1 is the first release.** The menu loads and works in a match on firmware 14.40. There are hundreds of options and most haven't been tested on PS5 yet, so please [report](https://github.com/XyraL/XS-BO2-Multiplayer-PS5/issues) anything that doesn't work.

## What it supports

| | Supported | Notes |
|---|---|---|
| **PS5 firmware** | 14.40 | The only firmware it has been tested on. Others are untested. |
| **Game** | Call of Duty: Black Ops II (PS5) | The native PS5 version, not the PS4 or PS3 one |
| **Title ID** | `PPSA34502` | |
| **Game version** | `01.010.000` only | The loader checks the game first and leaves other versions alone |
| **Mode** | Multiplayer | Not Zombies or Campaign |
| **Play** | Offline, bot and private matches | Not public matches |

To check your game version, highlight Black Ops II on the PS5 home screen, press **Options** and choose **Information**.

## What you need

- A jailbroken PS5 with **kstuff** running
- An **ELF loader listening on port 9021**. Tested with nexHEN.
- Black Ops II `PPSA34502` on version `01.010.000`
- A Windows PC on the same network as the PS5
- **NetCat GUI** on the PC

NetCat GUI isn't included here because it's someone else's program. Any tool that sends a file to an IP address and port will work too. Be careful where you download it, since there are fake copies around.

## How to inject it

1. Download `xyral-bo2-mp-v0.1.elf` from [Releases](https://github.com/XyraL/XS-BO2-Multiplayer-PS5/releases).
2. Jailbreak your PS5 and make sure your ELF loader is running.
3. **Close Black Ops II** if it's open.
4. Open NetCat GUI on your PC and fill it in:

   ![NetCat GUI with the PS5 IP address, port 9021 and the .elf file filled in](docs/netcat-gui.png)

   - **IP address:** your PS5's IP. Find it on the PS5 under **Settings > Network > Connection Status > View Connection Status**.
   - **Port:** `9021`
   - **File:** drag `xyral-bo2-mp-v0.1.elf` into the window, or press `...` and pick it.
5. Click **Inject Payload**. NetCat GUI says **Done** once the file is sent.
6. Wait for this message on the PS5: **"BO2 MP offline menu ready. Start Multiplayer now."**
7. Open Black Ops II and go into **Multiplayer within 5 minutes**.
8. Wait for **"Menu loaded"**, then start an offline or private match with bots.
9. Hold **L2** and press **R3** to open the menu.

Nothing is installed and your game files aren't changed. Inject it again each time you want to play with the menu.

## Controls

| Button | Action |
|---|---|
| **L2 + R3** | Open the menu |
| **D-pad up / down** | Move |
| **X** | Select |
| **Square** | Back, or close the menu |

These are for the default button layout.

## What's in the menu

- **Main Mods:** godmode, infinite ammo, speed, invisibility, noclip and more
- **Weapons:** weapons, camos, bullets
- **Killstreaks, Spawnables and Models**
- **Aimbots and Bullets**
- **Maps, Visions, Player Effects and Sounds**
- **Game Settings and Host Only:** match settings and bots
- **Messages:** text for everyone in the match, plus menu credits
- **Team Mods, Clients Menu and All Clients:** options for the players in your match
- **Menu Settings:** colours and position

Some of the text in the menu has strong language.

> [!CAUTION]
> **Account Stats** and **Unlock Achievements** are meant to change **your own** profile, and that may be permanent. The menu asks you to pick them twice. Leave them alone if you care about your stats or trophies. They haven't been tested on PS5.

Options that changed other players' stats, banned them or froze their console were removed, and so was Force Host. The full list is in the [changelog](CHANGELOG.md).

## Problems

| What you see | What to do |
|---|---|
| NetCat GUI can't connect | Check the IP and that the PC and PS5 are on the same network. Make sure the ELF loader is running and the port is 9021. |
| **Done** in NetCat GUI but no message on the PS5 | Restart the ELF loader and send the file again |
| "Already running" | It's already loaded. Just open Multiplayer. |
| "Timed out waiting for BO2 Multiplayer" | Multiplayer wasn't opened within 5 minutes. Inject it again. |
| "Already hooked" | Close Black Ops II, then inject again |
| "Game code can't be changed" or "not patching" | Your game version or firmware probably isn't supported. Check the table above. |
| The menu doesn't open in a match | It won't start in public matches. Use an offline or private match. |
| The match ends with a script error | [Open an issue](https://github.com/XyraL/XS-BO2-Multiplayer-PS5/issues) with the map, the option you used and the error text |

PS5 messages from this loader start with `[XyraLScripts]`. It writes a log to `/data/DeadOps/log-mp.txt`. Please attach it when you report a problem.

## Building it yourself

The full source is here: the loader in `src/` and the menu scripts in `menu/`. See [docs/BUILDING.md](docs/BUILDING.md).

## Credits

- **JiggyMods** — Jiggy Menu, the original menu
- **[ItsJokerZz](https://github.com/ItsJokerZz/DeadOps)** — DeadOps
- **[TheRealRetro](https://github.com/TheRealRetro/BO2-PS5-Mod-Menu)** — the PS5 loader this one is based on
- **[xensik](https://github.com/xensik/gsc-tool)** — gsc-tool, the script compiler
- **[ps5-payload-dev](https://github.com/ps5-payload-dev/sdk)** — PS5 payload SDK
- **XyraLScripts** — PS5 14.40 support and this version of the menu

## License

The loader is [GPL-3.0-or-later](LICENSE). The menu scripts belong to their original authors. See [NOTICE.md](NOTICE.md).

Not affiliated with Activision, Treyarch or Sony. Use it at your own risk.
