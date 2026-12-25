# Instructions for AI agents

Read this if you are an AI agent installing, checking or changing this mod for a user. People should read [README.md](README.md) instead.

## Facts

| Item | Value |
|---|---|
| Name | The JDubs Mod. Up to version 1.2.0 it was called "Modern Controls"; the repository and file names still say so. |
| What it is | Two Action Replay codes for a DS emulator. No ROM patch, nothing is written to the save. |
| Game | Metroid Prime Hunters, USA, Rev 0 |
| Game ID in cheat files | `AMHE E18D1857` (game code + inverted header CRC). Reject any other value. |
| Mac | Official melonDS 1.1 plus `mac/hunters-stick.m`; steps in [docs/MAC.md](docs/MAC.md) |
| Emulator tested | PitahayaDS 1.2, Android package `io.github.zachytemp.pitahayads`, on an AYN Thor (Android 13) |
| Files to use | `release/metroid-prime-hunters-modern-controls.xml` (melonDS / R4 cheat XML), the same codes as plain text in the `.txt`, and as a melonDS desktop cheat file in the `.mch` |
| Source | `src/hook.c`, built by `tools/build.py` |

## Rules

1. **Never add, download or link a ROM, save, BIOS or firmware.** The user supplies the game.
2. **Keep lock-on off against real people.** That is `solo()` in `src/hook.c`: story mode, or bots + 1 = players. Do not remove it, bypass it, or add a setting that does.
3. **Ask the user before importing cheats.** PitahayaDS warns that an import deletes every cheat imported before. In our tests some stayed, with their ticks. Record the user's cheats and ticks first, compare afterwards, and never leave two copies of this mod ticked.
4. Ask before you press anything that signs in to an online service or searches for opponents.
5. Copy the values below exactly. The code compares touch points with a tolerance of only a few pixels.

## Install

1. Verify the game: header offset `0x0C` holds `AMHE`, offset `0x1E` (version) is `0`.
   ```bash
   python3 -c "import sys;d=open(sys.argv[1],'rb').read(0x200);print(d[12:16].decode(),'rev',d[0x1e])" game.nds
   ```
   Expect `AMHE rev 0`. If it prints `rev 1`, stop: the addresses are different.
2. Verify the download against `SHA256SUMS.txt` from the same release.
3. Copy the XML to the device, for example `adb push metroid-prime-hunters-modern-controls.xml /sdcard/Download/`.
4. In PitahayaDS: Settings > Cheats > Import cheats > the file.
5. Start the game, then Back > Cheats > **JDubs Mod** folder (called "Modern Controls" up to 1.2.0). Tick `JDubs Mod (aim, buttons, lock-on, calm camera)`, and `Widescreen (16:9)` if the user wants it. Read the ticks back from a screenshot; a tap right after the page opens can be lost. Restart the game afterwards.
6. Back > Controller touch mapping:

   ```yaml
   right_stick_aim: {center: [128, 96], horizontal_range: 200, vertical_range: 90, sensitivity_percent: 150, short_swipes_from_center: false}
   actions:            # name: [Android button, x, y] in DS touch pixels
     Morph ball:   [BUTTON_X, 230, 172]
     Missiles:     [BUTTON_Y, 118, 28]
     Power beam:   [BUTTON_A, 85, 28]       # beam, then each special weapon
     Third weapon: [BUTTON_R1, 232, 32]     # next weapon
     Weapon menu:  [BUTTON_THUMBR, 231, 30] # next weapon
     Scan visor:   [BUTTON_L1, 128, 170]
     Scan OK:      [BUTTON_THUMBL, 128, 138]
   ds_buttons:         # normal key mapping
     dpad: left stick and D-pad
     L: BUTTON_R2
     R: BUTTON_L2
     A: BUTTON_B
     START: BUTTON_START
     SELECT: BUTTON_SELECT
     B: none
     X: none
     Y: none
   ```
7. The game's own control option must stay on Stylus, right-handed.

`BUTTON_A` is Android's name. On the AYN Thor it is also the letter printed on the button. On pads with an Xbox layout the letters match too; on Nintendo-style pads check which button sends which name.

## Check that it works

1. Main menu: press `BUTTON_A` twice on Multiplayer. It opens without a touch.
2. Bot match: Multiplayer > Multi-card > Create game > Battle > any arena > any hunter. `BUTTON_X` adds a bot, `BUTTON_START` starts, R2 begins.
3. Turn with the right stick. The view must turn steadily and stop when the stick is released.
4. Face the bot and hold L2. The crosshair turns red (white for Trace) and follows the bot; amber when a wall is between. With two bots in view, a quick flick of the right stick moves the lock to the one on that side. A slow push moves the aim up to about 9 degrees off the bot, and it springs back on release.
5. Press Y twice: missiles, then the earlier weapon again.
6. In a match with a person, L2 must **not** lock.

## Build

```bash
python3 tools/build.py            # writes release/*.xml, *.txt and *.mch
python3 tools/build.py --check    # exit code 0 when release/ matches the source
python3 tools/build.py --arm9 arm9.bin   # optional: compare the patched instructions with the user's own ARM9
python3 tools/player_name.py Samus       # optional: a code for the in-game name
```

Needs Python 3.8+ and clang with the ARM target. The released files were built with Apple clang; another clang version can produce different but equivalent code, so `--check` can report a difference without a fault.

When you change `src/hook.c`:

- Do not use `/` or `%` on variables. There is no runtime library; the build stops with `undefined symbol`. Use the game's own routines (`fdiv`, `fsqrt`).
- Keep `entry` first and the code under 0x25F0 bytes. The struct `S` has 72 words reserved.
- Test in a bot match and in the story before you release, and run a match with a person to confirm that L2 does not lock.

How the code works, with every address: [docs/DESIGN.md](docs/DESIGN.md).
