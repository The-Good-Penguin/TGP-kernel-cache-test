#!/bin/bash

pushd build/tmp/deploy/images/qemux86-64
qemu-system-x86_64 -cpu Haswell-v4 -m 4G \
-nographic -serial mon:stdio \
-drive file=core-image-minimal-qemux86-64.rootfs.wic.qcow2,format=qcow2,if=virtio \
-drive if=pflash,unit=0,format=raw,readonly=on,file=/usr/share/OVMF/OVMF_CODE_4M.fd \
-drive if=pflash,unit=1,format=raw,file=OVMF_VARS_4M.fd 
popd
