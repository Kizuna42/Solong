#!/usr/bin/env bash
# Run only inside a new virtual display. Requires xvfb, xauth and xdotool.
set -eu
cd "$(dirname "$0")/.."
timeout 15 xvfb-run -a bash -eu <<'PLAY'
tmp=$(mktemp -d)
log=$tmp/game.log
trap 'rm -rf "$tmp"' EXIT

play() {
    ./so_long "$1" >"$log" &
    pid=$!
    window=$(xdotool search --sync --onlyvisible --name So_long | head -1)
    xdotool windowfocus "$window"
}

play map/map_minimal.ber
xdotool key a w d d d d
wait "$pid"
test "$(grep '^count:' "$log")" = "$(printf 'count: %s\n' 1 2 3 4)"
grep -q 'won in 4 moves' "$log"
echo "PASS walls, pickup, four steps including exit"

printf '%s\n' 11111 1PE01 1C001 11111 >"$tmp/gate.ber"
play "$tmp/gate.ber"
xdotool key d s w d
wait "$pid"
grep -q 'won in 3 moves' "$log"
echo "PASS locked exit stays blocked until the last pickup"

play map/map_correct.ber
width=$(xdotool getwindowgeometry --shell "$window" | sed -n 's/^WIDTH=//p')
test "$width" -le "$(xdotool getdisplaygeometry | cut -d' ' -f1)"
xdotool type --delay 25 dddddsssssdddddddddwwwddddddddwddd
wait "$pid"
grep -q 'won in 34 moves' "$log"
echo "PASS wide map scroll and exit"

play map/lantern.ber
xdotool key Left Right Right Down Down Right Right
xdotool key Escape
wait "$pid"
test "$(grep -c '^count:' "$log")" = 6
echo "PASS arrows, blocked move and Escape"

play map/lantern.ber
xdotool type --delay 25 ssssddddddddwwaawwssddssssadddddss
wait "$pid"
grep -q 'won in 34 moves' "$log"
echo "PASS Lantern Keep complete"
PLAY
