#!/bin/sh
# Assembles the encre-os root filesystem into build/rootfs.tar.
set -e
ROOT=/tmp/rootfs

# 1. Directories. dev, proc and sys stay empty: the kernel fills them.
mkdir -p $ROOT/bin $ROOT/sbin $ROOT/dev $ROOT/proc $ROOT/sys $ROOT/tmp $ROOT/data $ROOT/etc

# 2. BusyBox: a single binary, with one link per command (ls, cat, mount...).
cp /bin/busybox.static $ROOT/bin/busybox
for command in $(/bin/busybox.static --list); do
    [ "$command" = busybox ] || ln -s busybox $ROOT/bin/$command
done

# 3. Our init and our application.
cp os/init $ROOT/sbin/init
cp build/encre $ROOT/bin/encre
cp os/mdev.conf $ROOT/etc/mdev.conf
cp os/reboot $ROOT/sbin/reboot
cp os/poweroff $ROOT/sbin/poweroff
chmod 755 $ROOT/sbin/init $ROOT/sbin/reboot $ROOT/sbin/poweroff $ROOT/bin/encre

tar -C $ROOT -cf build/rootfs.tar .
du -sh $ROOT
