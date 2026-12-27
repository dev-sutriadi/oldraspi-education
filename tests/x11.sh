#!/bin/sh
set -eu
conf=$(mktemp -d)
export XDG_CONFIG_HOME="$conf"
./ruztpi-education &
pid=$!
trap 'kill "$pid" 2>/dev/null || true; rm -rf "$conf"' EXIT
window=$(xdotool search --sync --onlyvisible --name '^Ruztpi Education$' | head -n1)
xdotool windowfocus --sync "$window"
xdotool key --delay 100 f 1 2 Return Escape
xdotool mousemove --window "$window" 262 385 click --repeat 2 --delay 100 1
xdotool key --delay 80 Up Up Up Up Up Right Right Right Right Right Return
xdotool key --delay 90 Escape 4 t
xdotool mousemove --window "$window" 135 107 click 1
xdotool mousemove --window "$window" 130 208 click 1
xdotool key --delay 90 Return Escape Escape
xdotool mousemove --window "$window" 323 233 click 1
xdotool key --delay 90 Right Escape Escape m Right 2 F2 Escape Escape Escape
xdotool keydown ctrl key q keyup ctrl
wait "$pid"
grep '^hitung 1 1 ' "$conf/ruztpi-education/riwayat"
grep '^logika 0 2 100 ' "$conf/ruztpi-education/riwayat"

grep '^sains 0 3 ' "$conf/ruztpi-education/riwayat"
