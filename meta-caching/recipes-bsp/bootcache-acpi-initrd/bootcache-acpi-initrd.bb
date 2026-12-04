LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI = "\
    file://bootcache.asl \
    file://bootcache_packed.bin \
    file://build_table.c \    
"

S = "${WORKDIR}"

DEPENDS = "iasl-native"

inherit deploy


do_compile() {
    # iasl ${S}/bootcache.asl
    
    ${BUILD_CC} -I${STAGING_KERNEL_DIR}/include ${S}/build_table.c -o ${S}/build_table
    chmod +x ${S}/build_table 
    ${S}/build_table ${S}/bootcache_packed.bin ${S}/bootcache.aml
    
    mkdir -p ${S}/kernel/firmware/acpi
    cp ${S}/bootcache.aml ${S}/kernel/firmware/acpi/
    find kernel | cpio -o -H newc > ${S}/bootcache.cpio 
}

do_deploy() {
    install -d ${DEPLOYDIR}
    install -m 0644 ${WORKDIR}/bootcache.cpio ${DEPLOYDIR}/
}

addtask do_deploy after do_compile before do_build
