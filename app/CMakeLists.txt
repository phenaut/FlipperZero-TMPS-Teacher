# CMake helper for integrating TPMS Teacher into Flipper Zero firmware
#
# This file is a minimal template. To include this app in the Flipper Zero
# firmware build, copy or reference this folder from the firmware CMake setup.
#
# Example (in firmware/apps/CMakeLists.txt):
# add_subdirectory(/path/to/FlipperZero-TMPS-Teacher-1/app tpms_teacher)
#
cmake_minimum_required(VERSION 3.13)
project(tpms_teacher C)

# Add sources for the console skeleton and the SDK wrapper.
set(APP_SOURCES
    main.c
    tpms.c
    storage.c
)

add_library(tpms_teacher STATIC ${APP_SOURCES} tpms_app.c tpms.h storage.h)
# When integrating into the Flipper firmware, link with the appropriate SDK libs
# target_link_libraries(tpms_teacher PUBLIC furi gui subghz)

# Install rules and further adjustments are left to the integrator/fork of firmware.
