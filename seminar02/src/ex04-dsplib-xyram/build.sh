#!/bin/bash

export BUILDROOT_SRC_DIR=/opt/eltay-sc-sdk-2025.09-linux66-20260928

export ELCORE50_LIBRARIES_CMAKE_PATH=$BUILDROOT_SRC_DIR/buildroot/output/host/aarch64-buildroot-linux-gnu/sysroot/usr/share/elcore50/libraries/lib/cmake

cmake -B build \
   -DCMAKE_TOOLCHAIN_FILE=$BUILDROOT_SRC_DIR/buildroot/output/host/opt/toolchain-elcore50/share/cmake/elcore50-toolchain.cmake \
   -DElcoreRuntime_DIR=$BUILDROOT_SRC_DIR/buildroot/output/host/aarch64-buildroot-linux-gnu/sysroot/usr/lib/cmake/ElcoreRuntime \
   -Delcore50-dsplib_DIR=$ELCORE50_LIBRARIES_CMAKE_PATH/elcore50-dsplib

cmake --build build
