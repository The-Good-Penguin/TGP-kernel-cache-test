LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI = "file://bootcache.asl"

S = "${WORKDIR}"

DEPENDS = "iasl-native"

inherit deploy


do_compile() {
    iasl ${S}/bootcache.asl
    mkdir -p ${S}/kernel/firmware/acpi
    cp ${S}/bootcache.aml ${S}/kernel/firmware/acpi/
    find kernel | cpio -o -H newc > ${S}/bootcache.cpio 
}

do_deploy() {
    install -d ${DEPLOYDIR}
    install -m 0644 ${WORKDIR}/bootcache.cpio ${DEPLOYDIR}/
}

addtask do_deploy after do_compile before do_build
