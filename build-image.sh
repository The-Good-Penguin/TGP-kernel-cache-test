#!/bin/bash 
pushd build/tmp/deploy/images/qemuarm64
#
# Work is assumed to be performed in "build/tmp/deploy/images/qemuarm64"
#
# Build 2 "flash" binaries
dd if=/dev/zero of=flash.bin bs=1M count=64
dd if=/dev/zero of=uboot-env.bin bs=1M count=64
# Copy uboot binary into the flash.bin
dd if=u-boot.bin of=flash.bin conv=notrunc
popd
