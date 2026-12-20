#!/usr/bin/env bash
# Exercise a real X11 window on its own display, including normal teardown.
set -eu
cd "$(dirname "$0")/.."
for tool in timeout xvfb-run xauth xdotool xwininfo valgrind; do
    command -v "$tool" >/dev/null || { echo "missing $tool" >&2; exit 1; }
done
timeout 40s xvfb-run -a bash -eu <<'CHECK'
valgrind --error-exitcode=42 --track-origins=yes --leak-check=full \
    --errors-for-leak-kinds=definite,indirect ./so_long map/map_minimal.ber &
pid=$!
window=$(xdotool search --sync --onlyvisible --limit 1 --name '^So_long')
# MiniLibX initially selects every event. Wait for the game's own event mask.
while true; do
    kill -0 "$pid"
    events=$(xwininfo -id "$window" -events)
    if [[ $events == *KeyPress* && $events != *SubstructureRedirect* ]]; then
        break
    fi
    sleep 0.05
done
xdotool windowfocus --sync "$window" key Escape
wait "$pid"
CHECK
echo 'PASS window startup and shutdown under Valgrind'
