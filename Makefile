# encre-os. 
# Usual path: make flash DISK=disk18 (rebuilds everything first)

TOOLCHAIN := encre-toolchain
FLAGS := -std=c++17 -O2 -Wall -Wextra
BACKUP := $(HOME)/kobo-backup/kobo-original.img
ARM_RUN := docker run --rm --platform linux/arm/v7 -v "$(CURDIR)":/work -w /work

# --- The artwork, on the Mac

# Draw the artwork to build/preview.png
preview:
	mkdir -p build
	clang++ $(FLAGS) src/preview.cpp -o build/preview
	build/preview build/preview.pgm
	sips -s format png build/preview.pgm --out build/preview.png

# --- The system

# Compile the encre application for the Kobo
app:
	mkdir -p build
	docker build --platform linux/arm/v7 -t $(TOOLCHAIN) toolchain
	$(ARM_RUN) $(TOOLCHAIN) g++ $(FLAGS) -static -s \
		src/main.cpp src/screen.cpp src/power.cpp src/kobo.cpp -o build/encre

# Assemble our root filesystem: init, BusyBox and encre
os: app
	$(ARM_RUN) $(TOOLCHAIN) sh os/build.sh

# Enter encre-os on the Mac (with Docker's kernel, not the Kobo's)
os-shell:
	docker import --platform linux/arm/v7 build/rootfs.tar encre-os
	docker run --rm -it --platform linux/arm/v7 encre-os /bin/sh

# Compile the kernel (slow the first time)
kernel:
	mkdir -p build
	docker build --platform linux/amd64 -t encre-kernel-builder kernel
	docker run --rm --platform linux/amd64 -v encre-kernel:/src -v "$(CURDIR)/kernel":/scripts:ro \
		-v "$(CURDIR)/build":/build encre-kernel-builder sh -ec 'sh /scripts/fetch.sh; sh /scripts/build.sh'

# --- The card

# Build the microSD image. KERNEL=build/uImage uses our kernel instead of Kobo's
image: os
	$(ARM_RUN) -v "$(BACKUP)":/backup.img:ro $(TOOLCHAIN) sh os/image.sh /backup.img $(KERNEL)

# Write the image to a card, erasing it: make flash DISK=disk18
flash: image
	@sh os/flash.sh $(DISK)

.PHONY: preview app os os-shell kernel image flash
