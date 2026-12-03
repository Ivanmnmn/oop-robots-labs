#!/bin/bash
# Проверка памяти: сборка с AddressSanitizer, LeakSanitizer и UBSan (Linux/WSL)
# и прогон основных сценариев. Запуск: bash asan_check.sh (из каталога lab3)
set -u
SRC_DIR="$(cd "$(dirname "$0")" && pwd)"
WORK=/tmp/robots_asan
rm -rf "$WORK" && mkdir -p "$WORK"
cp -r "$SRC_DIR/src" "$SRC_DIR/levels.txt" "$SRC_DIR/controls.txt" "$SRC_DIR/style.txt" "$WORK/"
cd "$WORK"
g++ -std=c++17 -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined \
	-fno-sanitize-recover=all -D_GLIBCXX_ASSERTIONS -Wall -Wextra -Isrc \
	-o robots src/*.cpp || exit 1
export ASAN_OPTIONS=detect_leaks=1:halt_on_error=1
export UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1

failed=0
run() {
	local name="$1"
	local input="$2"
	printf '%b' "$input" | ./robots > "out_$name.txt" 2> "err_$name.txt"
	local code=$?
	if [ $code -ne 0 ] || grep -q "ERROR: \|runtime error" "err_$name.txt"; then
		echo "FAIL $name (код $code)"
		head -30 "err_$name.txt"
		failed=1
	else
		echo "ok   $name"
	fi
}

moves=""
for i in $(seq 1 25); do moves+="d\n1\n0 0\ne\n"; done

run menu_exit "4\n"
run fixed_play_save "1\n1\n1\n1\nd\nk\nd\ns\nq\n4\n"
run load_menu "2\nd\nl\nq\n4\n"
run random_mode "1\n2\n3\n1\n${moves}q\n4\n"
run endless_mode "1\n3\n3\n2\n${moves}q\n4\n"
run medium_mode "1\n1\n2\n3\n${moves}q\n4\n"
run view_switch "1\n1\n1\n1\nv\nv\nv\nv\nq\n4\n"
run logging_menu "3\n1\n2\n3\n4\n5\n1\n1\n1\n1\nd\nq\n4\n"

# повреждённое сохранение
cp savegame.txt good.sav
sed -i 's/^progress 1 1 1 0/progress 1 1 9 0/' savegame.txt
run corrupted_save "2\n1\n1\n1\n1\nl\nq\n4\n"
echo "garbage" > savegame.txt
run garbage_save "2\n4\n"
cp good.sav savegame.txt
head -c 300 good.sav > savegame.txt
run truncated_save "2\n4\n"
rm -f savegame.txt
run missing_save "2\n4\n"

# некорректные файлы настроек
cp controls.txt c.bak
printf 'move_up w\nmove_down w\n' > controls.txt
run bad_controls "4\n"
cp c.bak controls.txt
cp style.txt s.bak
echo "player @@ bad" > style.txt
run bad_style "4\n"
cp s.bak style.txt

# переходы между уровнями и победа
cp levels.txt l.bak
{ echo level; echo "PE......"; for i in 1 2 3 4 5 6 7; do echo "........"; done; echo end;
  echo level; echo "P......."; for i in 1 2 3 4 5 6; do echo "........"; done; echo ".......E"; echo end; } > levels.txt
run level_transition "1\n1\n1\n1\n${moves}${moves}q\n4\n"
printf 'level\nPE\nend\n' > levels.txt
run bad_levels "1\n1\n1\n4\n"
cp l.bak levels.txt

# конец ввода посреди игры
run eof_in_game "1\n1\n1\n1\nd\n"

if [ $failed -eq 0 ]; then
	echo "Все сценарии прошли без ошибок памяти, утечек и неопределённого поведения"
fi
exit $failed
