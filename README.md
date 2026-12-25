# The JDubs Mod for *Metroid Prime Hunters*

Modern twin-stick controls, lock-on and a steady camera, by SteelTigerZero. (Up to version 1.2.0 this mod was called "Modern Controls".)

Play *Metroid Prime Hunters* (Nintendo DS) like a modern twin-stick shooter: move with the left stick, aim with the right stick, hold a trigger to lock on, and use buttons for everything that used to need the touchscreen. The touchscreen still works whenever you want it.

![Locked on to a bot on the AYN Thor](docs/images/locked.jpg)

It is a set of cheat codes that you import into the emulator. It changes nothing on disk, and you can switch it off at any time. **No game files are included; you need your own copy of the game.**

- **I want to play:** read on, then follow [docs/INSTALL.md](docs/INSTALL.md) (about 10 minutes).
- **I am an AI agent, or I want my AI agent to set this up:** use [AGENTS.md](AGENTS.md).
- **I want to know how it works:** see [docs/DESIGN.md](docs/DESIGN.md).

## Why use it

*Hunters* was built for a stylus. You held the DS in one hand, aimed with the pen in the other, and tapped small icons to change weapons. On a handheld with two sticks that is awkward, and it can make your hands cramp. The JDubs Mod changes the whole game to suit a controller:

| In the original game | With the JDubs Mod |
|---|---|
| Aim by dragging a pen on the touchscreen | Aim with the right stick: an even speed, fine control near the middle, and it stops when you let go |
| Keep every moving enemy in your sights by hand | Hold L2 to lock on, push the stick to adjust, flick it to switch targets |
| Tap icons for missiles, special weapons, morph ball and scans | One button each; Y and A swap weapons without a menu |
| Put the controller down to tap messages, menus and lobbies | Every screen works with buttons |
| The view bounces, tilts, dips, shakes and drifts by itself | The camera moves when you or your lock-on move it |
| The visor display slides around whenever you turn | The visor display stays still and is easy to read |
| 4:3 picture | Optional 16:9 |

**The parts work together.** Lock-on is easier to follow because the camera and the visor do not shake, small corrections are easier because the aim is even, and you never have to let go of the sticks to press something on the screen.

**A calmer picture.** Camera shake, bobbing and drifting bother some players. This mod takes nearly all of that out. It is a comfort option, not a medical one: if a game makes you feel unwell, stop playing.

**Low risk.** It changes no game files and not your save, and you can switch it off at any time.

## What it does

- **Smooth right-stick aim.** Steady speed at every tilt, fine control near the middle, fast turns at the edge, and it stops dead when you let go. The camera turns together with the crosshair.
- **Steady camera.** The view no longer bounces while you walk, tilts when you sidestep, dips when you land, shakes from hits and explosions, or drifts when you stand still.
- **Still visor.** The energy bar, icons and helmet frame no longer slide with every turn. With lock-on that used to look like shaking, because following a target means many small turns.
- **Still crosshair.** The crosshair stays in the middle of the screen while you turn or follow a target. In the original game the camera trails behind the aim, so the crosshair slides around.
- **Lock-on.** Hold L2 to turn to the nearest visible target and follow it, in the spirit of the first *Metroid Prime*. While locked, push the right stick gently to move your aim a little off the middle of the target (up to about 9 degrees); let go and it springs back. A quick flick left, right, up or down jumps to the next target on that side. Let go of L2 to release.
- **The crosshair shows the lock.** Red: locked on. Amber: locked, but something is in the way. (Trace's crosshair is already red, so his turns white.)
- **All weapons on buttons.** Y switches missiles on and off. A steps through the power beam and every special weapon you have picked up. Weapons without ammo are skipped.
- **No touchscreen needed.** Scans, messages, story text, menus, the gunship, the map, the weapon wheel, bot lobbies, online lobbies and match results all work with buttons.
- **Optional 16:9 widescreen**, as a separate code.

**Lock-on is on purpose switched off against real people.** It works in the story and in matches where everyone else is a bot. In a match with another person, online or local, L2 does not lock. Please keep it that way if you change the mod: against people it would be an aimbot.

## What you need

| | |
|---|---|
| Game | *Metroid Prime Hunters*, **USA, first release (Rev 0)**. The emulator shows its game code as `AMHE E18D1857`. Rev 1 (`AMHE 187B29B5`), Europe, Japan and Korea **do not work** with these codes. |
| Emulator | [PitahayaDS](https://github.com/ZachyTemp/PitahayaDS) 1.2 on Android, a melonDS version that can turn a right stick into DS touches. |
| Or a Mac | The official [melonDS](https://melonds.kuribo64.net) 1.1 with the small stick add-on in [mac/](mac). See [docs/MAC.md](docs/MAC.md). |
| Controller | Two sticks. Made and tested on the AYN Thor. The Mac add-on is set up for an Xbox controller and was tested with scripted stick input. |

Other emulators can load the same Action Replay codes, but without PitahayaDS or the Mac add-on there is nothing that feeds the right stick to them. Real DS hardware is untested.

## Controls

Buttons are named by the letter printed on the AYN Thor. On other pads, go by the Android button name in [docs/INSTALL.md](docs/INSTALL.md).

| Button | In the game | In menus and messages |
|---|---|---|
| Left stick | Move | Move the highlight |
| Right stick | Aim; while locked: slow push shifts the aim a little, quick flick goes to the next target on that side | |
| R2 | Fire, scan, bombs in ball form | |
| L2 (hold) | Lock on; zoom with the Imperialist; boost in ball form | |
| A | Power beam, then each special weapon you own | OK, yes, next page |
| B | Jump | Back, no |
| X | Morph ball / alternate form | Add a bot (in a bot lobby) |
| Y | Missiles; again: back to the weapon you had | |
| R1, R3 | Next weapon, missiles included | |
| L1 | Scan visor on and off | |
| Start | Map | Start a bot match |
| Select | On the map: quit the game | |

In most menus the first press of A highlights an item and the second press picks it. That is how the original game works.

<details>
<summary><b>Gunship, results screen and online lobby</b></summary>

- **Gunship:** the D-pad moves a marker from box to box and A presses it. Hold A and use the D-pad to drag a slider. A on a weapon icon equips it. B goes back, or asks to leave the ship.
- **Map:** B closes it. Select asks whether to quit: A is yes, B is no.
- **Bot lobby:** X adds a bot. A accepts the bots one by one and then starts the match. Start begins right away.
- **Match results:** A plays again, B asks to quit. In that question, B closes it; D-pad left and then A quits. After an online match you may need to press A twice.
- **Lobby with a real person:** A starts the match. Start does nothing there.

</details>

<details>
<summary><b>Trace and the sniper rifle (Imperialist)</b></summary>

The Imperialist already uses the lock-on button for its zoom, so L2 zooms and there is no lock-on while you hold that rifle. The right stick aims as usual while zoomed. With any other weapon Trace locks on like everyone else. He still turns invisible when he stands still with the Imperialist.

</details>

## Playing online

Online play goes through a fan-run server and is set up in the emulator, not by this mod. What we learned while testing:

- **Error 80430** when you join a friend can mean that both devices are behind the same router. Putting one of them on a phone hotspot fixed it for us.
- **Error 52200** when you sign in a second time: close the game and start it again.
- The original game has a bug when you host a friends match with the buttons: picking "make this game available to" that way opens a lobby that never works. With this mod, A on that page works.
- We do not know what the server's operators think of cheat codes. Lock-on is off against people, but smooth aim and widescreen still change the game. Ask before you use them in organised play.

## Tested

Not every test was repeated for every version:

- **1.3.1:** all seven hunters, every weapon and morph ball button, the jump check, turning speed, lock-on accuracy, and short runs in two story rooms, all in the test lab. On the AYN Thor: one recording in the story, locked on to an enemy, with the crosshair in the same place in 306 of 310 frames and one game pixel off in 4. Not played online yet.
- **1.3.0:** all seven hunters, every weapon and morph ball button, the jump check, the lock-on aim shift, camera and visor movement before and after, and short runs in two story rooms, all in the test lab. On the AYN Thor: a short check in the story, with the visor position read from every frame of a recording. Not played online yet.
- **1.2.0:** lock-on with all seven hunters, the aim shift and target switching with one of them, random button mashing, the jump check and short runs in three story rooms in the test lab, and a bot match on the AYN Thor (62 frames a second, no late frames). Not played online yet.
- **1.1.2:** all seven hunters, random button mashing followed by a check of every weapon and morph ball button, two story rooms, and a bot match on the AYN Thor (62 frames a second, no late frames).
- **The build just before 1.1.2:** all 66 story rooms.
- **1.1.0:** the arenas and modes. (This page used to say that 1.1.0 also repeated the story rooms. That run turned out to be empty.)
- **1.0.0:** online and local wireless. Online play has not been repeated since.

What the tests cover:

- **Story:** every one of the 66 story rooms, including the boss rooms, with automatic play in a test lab. Lock-on was tried on every kind of enemy found in them. The bosses' weak points were tested by forcing them open, not by fighting each boss from start to end.
- **Multiplayer against bots:** all 26 arenas and all 7 modes, and all seven hunters with every weapon.
- **Online, AYN Thor against a Mac:** hosting and joining by buttons, full matches, results and play again. 62 frames a second (the DS's normal speed) with no late frames.
- **Local wireless:** hosting, joining and playing between two copies of melonDS on one computer.

The test lab played short stretches of each room with random input. It is not a complete playthrough from start to end by a person.

## Known issues

- **30 pictures a second.** The original game moves and draws at 30 steps a second on every device, and this mod does not change that. It makes each of those steps even.
- **Broken picture, seen once.** In one of four online matches the 3D picture on the Thor was broken from the start of the match (mostly black, with a stretched gun), while the match itself went on normally. It did not come back with the same steps and the cause is unknown. Leaving the match and restarting the game cleared it.
- **Keep the game's own control type on Stylus, right-handed** (Options). The codes expect it.
- **Vulnerable moments only.** Bosses and enemies that cannot be hurt right now do not lock.
- **Crash Pillars** were never seen locking in the tests.
- **Importing cheats in PitahayaDS can remove cheats** you imported before. The app says it deletes all of them; in our tests some stayed. Note down the ones you use first.
- **First press after the morph ball.** The game ignores a weapon button pressed right after you leave the ball. Press it again.
- A code that you untick while the game runs is only really off after you restart the game.

## Similar projects

Twin-stick aiming for this game is not new. If this one does not fit, look at:

- [MetroidPrimeHuntersRecomp](https://github.com/mstan/MetroidPrimeHuntersRecomp) (mstan) and HuntersRecomp (aabrole): native ports.
- PrimeHunterHack (IBreakGames) and MPH-Controller-Interpreter (Fighterbuilder): mouse or controller aiming on PC.
- mph-kr-n3ds-patch (hihun8072): New 3DS controls for the Korean version.

We did not find another one with lock-on.

Also by SteelTigerZero: [MODERN Controls for *Resident Evil: The Mercenaries 3D*](https://github.com/jdubz88/mercenaries-3d-modern-controls) (Nintendo 3DS).

## Credits and licence

Created by Joshua Westad, published as SteelTigerZero. The code was written by Anthropic's Claude under his direction. Full credits are in [CREDITS.md](CREDITS.md). MIT licence, see [LICENSE](LICENSE).

This is an unofficial fan project. It is not connected to Nintendo. *Metroid* and *Metroid Prime Hunters* are trademarks of Nintendo.
