#!/bin/bash
# Builds the loader with the menu inside. Run on Linux or in WSL. See docs/BUILDING.md.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
sdk=${PS5_PAYLOAD_SDK:-/opt/ps5-payload-sdk}
gscc=${GSCC:?Set GSCC to the path of the gscc script compiler, see docs/BUILDING.md}
out="$here/xyral-bo2-mp-v0.3-PS4-TEST2.elf"
cd "$here/src"
"$gscc" maps/mp/gametypes/_rank.gsc "$here/menu/_rank.gsc" rank.gscbin
for s in ambientpackage development_dvars sticky_grenade; do
    "$gscc" maps/mp/_$s.gsc "$here/menu/_$s.gsc" $s.gscbin
done
"$sdk/bin/prospero-clang" -std=gnu11 -Wall -Wextra -Werror -Os -o "$out" main.c hook.S script.S -lSceNotification
echo "built $out ($(stat -c%s "$out") bytes)"
