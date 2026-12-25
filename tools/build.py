#!/usr/bin/env python3
"""Build the JDubs Mod cheat for Metroid Prime Hunters (USA, Rev 0) from src/hook.c.

    python3 tools/build.py                       write release/*.xml, *.txt and *.mch
    python3 tools/build.py --check               build in memory and compare with release/
    python3 tools/build.py --arm9 arm9.bin       also check the patched instructions against your own
                                                 decompressed ARM9 (loaded at 0x02000000 or 0x02004000)

Needs Python 3.8+ and a clang that can target ARM (Apple's clang and LLVM's both can). No game file is needed.
"""
import argparse, pathlib, struct, subprocess, sys, tempfile, zlib
import xml.dom.minidom

ROOT = pathlib.Path(__file__).resolve().parent.parent
NAME = 'metroid-prime-hunters-modern-controls'
CODE, STATE, VERSION = 0x02001800, 0x02003E00, 0x02003DFC   # where the code, its variables and its version word live
CODE_LIMIT, STATE_WORDS = 0x25F0, 72
TOUCH, INJECT, TURN, KEYS, SHIP = 0x02029794, 0x0202A0B8, 0x0202433C, 0x02029A30, 0x02103740   # patched places
TURNED = 0x0202436C                           # right after the game has turned the aim; loads the player's flags
HUD_X, HUD_Y = 0x020285A4, 0x02027E08   # turning speed becomes the visor's offset here; mov r1,#0 keeps the visor still
WIDESCREEN = '''52110FFC E5991664 02110FFC E3A01090 D2000000 00000000
5211C638 E59A1664 0211C638 E3A01090 D2000000 00000000
92110820 00001555 12110820 00001C72 D2000000 00000000'''


def bl(at, to, link=True):
    return (0xEB000000 if link else 0xEA000000) | (((to - at - 8) >> 2) & 0xFFFFFF)


def compile_hook(clang):
    with tempfile.TemporaryDirectory() as tmp:
        out = pathlib.Path(tmp) / 'hook.o'
        subprocess.check_call([clang, '-target', 'armv5te-none-eabi', '-marm', '-Oz', '-ffreestanding', '-fno-pic',
                               '-fomit-frame-pointer', '-mno-unaligned-access', f'-DSTATE=0x{STATE:x}',
                               '-c', str(ROOT / 'src/hook.c'), '-o', str(out)])
        return out.read_bytes()


def link(elf):
    """Take the .text.hook section and resolve the calls inside it."""
    off = struct.unpack_from('<I', elf, 32)[0]
    count, strings = struct.unpack_from('<HH', elf, 48)
    sections = [struct.unpack_from('<10I', elf, off + 40 * i) for i in range(count)]
    text = lambda base, o: elf[base + o:elf.index(b'\0', base + o)].decode()
    code, table, relocations = None, [], []
    for s in sections:
        name = text(sections[strings][4], s[0])
        if name == '.text.hook':
            code = bytearray(elf[s[4]:s[4] + s[5]])
        if s[1] == 2:
            for i in range(s[5] // 16):
                n, value, _, _, _, shndx = struct.unpack_from('<IIIBBH', elf, s[4] + 16 * i)
                label = text(sections[s[6]][4], n)
                # A compiler helper such as __aeabi_idiv would silently become a jump to nowhere.
                if n and not shndx:
                    sys.exit(f'undefined symbol: {label} (avoid / and % in hook.c)')
                table.append((label, value))
        if s[1] in (4, 9) and 'hook' in name and 'exidx' not in name:
            relocations.append(s)
    for s in relocations:
        for i in range(s[5] // s[9]):
            at, info = struct.unpack_from('<II', elf, s[4] + s[9] * i)
            if info & 255 not in (28, 29):
                sys.exit(f'unsupported relocation type {info & 255}')
            word = struct.unpack_from('<I', code, at)[0]
            target = table[info >> 8][1]
            struct.pack_into('<I', code, at, (word & 0xFF000000) | (((target - at - 8) >> 2) & 0xFFFFFF))
    symbols = dict(table)
    if symbols['entry'] != 0 or len(code) >= CODE_LIMIT:
        sys.exit('entry must come first and the code must fit')
    return bytes(code), symbols


def codes(code, sym):
    version = zlib.crc32(code + struct.pack('<3I', HUD_X, HUD_Y, TURNED)) | 1   # patches count too: a save state may hold an older version
    code += b'\0' * (-len(code) % 8)
    w = struct.unpack(f'<{len(code) // 4}I', code)
    lines = [(0x60000000 | VERSION, version), (0xE0000000 | CODE, len(code))]           # only if not loaded yet: copy it
    lines += [(w[i], w[i + 1]) for i in range(0, len(w), 2)]
    lines += [(STATE + 4 * i, 0) for i in range(STATE_WORDS)]
    lines += [(KEYS, bl(KEYS, CODE + sym['keys'])), (TURN, bl(TURN, CODE + sym['turn'])),
              (INJECT, bl(INJECT, CODE + sym['inject'])), (TURNED, bl(TURNED, CODE + sym['turned'])), (HUD_X, 0xE3A01000), (HUD_Y, 0xE3A01000),
              (TOUCH, bl(TOUCH, CODE)), (VERSION, version), (0xD2000000, 0)]
    lines += [(0x50000000 | SHIP, 0xE92D4000), (0x50000000 | SHIP + 4, 0xE24DD004), (0x50000000 | SHIP + 8, 0xE5903000),
              (SHIP, bl(SHIP, CODE + sym['probe'], link=False)), (0xD2000000, 0)]       # gunship code, when it is loaded
    return '\n'.join('%08X %08X' % l for l in lines)


def check_arm9(path):
    data = pathlib.Path(path).read_bytes()
    want = {TOUCH: bl(TOUCH, 0x020524F8), INJECT: 0xE1A06004, TURN: 0xE1A0000A, KEYS: 0xE1A00800,
            HUD_X: 0xE1A01741, HUD_Y: 0xE1A01741, TURNED: 0xE59A04C4}
    for base in (0x02004000, 0x02000000):
        if all(a - base + 4 <= len(data) and struct.unpack_from('<I', data, a - base)[0] == v for a, v in want.items()):
            return print('ARM9 check: all seven patched instructions match')
    sys.exit('ARM9 check FAILED: this is not a decompressed ARM9 of the USA Rev 0 game')


def outputs(controls):
    one = lambda s: ' '.join(s.split())
    x = f'''<?xml version="1.0" encoding="UTF-8"?>
<codelist>
<name>Metroid Prime Hunters - JDubs Mod</name>
<game>
	<name>Metroid Prime - Hunters (USA)</name>
	<gameid>AMHE E18D1857</gameid>
	<date>2026/12/24 00:00</date>
	<folder>
		<name>JDubs Mod</name>
		<allowedon>0</allowedon>
		<cheat>
			<name>JDubs Mod (aim, buttons, lock-on, calm camera)</name>
			<note>Smooth right-stick aim, buttons for every screen, steady camera, lock-on in story and bot matches.</note>
			<codes>{one(controls)}</codes>
		</cheat>
		<cheat>
			<name>Widescreen (16:9)</name>
			<note>Use with a 16:9 screen layout.</note>
			<codes>{one(WIDESCREEN)}</codes>
		</cheat>
	</folder>
</game>
</codelist>
'''
    xml.dom.minidom.parseString(x.encode())
    t = ('Metroid Prime Hunters (USA, Rev 0, AMHE E18D1857) - Action Replay codes\n\n'
         f'[JDubs Mod]\n{controls}\n\n[Widescreen 16:9]\n{WIDESCREEN}\n')
    m = (f'CAT 0 JDubs Mod\n\nCODE 1 JDubs Mod (aim, buttons, lock-on, calm camera)\n{controls}\n\n'
         f'CODE 1 Widescreen (16:9)\n{WIDESCREEN}\n')              # melonDS on a computer
    return {f'{NAME}.xml': x, f'{NAME}.txt': t, f'{NAME}.mch': m}


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--check', action='store_true')
    p.add_argument('--arm9')
    p.add_argument('--clang', default='clang')
    a = p.parse_args()
    if a.arm9:
        check_arm9(a.arm9)
    code, symbols = link(compile_hook(a.clang))
    print(f'code: {len(code)} bytes')
    bad = False
    for name, body in outputs(codes(code, symbols)).items():
        f = ROOT / 'release' / name
        if a.check:
            same = f.exists() and f.read_bytes() == body.encode()
            print(f'{name}: {"identical" if same else "DIFFERENT"}'); bad |= not same
        else:
            f.parent.mkdir(exist_ok=True); f.write_bytes(body.encode()); print('wrote', f.relative_to(ROOT))
    sys.exit(bad)
