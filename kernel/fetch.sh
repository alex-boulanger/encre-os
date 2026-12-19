#!/bin/sh
# Downloads only the N236 kernel, its config and its compiler from Quill OS.
# Runs in a Docker volume: Linux has file names that differ only by case,
# which the Mac's disk does not support.
set -e
COMMIT=bca5ba1b3186411321eae5f784ab8e61d7e94c9b
cd /src
[ -d .git ] || git init -q .
git remote get-url origin >/dev/null 2>&1 || git remote add origin https://github.com/Quill-OS/kernel.git
git sparse-checkout set --no-cone \
    /kernel/linux-3.0.35-n236/ /kernel/config/config-n236 /toolchain/arm-nickel-linux-gnueabihf/
git fetch -q --depth 1 --filter=blob:none origin $COMMIT
git checkout -q $COMMIT
git status --short | head
du -sh kernel/linux-3.0.35-n236 toolchain/arm-nickel-linux-gnueabihf
