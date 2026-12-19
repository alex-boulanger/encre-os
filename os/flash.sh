#!/bin/sh
# Writes build/encre-os.img to a microSD card. Erases the whole card.
# Usage: flash.sh disk18
set -e
DISK=$1
IMG=build/encre-os.img
ORIGINAL_SIZE=3965190144   # the original Kobo card: never write to it

stop() { echo "STOP: $1"; exit 1; }
info() { diskutil info "$DISK" | sed -n "s/^ *$1: *//p"; }

# 1. Is it the right disk?
echo "$DISK" | grep -qE '^disk[0-9]+$' || stop "give a whole disk: make flash DISK=disk18"
[ -f $IMG ] || stop "no image, run: make image"
diskutil info "$DISK" >/dev/null 2>&1 || stop "$DISK not found"
[ "$(info 'Device Location')" = External ] || stop "$DISK is inside this Mac"
[ "$(info 'Virtual')" = No ] || stop "$DISK is not a physical disk"
SIZE=$(info 'Disk Size' | sed -E 's/.*\(([0-9]+) Bytes\).*/\1/')
[ "$SIZE" != $ORIGINAL_SIZE ] || stop "this is the original Kobo card"
[ "$SIZE" -lt 70000000000 ] || stop "$DISK is too big to be our card"

diskutil list "$DISK"
printf 'Everything on %s will be erased. Type its name to confirm: ' "$DISK"
read -r answer
[ "$answer" = "$DISK" ] || stop "cancelled, nothing written"

# 2. Release the card, 3. copy the image, 4. check it.
diskutil unmountDisk "$DISK"
sudo dd if=$IMG of="/dev/r$DISK" bs=4m
# Only the first 88 MiB: the Mac may already have touched the last partition.
wanted=$(dd if=$IMG bs=1m count=88 2>/dev/null | shasum -a 256)
written=$(sudo dd if="/dev/r$DISK" bs=1m count=88 2>/dev/null | shasum -a 256)
[ "$wanted" = "$written" ] || stop "the card does not match the image"

# 5. Eject.
diskutil eject "$DISK"
echo "Done: the card is ready for the Kobo."
