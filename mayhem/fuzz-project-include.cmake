# Injected with -DCMAKE_PROJECT_Launcher_INCLUDE=<this file> by mayhem/build.sh, so the fuzz targets are
# added without editing upstream's CMakeLists. Launcher_logic is defined later (launcher/), so the target
# definitions are deferred to the end of the top-level directory.
if(DEFINED LAUNCHER_FUZZ_ENGINE)
    set(LAUNCHER_FUZZ_TARGETS_FILE "${CMAKE_CURRENT_LIST_DIR}/fuzz-targets.cmake")
    cmake_language(DEFER DIRECTORY ${CMAKE_SOURCE_DIR} CALL include "${LAUNCHER_FUZZ_TARGETS_FILE}")
endif()
