#!/bin/bash

export BUILDROOT_SRC_DIR=/opt/eltay-sc-sdk-2025.09-linux66-20260928

$BUILDROOT_SRC_DIR/buildroot/output/host/bin/aarch64-buildroot-linux-gnu-gcc -shared -fPIC hook.c -o hook.so -ldl

