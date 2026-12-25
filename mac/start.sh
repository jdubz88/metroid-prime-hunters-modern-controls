#!/bin/bash
# Starts the game in melonDS with the right-stick add-on.
# Folder: melonDS.app, hunters-stick.dylib and this file together; the game one folder up.
export HUNTERS_AIM_SPEED=100     # percent
export HUNTERS_INVERT_Y=0        # 1 = pushing up looks down
export HUNTERS_DEAD_ZONE=10      # percent
here="$(cd "$(dirname "$0")" && pwd)"
game="${1:-$(ls "$here"/../*.nds | head -1)}"
export DYLD_INSERT_LIBRARIES="$here/hunters-stick.dylib"
exec "$here/melonDS.app/Contents/MacOS/melonDS" --fullscreen "$game"
