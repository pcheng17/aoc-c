run YEAR DAY:
    watchexec -c -r -w ./src -e c,h "cmake -S . -B build > /dev/null && cmake --build build && ./build/aoc {{YEAR}} {{DAY}}"

run-all:
    watchexec -c -r -w ./src -e c,h "cmake -S . -B build > /dev/null && cmake --build build && ./build/aoc"
