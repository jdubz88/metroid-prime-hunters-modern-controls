# How it works

Everything here is for the USA Rev 0 game, `AMHE E18D1857`. Addresses are DS main memory. The layout of players and entities comes largely from the [MphRead](https://github.com/NoneGiven/MphRead) project; the rest was found by reading the game's code and testing.

## Overview

The cheat copies about 9 KB of ARM code to `0x02001800`, a region this game does not use, and redirects five instructions in the game to it. The code is written in C (`src/hook.c`). `tools/build.py` compiles it, resolves its internal calls and writes it as Action Replay lines.

| Place | Original | What the hook does |
|---|---|---|
| `0x02029794` | call to `0x020524F8` (read the touchscreen) | `hook`: after the game reads the pen, decide what the touch means this step |
| `0x02029A30` | `mov r0, r0, lsl #16` (keys pressed) | `keys`: change A and B while a menu or message is up |
| `0x0202A0B8` | `mov r6, r4` (player input) | `inject`: hand the game our smoothed pen movement |
| `0x0202433C` | `mov r0, r10` (before the aim is turned) | `turn` and `aim`: set the exact turn for this step |
| `0x02103740` | start of the box test on the gunship's screens (overlay) | `probe`: collect the boxes that are live right now |

The first four live in the ARM9 binary and are always present. The gunship routine is in an overlay, so its line only applies while the original instructions are there.

The state (`struct S`) is at `0x02003E00` and a version word at `0x02003DFC`. The code is copied only when the version word differs. A running game therefore copies it once, and a new version replaces an old one cleanly.

## Aim

PitahayaDS turns the right stick into a pen that slides across the touchscreen, lifts at the edge and starts again in the middle. In the unmodified game each lift causes a stop or a jump.

The pen also moves in whole pixels, so at a gentle tilt its steps are uneven (1, 2, 1, 1, 2...) although the stick is still. `pen()` therefore keeps its own idea of the pen's place and speed. Each step it predicts where the pen should be, compares, and corrects the speed by what does not fit: strongly just after a start or a big change, then less and less the longer the prediction holds. It knows where the app lifts the pen, so it can tell a new grip from a released stick, and it allows for game steps that take three screen refreshes instead of two.

A program that knows the real stick position can skip the pen. If the word at `0x02003F20` is not zero, the code takes the turn straight from the block there: `+0` a countdown the program keeps refreshing (6), `+4` and `+6` a touch point or -1, `+8` and `+12` the turn to the right and down, 3584 at full stick. The Mac add-on uses this. `aim()` turns that speed into degrees per step with a curve: about 45 degrees a second at half stick and about 300 at full stick after a short ramp (`MAXX`, `MAXY`). The camera is pulled along with the aim, because the game lets it trail by up to 13.5 degrees.

Touches at a few exact points are the mapped buttons. They are recognised by position: morph ball `230,172`, missiles `118,28`, power beam and OK `85,28`, next weapon `232,32` and `231,30`, scan visor `128,170`, scan OK `128,138`.

The game also jumps on a double tap, which it sees as a second touch 3 to 7 game steps after the last one, anywhere on the screen. A stick press or a quick flick would set that off, so `inject()` clears the flag (`0x20` at `+0x34` of the player's input) for the local player. Every console works out double taps for all players from the touches it receives, so `hook()` also holds a new touch back until 9 steps have passed, and `pen()` keeps a flick as one touch. The jump button is not affected. "Scan OK" only touches the screen while a message is open.

Only the aiming pen is held back between touches, never a button: a held-back button press is a lost one. And while no message is open, the left stick point is ignored only for as long as it is held. The code must leave that state by itself, or every other touch button stays dead.

**Steady camera.** Walking makes the view, the aim point and the gun bounce with the cosine of a step phase (`+0xFC` of the player, 1/4096 degree, 270 to 450). The hook sets it to 256 for the local player; the game adds 14, and at 270 degrees the cosine is zero.

Since 1.3.0 the hook also does this for the local player in every game step:

- It clears the shake strength (`+0x644`, set by hits and explosions), the landing dip (`+0x44C`) and the sideways and forward tilt angles (`+0x684`, `+0x688`). The game adds a little tilt again before it draws, so a trace of it can remain.
- It holds the count of steps without input (`+0x408`) at 30. From 60 on the game lets the view drift.

**Still crosshair.** The crosshair is drawn where the aim points (`+0x9C`), but the camera direction (`+0x4C`) trails behind it, so every turn or lock-on correction pushes the crosshair off the middle. `turned` is called at `0x0202436C`, right after the game has turned the aim, and `follow()` sets the camera direction equal to the aim in the same step, for the local player only. While locked, `ease()` closes three quarters of a small gap per step, so a jittery target shakes the view less than itself.

**Still visor.** Two routines (`0x0202858C` sideways, `0x02027DF0` up and down) turn the average of the last turns into a visor offset of up to 8 pixels each way, and the icons and bars follow it. The code replaces `asr r1,r1,#14` in both (`0x020285A4`, `0x02027E08`) with `mov r1,#0`, so the offset is always zero.

## Lock-on

While L2 (the DS R button) is held, `find()` walks the entity list from the local player (`+0x14` is the next entry) and scores every target by angle first and distance second. A target must be:

- an enemy (type 23) with health left, that can be shot (flag `0x40`) and is not invincible (flag `0x08`), or
- a rival hunter (type 25) that is alive, visible and on another team,
- within about 35 degrees and 50 units, with nothing solid in between (the game's own ray test at `0x021188EC`).

A flick of the right stick (`aim()`) calls `find()` again with the stick's direction. It then only accepts targets within about 55 degrees of that direction on the screen, prefers the nearest one, and keeps the old target if there is none. The stick has to come back to the middle before the next switch.

Only a flick switches: the stick has to go from the middle to the switching point within `FLICK` game steps (4, about 130 ms). Anything slower, or a flick with no target on that side, moves the aim off the middle of the locked target instead, by up to `NUDGE` (9 degrees), eased in and out. After a switch the stick must return first, so the flick itself does not shift the new aim.

Some boss weak points are never marked as visible by the game. They are accepted by enemy type: Cretaphid's crystal, Gorea's arms and seals, Slench's eye and hit zones.

`solo()` allows lock-on only in the story (`0x020E78FC` is 2) or when the number of bots plus one equals the number of players. **This gate is a deliberate part of the design. Keep it.**

The crosshair colour is written to the sprite palette every frame, and the crosshair's palette index is set in two places the game reads (`0x020DE916`, `0x020DE89E`).

## Weapons

`weapon()` picks the next weapon the player owns and has ammo for, and calls the game's own equip routine (`0x0200C5FC`), so its sounds, animations and rules stay. Missiles remember the weapon they replaced.

## Buttons instead of the touchscreen

- **Messages, scans and yes/no boxes:** `boxes()` sees that a box is up (`0x020DE654`), checks its kind, and touches OK, YES, NO or the page arrows for a few steps.
- **Front-end menus:** the game already has D-pad support. A and B are only swapped to match the letters on the device.
- **Bot lobby, match results, one online page:** recognised by the description of the open screen (`0x0214C7E4`), then touched at the right spot. The online page is "make this game available to", where the original game's own button press opens a lobby that never works.
- **Gunship:** these screens only know the pen. A touch far outside the screen makes the game test every live box without pressing one. `probe` writes them down, the D-pad picks one, and A puts the pen there. Four corner marks are drawn with the last four hardware sprites.

## Widescreen

Three patches change the camera's shape from 4:3 to 16:9: `0x02110FFC` and `0x0211C638` load a height of 144 instead of 192, and `0x02110820` holds the ratio. This is the existing Rev 1 code from DeadSkullzJr's cheat database, moved to the matching places in Rev 0.

## How it was tested

The test lab runs the game in [py-desmume](https://github.com/SkyTemple/py-desmume) with a script that plays: it warps to every object in a story room, or fights bots in an arena, with random input, and checks after each step that the code is intact, that a lock never stays on a dead target, and that menus close. In that lab the game sometimes stops when the script warps straight into a door. The unmodified game does the same (in 10 of the 15 rooms compared), so it comes from the warping, not from the mod. The lab needs the game, so it is not part of this repository. Play on the AYN Thor and online matches between the Thor and a Mac were checked from screenshots and by hand.
