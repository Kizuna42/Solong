#!/usr/bin/env bash
# 確保と読み込みの失敗を 1 回ずつ起こし、マップを受理せずに後始末して終わるかを検査する。
#   使い方: bash tests/fault_injection.sh（minilibx-linux の取得が必要。make は不要）
set -eu
cd "$(dirname "$0")/.."

TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
BIN=$TMP/fault_injection
PASS=0
FAIL=0

cc -g -std=gnu17 -Wall -Wextra -Werror -fsanitize=address,undefined \
	-fno-sanitize-recover=all -Iincludes -Ilibft \
	-Dmalloc=test_malloc -Dfree=test_free -Dread=test_read \
	tests/fault_injection.c src/map.c src/map_checker.c src/flood_fill.c \
	src/utils.c src/set.c libft/src/ft_str/*.c libft/src/ft_mem/*.c \
	libft/src/ft_put/*.c libft/src/gnl/*.c -o "$BIN"
# 未解放の確保は fault_injection.c が数える
export ASAN_OPTIONS=detect_leaks=0:exitcode=42 UBSAN_OPTIONS=exitcode=42

# check <期待する終了コード> <説明> <コマンド...>
check() {
	local want=$1 desc=$2 status=0
	shift 2
	"$@" >"$TMP/out" 2>"$TMP/err" || status=$?
	if [ "$status" -eq "$want" ] \
		&& { [ "$want" -eq 0 ] || [ "$(head -n 1 "$TMP/err")" = "Error" ]; }; then
		PASS=$((PASS + 1))
	else
		echo "FAIL - $desc (exit=$status, expected=$want)"
		head -n 5 "$TMP/err" | sed 's/^/       /'
		FAIL=$((FAIL + 1))
	fi
}

# sweep <期待する終了コード> <FAIL_MALLOC|FAIL_READ> <map|gnl> <file>
# 呼び出しの回数を超えて失敗が起きなくなるまで、失敗させる回を 1 つずつ進める
sweep() {
	local want=$1 kind=$2 mode=$3 map=$4 n=1
	while [ "$n" -le 200 ]; do
		check "$want" "$mode $map $kind=$n" env "$kind=$n" "$BIN" "$mode" "$map"
		if ! grep -q injected "$TMP/out"; then
			break
		fi
		n=$((n + 1))
	done
	if [ "$n" -eq 1 ] || [ "$n" -gt 200 ]; then
		echo "FAIL - $mode $map: $kind の回数が想定外 ($n)"
		FAIL=$((FAIL + 1))
	fi
}

check 0 "失敗なしで有効マップを受理する" "$BIN" map map/map_minimal.ber
# run_tests.sh では、画面がない環境だと誤って受理しても MiniLibX の初期化で失敗し、見分けられない
check 1 "NUL バイトを含むマップを拒否する" "$BIN" map map/map_nul_byte.ber
for kind in FAIL_MALLOC FAIL_READ; do
	sweep 1 "$kind" map map/map_bad_last_line.ber
	sweep 0 "$kind" gnl map/map_minimal.ber
done
# 有効マップは、失敗が起きた回だけ拒否される
for kind in FAIL_MALLOC FAIL_READ; do
	n=1
	while env "$kind=$n" "$BIN" map map/map_minimal.ber 2>/dev/null | grep -q injected; do
		check 1 "map map/map_minimal.ber $kind=$n" env "$kind=$n" "$BIN" map map/map_minimal.ber
		n=$((n + 1))
	done
done

echo "passed: $PASS, failed: $FAIL"
[ "$FAIL" -eq 0 ]
