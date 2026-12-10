#!/bin/sh
# Builds the project with gcov information, runs the tests and writes
# docs/coverage_report.md with the line coverage of the library sources.
# Usage: tools/coverage.sh [build_dir]
set -e

BUILD=${1:-build-coverage}
ROOT=$(pwd)

cmake -S . -B "$BUILD" -DMUSIC_ENABLE_COVERAGE=ON -DMUSIC_BUILD_GUI=OFF > /dev/null
cmake --build "$BUILD" -j > /dev/null
ctest --test-dir "$BUILD" --output-on-failure | tail -3

cd "$BUILD"
find . -name '*.gcda' | xargs gcov -q > /dev/null 2>&1 || true

ROW=$(mktemp)
for report in *.gcov; do
    source=$(awk -F'Source:' '/:Source:/ { print $2; exit }' "$report")
    case "$source" in
    "$ROOT"/src/*) ;;
    *) continue ;;
    esac
    awk -v name="${source#$ROOT/}" '
    {
        # gcov writes colored reports, escape codes would break the numbers
        gsub(/\033\[[0-9;]*[A-Za-z]/, "")
        n = split($0, field, ":")
        if (n < 2) {
            next
        }
        count = field[1]
        gsub(/[^#=*0-9]/, "", count)
        lineno = field[2]
        gsub(/[^0-9]/, "", lineno)
        if (lineno != "" && lineno > 0) {
            if (count ~ /^(#####|=====|[0-9])/) {
                total[lineno] = 1
                if (count ~ /^[0-9]/) {
                    covered[lineno] = 1
                }
            }
        }
    }
    END {
        t = 0
        h = 0
        for (line in total) {
            t++
            if (line in covered) {
                h++
            }
        }
        printf "%s;%d;%d\n", name, h, t
    }' "$report" >> "$ROW"
done

{
    echo "# Отчёт по покрытию тестами"
    echo
    echo "Сборка с \`-DMUSIC_ENABLE_COVERAGE=ON\`, тесты запущены через \`ctest\`."
    echo "Считаны только строки библиотеки \`music_core\`, попавшие в объектные файлы; код GoogleTest не входит."
    echo
    echo "| Файл | Покрыто строк | Всего строк | Покрытие |"
    echo "|---|---|---|---|"
    sort "$ROW" | awk -F';' '{ printf "| %s | %d | %d | %.1f%% |\n", $1, $2, $3, 100 * $2 / $3 }'
    awk -F';' '{ hit += $2; total += $3 } END {
        printf "\n**Итого по библиотеке: %.1f%% (%d из %d строк).**\n", 100 * hit / total, hit, total
    }' "$ROW"
} > "$ROOT/docs/coverage_report.md"

rm -f "$ROW"
tail -4 "$ROOT/docs/coverage_report.md"
