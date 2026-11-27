#!/bin/bash

export BUILDROOT_SRC_DIR=/opt/eltay-sc-sdk-2025.09-linux66-20260928

$BUILDROOT_SRC_DIR/buildroot/output/host/opt/toolchain-elcore50/bin/elcore-elvis-elf-objdump --syms build/CMakeFiles/dspmem.dir/dspmem.c.obj
$BUILDROOT_SRC_DIR/buildroot/output/host/opt/toolchain-elcore50/bin/elcore-elvis-elf-objdump -h build/CMakeFiles/dspmem.dir/dspmem.c.obj
