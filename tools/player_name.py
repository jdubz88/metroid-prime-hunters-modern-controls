#!/usr/bin/env python3
"""Print an Action Replay code that sets your in-game name (1 to 7 letters or digits).

    python3 tools/player_name.py Samus

Only needed when the emulator's own nickname setting does nothing in this game (PitahayaDS 1.2).
It replaces the default name "melonDS". Add the printed lines as a new cheat for the game.
"""
import re, struct, sys

if len(sys.argv) != 2 or not re.fullmatch(r'[A-Za-z0-9]{1,7}', sys.argv[1]):
    sys.exit(__doc__)
name = sys.argv[1]
u = [ord(c) for c in name] + [0] * (10 - len(name))                 # DS user settings: 10 UTF-16 characters, then the length
a = struct.unpack('<2I', name.encode().ljust(8, b'\0'))             # the game's own copy, plain text
L = [(0x127FFC86, u[0])] + [(0x027FFC88 + 4 * i, u[1 + 2 * i] | u[2 + 2 * i] << 16) for i in range(4)]
L += [(0x127FFC98, u[9]), (0x127FFC9A, len(name)), (0x520EADE8, 0x6F6C656D), (0x020EADEC, a[1]), (0x020EADE8, a[0]), (0xD2000000, 0)]
print('\n'.join('%08X %08X' % l for l in L))
