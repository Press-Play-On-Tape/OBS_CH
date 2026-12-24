#!/bin/sh
# Plays O.B.S. on this computer (not the board): an autopilot through every
# screen, saving a frame of each to scripts/host_test/shots/*.ppm (and .png,
# 2x, if python3 has Pillow).
#
#     sh scripts/host_test/run.sh     (from anywhere)
#
# The parts (see main.cpp) do not depend on each other, so they run side by
# side. inc/ stands in for the CHGame library, enough to see the layout.
cd "$(dirname "$0")" || exit 1
rm -rf shots; mkdir -p shots
clang++ -std=c++17 -O2 -g -fsanitize=undefined -fno-sanitize-recover=undefined -Wno-everything \
    -Iinc -I../.. main.cpp $(find ../../src -name '*.cpp') -o obs_host || exit 1
pids=""
for part in menus game boss soak1 soak2; do
    ./obs_host $part > "shots/$part.txt" 2>&1 & pids="$pids $!"
done
failed=0
for p in $pids; do wait "$p" || failed=1; done
cat shots/*.txt
python3 -c "
import glob
from PIL import Image
for p in glob.glob('shots/*.ppm'): Image.open(p).resize((256, 256), Image.NEAREST).save(p[:-4] + '.png')
" 2>/dev/null
[ $failed = 0 ] && echo "ALL PARTS PASSED" || echo "A PART FAILED"
exit $failed
