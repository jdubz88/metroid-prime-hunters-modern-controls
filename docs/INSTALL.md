# Install

These steps are for **PitahayaDS 1.2 on Android**. On a Mac, follow [MAC.md](MAC.md) instead. AI agents: the same steps with exact values and checks are in [AGENTS.md](../AGENTS.md).

## 1. Check your game

You need your own copy of the **USA, first release (Rev 0)** game. In PitahayaDS, the cheats page of the game must show the code `AMHE E18D1857`. If it shows `AMHE 187B29B5`, you have Rev 1 and these codes will not work.

## 2. Import the codes

> PitahayaDS warns that importing deletes **all** cheats you imported before. In our tests some of them stayed. If you use others, note them down first, and check the list afterwards.

1. Download `metroid-prime-hunters-modern-controls.xml` from the [Releases](../../../releases) page to your device.
2. In PitahayaDS open **Settings > Cheats > Import cheats** and pick the file.
3. Start the game. Press **Back** and open **Cheats > JDubs Mod**.
4. Tick **JDubs Mod (aim, buttons, lock-on, calm camera)**. For a 16:9 picture also tick **Widescreen (16:9)**.
5. If an older copy of this mod or another aiming cheat is in the list, untick it. Never run two at once.
6. Leave the cheat pages with **Back**, which is what saves the ticks. Then close the game and start it again. Importing a newer file can clear earlier ticks, so check them after an update.

## 3. Set up the right stick and buttons

In the game press **Back** and open **Controller touch mapping**.

**Right-stick aim**

| Setting | Value |
|---|---|
| Center | X 128, Y 96 |
| Horizontal range | 200 DS pixels |
| Vertical range | 90 DS pixels |
| Sensitivity | 150% (this is your aim speed; 200% turns about twice as fast at full tilt, 125% is slower) |
| Short swipes from center | off |

**Actions** (each one is a button that touches one point of the DS screen)

| Action | Android button | X | Y |
|---|---|---|---|
| Morph ball | BUTTON_X | 230 | 172 |
| Missiles | BUTTON_Y | 118 | 28 |
| Power beam (and special weapons) | BUTTON_A | 85 | 28 |
| Next weapon | BUTTON_R1 | 232 | 32 |
| Next weapon | BUTTON_THUMBR (press the right stick) | 231 | 30 |
| Scan visor | BUTTON_L1 | 128 | 170 |
| Scan OK | BUTTON_THUMBL (press the left stick) | 128 | 138 |

The points must match, within two pixels. The code recognises the buttons by them. Coming from another setup, check Y and R1 above all: with a point elsewhere on the missile icon, Y selects missiles but never switches back.

## 4. Set the normal DS buttons

In PitahayaDS's normal controller settings:

| DS button | Set it to |
|---|---|
| D-pad | Left stick (and your D-pad) |
| L | R2 |
| R | L2 |
| A | BUTTON_B |
| Start, Select | Start, Select |
| B, X, Y | leave empty |

It looks odd that DS A goes on the B button. DS A is jump in this game, and the code turns the Thor's A into "OK" by itself.

## 5. Check the game's options

In the game's own **Options**, keep the controls on **Stylus, right-handed** (the default).

For widescreen, choose a layout with a 16:9 upper screen, for example **Top 16:9**.

## 6. Try it

Start **Multiplayer > Multi-card play > Create game**, add a bot with X and press Start. Hold L2 when you see the bot: the crosshair turns red and the view follows it.

| Problem | Fix |
|---|---|
| Nothing changed | Wrong game version, or the code is not ticked. See steps 1 and 2. |
| The view jumps or drifts | Check the right-stick values in step 3, above all "Short swipes" off. |
| A does not press OK | The Power beam action must be at 85, 28. |
| L2 does not lock | Lock-on works only in the story and in matches with nobody but bots, not with the Imperialist, and not through walls. |
| Too fast or too slow | Change Sensitivity in step 3. At the same setting, 1.3.1 turns about 3% faster than 1.3.0 and about 9% slower than 1.2.0. |

## Coming from an older version

Import the new file, untick the old **Modern Controls** entry (the name until 1.2.0), tick **JDubs Mod**, and restart the game. The stick and button settings stay the same.

## Undo

Untick the codes and restart the game. Your save is not changed by the mod.
