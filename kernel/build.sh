#!/bin/sh
# Builds the N236 kernel for encre-os. Result: build/uImage.
set -e
export PATH=/src/toolchain/arm-nickel-linux-gnueabihf/bin:$PATH
OUT=/src/out
cd /src/kernel/linux-3.0.35-n236
mkdir -p $OUT

# Start from Quill's config, then make it ours.
sed -E \
    -e 's|^CONFIG_LOCALVERSION=.*|CONFIG_LOCALVERSION="-encrier"|' \
    -e 's|^CONFIG_INITRAMFS_SOURCE=.*|CONFIG_INITRAMFS_SOURCE=""|' \
    -e 's|^CONFIG_CMDLINE_FORCE=y|# CONFIG_CMDLINE_FORCE is not set|' \
    -e 's|^# CONFIG_CMDLINE_FROM_BOOTLOADER is not set|CONFIG_CMDLINE_FROM_BOOTLOADER=y|' \
    /src/kernel/config/config-n236 > $OUT/.config
# 1. Our name. 2. No embedded Quill system: the root filesystem is on the card.
# 3. Trust U-Boot's parameters: it knows where it loaded the screen data.

run() { make ARCH=arm CROSS_COMPILE=arm-nickel-linux-gnueabihf- O=$OUT "$@"; }
yes "" | run oldconfig > $OUT/oldconfig.log
run -j"$(nproc)" uImage
cp $OUT/arch/arm/boot/uImage /build/uImage
mkimage -l /build/uImage
