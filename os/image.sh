#!/bin/sh
# Builds the microSD image: build/encre-os.img.
# Needs a backup of the owner's original card, for its hidden area: bootloader,
# screen data and device configuration. The result is personal: do not share it.
# Usage: image.sh <backup.img> [kernel uImage]
set -e
BACKUP=$1 KERNEL=$2
IMG=build/encre-os.img
ROOT=/tmp/rootfs
START=49152        # first sector of partition 1, same as the original card
SIZE=131072        # 64 MiB per partition, in 512-byte sectors

mkdir -p $ROOT && tar -C $ROOT -xf build/rootfs.tar
mknod -m 600 $ROOT/dev/console c 5 1   # the kernel opens it before init runs
mknod -m 666 $ROOT/dev/null c 1 3

# Partition 1: our system. Only ext4 features that Linux 3.0.35 understands.
rm -f /tmp/p1 /tmp/p2 $IMG
truncate -s $((SIZE * 512)) /tmp/p1 /tmp/p2
mke2fs -q -t ext4 -I 128 -L encre-os -d $ROOT \
    -O none,has_journal,ext_attr,resize_inode,dir_index,filetype,extent,sparse_super,large_file /tmp/p1
# Partition 2: readable from any computer.
mkfs.vfat -n ENCRE /tmp/p2 >/dev/null

# Hidden area, then our partition table, then the partitions.
dd if="$BACKUP" of=$IMG bs=1M count=24 2>/dev/null
if [ -n "$KERNEL" ]; then
    [ -f "$KERNEL" ] || { echo "no kernel, run: make kernel"; exit 1; }
    [ "$(wc -c < "$KERNEL")" -lt 8388608 ] || { echo "kernel too big"; exit 1; }
    dd if="$KERNEL" of=$IMG bs=1M seek=1 conv=notrunc 2>/dev/null
fi
truncate -s $(((START + 2 * SIZE) * 512)) $IMG
printf 'label: dos\nstart=%s,size=%s,type=83\nstart=%s,size=%s,type=c\n' \
    $START $SIZE $((START + SIZE)) $SIZE | sfdisk -q --wipe never $IMG
dd if=/tmp/p1 of=$IMG bs=512 seek=$START conv=notrunc 2>/dev/null
dd if=/tmp/p2 of=$IMG bs=512 seek=$((START + SIZE)) conv=notrunc 2>/dev/null

e2fsck -fn /tmp/p1 && fsck.vfat -n /tmp/p2
sfdisk -l $IMG
