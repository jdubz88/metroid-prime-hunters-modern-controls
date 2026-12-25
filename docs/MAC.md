# Play on a Mac

The official [melonDS](https://melonds.kuribo64.net) 1.1 can map a controller's buttons, but not a right stick for aiming. A small add-on fills that gap: it reads your controller and hands the stick to the cheat code. Aiming is more direct than on Android, because no pen movement has to be imitated.

You need your own copy of the **USA, first release (Rev 0)** game, a controller that macOS knows (Xbox, PlayStation and most others), and Apple's command line tools (`xcode-select --install`). Tested on an Apple silicon Mac with macOS 27, so far with scripted stick and button input rather than long play sessions.

## 1. Set up the folder

```
Metroid Prime Hunters/
  Hunters.nds                      your game
  Hunters.mch                      the cheat file, same name as the game
  Emulator/
    melonDS.app                    the official melonDS 1.1
    hunters-stick.dylib            built in step 2
    start.sh                       from the mac folder
    portable/                      an empty folder; melonDS keeps its settings here
```

1. Download melonDS 1.1 for macOS from its [releases page](https://github.com/melonDS-emu/melonDS/releases) and put the app in `Emulator`.
2. Download `metroid-prime-hunters-modern-controls.mch` from this project's [Releases](../../../releases) page and give it exactly the name of your game file, ending in `.mch`.

## 2. Build the add-on

In Terminal, in this repository:

```bash
clang -O2 -fobjc-arc -dynamiclib -arch arm64 -arch x86_64 -mmacosx-version-min=11.3 -framework Foundation -framework GameController mac/hunters-stick.m -o hunters-stick.dylib
```

```bash
codesign -s - -f hunters-stick.dylib
```

Copy `hunters-stick.dylib` and `mac/start.sh` into `Emulator`.

## 3. Settings in melonDS

Open melonDS once and set:

| Where | Setting |
|---|---|
| System | Enable cheats: on. Under Setup cheat codes, both codes ticked |
| Config > Video settings | OpenGL renderer; internal resolution to suit your screen (12x fills a 3024-pixel display); better polygon splitting on |
| View > Screen sizing | Top only |
| View > Aspect ratio | Top 16:9 |
| Config > Input and hotkeys | see below; also give "Swap screens" a key, for example T, to look at the touch screen (Tab does not work) |

| DS button | Controller |
|---|---|
| A | B |
| L | Right trigger |
| R | Left trigger |
| D-pad | Left stick or D-pad |
| Start, Select | Menu, View |
| B, X, Y | leave empty |

Do not map A, X, Y, the bumpers or the stick presses in melonDS: the add-on handles those.

## 4. Play

Run `Emulator/start.sh`. The buttons are the same as in the [README](../README.md#controls), with RT and LT for R2 and L2. Aim speed, dead zone and inverted up/down are the three lines at the top of `start.sh`.

Lock-on is off against real people here too.

## How the add-on works

`start.sh` loads it into melonDS with `DYLD_INSERT_LIBRARIES`. That works because the official build is not locked down by a hardened runtime. It notices the memory block melonDS creates for the DS and writes 16 bytes into it, at DS address `0x02003F20`, and only while the cheat is loaded. It changes no files and does not use the network.
