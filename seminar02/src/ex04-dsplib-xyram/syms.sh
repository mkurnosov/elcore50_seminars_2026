#!/bin/bash

export BUILDROOT_SRC_DIR=/opt/eltay-sc-sdk-2025.09-linux66-20260928

$BUILDROOT_SRC_DIR/buildroot/output/host/opt/toolchain-elcore50/bin/elcore-elvis-elf-objdump --syms build/dsplib_add_fl

#$BUILDROOT_SRC_DIR/buildroot/output/host/opt/toolchain-elcore50/bin/elcore-elvis-elf-objdump -h build/dspmem

#$BUILDROOT_SRC_DIR/buildroot/output/host/opt/toolchain-elcore50/bin/elcore-elvis-elf-nm build/dspmem

