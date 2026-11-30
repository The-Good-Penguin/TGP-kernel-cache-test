#!/bin/bash

pushd build/tmp/deploy/images/qemuarm64
qemu-system-aarch64 -M virt -cpu cortex-a57 -smp 4 -m 4G \
-nographic -serial mon:stdio \
-drive file=core-image-minimal-qemuarm64.rootfs.wic.qcow2,format=qcow2,if=virtio \
-drive if=pflash,format=raw,file=flash.bin,readonly=on,unit=0 \
-drive if=pflash,format=raw,file=uboot-env.bin,unit=1
popd
