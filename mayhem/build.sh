#!/usr/bin/env bash
# mayhem/build.sh — build Launcher's fuzz harnesses (sanitized) and upstream's QtTest suite (normal flags).
set -euo pipefail

[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH

: "${SANITIZER_FLAGS=-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer}"
: "${DEBUG_FLAGS:=-g -gdwarf-3}"
: "${CC:=clang}" ; : "${CXX:=clang++}" ; : "${LIB_FUZZING_ENGINE:=-fsanitize=fuzzer}"
: "${MAYHEM_JOBS:=$(nproc)}"
: "${COVERAGE_FLAGS=}"
export SANITIZER_FLAGS DEBUG_FLAGS CC CXX LIB_FUZZING_ENGINE MAYHEM_JOBS COVERAGE_FLAGS
export LC_ALL=C.UTF-8

cd "$SRC"

HARNESSES=(fuzz_version fuzz_packwiz fuzz_logparser fuzz_inifile fuzz_gzip fuzz_meta_json
           fuzz_version_format fuzz_modrinth_index fuzz_flame_index fuzz_auth_parsers
           fuzz_mod_jar fuzz_datapack fuzz_world fuzz_resource_zip fuzz_misc_strings
           fuzz_modpack_manifests fuzz_mcclient)

# 1) Sanitized build of Launcher_logic (the whole launcher core) + the harnesses. Upstream's tests and GUI
#    executable are not built here; only the fuzz targets and what they link.
mkdir -p build/fuzz build/bin
$CC  $SANITIZER_FLAGS $DEBUG_FLAGS -c "$STANDALONE_FUZZ_MAIN" -o build/fuzz/standalone_main.o
$CXX $SANITIZER_FLAGS $DEBUG_FLAGS -c mayhem/lsan_off.cc -o build/fuzz/lsan_off.o
FUZZ_FLAGS="-O1 $SANITIZER_FLAGS $DEBUG_FLAGS -fsanitize=fuzzer-no-link"
HLIST=$(IFS=';'; echo "${HARNESSES[*]}")
cmake -S . -B build/fuzz -G Ninja \
    -DCMAKE_BUILD_TYPE=None \
    -DENABLE_LTO=OFF \
    -DBUILD_TESTING=OFF \
    -DCMAKE_C_FLAGS="$FUZZ_FLAGS" \
    -DCMAKE_CXX_FLAGS="$FUZZ_FLAGS" \
    -DCMAKE_EXE_LINKER_FLAGS="$SANITIZER_FLAGS" \
    -DCMAKE_PROJECT_Launcher_INCLUDE="$SRC/mayhem/fuzz-project-include.cmake" \
    -DLAUNCHER_FUZZ_HARNESSES="$HLIST" \
    -DLAUNCHER_FUZZ_ENGINE="$LIB_FUZZING_ENGINE" \
    -DLAUNCHER_STANDALONE_MAIN_OBJ="$SRC/build/fuzz/standalone_main.o" \
    -DLAUNCHER_LSAN_OFF_OBJ="$SRC/build/fuzz/lsan_off.o"
targets=()
for h in "${HARNESSES[@]}"; do targets+=("$h" "$h-standalone"); done
cmake --build build/fuzz -j"$MAYHEM_JOBS" --target "${targets[@]}"
for h in "${HARNESSES[@]}"; do
    cp -f "build/fuzz/$h" "build/fuzz/$h-standalone" build/bin/
done

# 2) Upstream's own QtTest suite with the project's normal flags; mayhem/test.sh runs it via ctest.
cmake -S . -B build/test -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DENABLE_LTO=OFF \
    -DBUILD_TESTING=ON \
    -DCMAKE_C_FLAGS="$COVERAGE_FLAGS" \
    -DCMAKE_CXX_FLAGS="$COVERAGE_FLAGS" \
    -DCMAKE_EXE_LINKER_FLAGS="$COVERAGE_FLAGS"
TESTS=($(grep -o 'TEST_NAME [A-Za-z0-9_]*' tests/CMakeLists.txt | awk '{print $2}'))
cmake --build build/test -j"$MAYHEM_JOBS" --target "${TESTS[@]}"
