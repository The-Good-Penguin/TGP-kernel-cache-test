FILESEXTRAPATHS:prepend := "${THISDIR}/bootcache/bootcache-7.3:"

# Add all the bootcache patches
SRC_URI += " \
    file://0001-bootcache-initial-commit.patch \
    file://0002-base-bootcache-Add-bootcache-test-backend.patch \
    file://0003-base-bootcache-Add-bootcache-memory-backend.patch \
    file://0004-base-bootcache-Add-kernel-command-line-backend.patch \
    file://0005-dt-bindings-bootcache-Add-bindings-for-bootcache.patch \
    file://0006-crypto-use-bootcache-to-cache-fastest-algorithm.patch\ 
    file://0007-raid6-add-bootcache.patch \
    file://0008-base-bootcache-add-acpi-backend.patch \
"
