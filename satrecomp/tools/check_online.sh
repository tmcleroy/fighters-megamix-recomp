#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Tommy McLeroy. Part of satrecomp: https://github.com/tmcleroy/satrecomp
# The check of online play's rollback (port/online.h): a movie run straight, then again keeping the game every frame
# and going back EVERY:BACK frames each time (the frames run again unheard and, but the last, undrawn, as a match's
# rollback runs them). The game's memory and processors (Port::GameHash) must be the same at every frame.
#   check_online.sh [FRAMES] [MOVIE] [EVERY:BACK]
# Environment: GAME, DISC, B (the build's folder; defaults as in build.mk).
set -e
GAME=${GAME:-fighting_vipers}
FRAMES=${1:-3000}
MOVIE=$2
BACK=${3:-5:4}
WORK=work/$GAME
PORT=${B:-build/$GAME}/$GAME
DISC=${DISC:-$(ls disc/*.cue disc/*.iso disc/*.chd 2>/dev/null | head -1)}
TAG=$(basename "${MOVIE:-boot}" .txt)
mkdir -p "$WORK/check"
run() { # name, rollback
    cp "$WORK/backup.bin" "$WORK/check/online_$1.bin" 2>/dev/null || rm -f "$WORK/check/online_$1.bin"
    "$PORT" --disc "$DISC" --backup "$WORK/check/online_$1.bin" --headless --frames "$FRAMES" ${MOVIE:+--movie "$MOVIE"} \
        --rollback-test "$2" --hash-log "$WORK/check/${TAG}_online_$1.txt" > "$WORK/check/${TAG}_online_$1.log" 2>&1
}
run straight 0:0 &
run rollback "$BACK" &
wait
for name in straight rollback; do
    if [ "$(wc -l < "$WORK/check/${TAG}_online_$name.txt")" -ne "$FRAMES" ]; then
        echo "FAILED: $TAG: the '$name' run stopped before $FRAMES frames (see $WORK/check/${TAG}_online_$name.log)"
        exit 1
    fi
done
if cmp -s "$WORK/check/${TAG}_online_straight.txt" "$WORK/check/${TAG}_online_rollback.txt"; then
    echo "OK: $TAG: going back $BACK gives the same game as running straight for $FRAMES frames"
else
    echo "MISMATCH: $TAG: rollback $BACK and a straight run differ, first at frame $(cmp "$WORK/check/${TAG}_online_straight.txt" "$WORK/check/${TAG}_online_rollback.txt" | awk '{print $NF}')"
    exit 1
fi
