# encre-os. 
# Usual path: make flash DISK=disk18 (rebuilds everything first)

TOOLCHAIN := encre-toolchain
FLAGS := -std=c++17 -O2 -Wall -Wextra -Ibuild -isystem third_party
BACKUP := $(HOME)/kobo-backup/kobo-original.img
# Our kernel, from make kernel. Set KERNEL= (empty) to fall back to the one in the backup.
KERNEL := build/uImage
ARM_RUN := docker run --rm --platform linux/arm/v7 -v "$(CURDIR)":/work -w /work

# --- The artwork, on the Mac

# Draw every artwork to build/artworks/, and the settings screen to build/settings.png.
# The seed is today by default. Try others: make preview SEED=42
# Only one artwork: make preview ART=tension SEED=42
SEED := $(shell date +%Y%m%d00)
preview: font
	clang++ $(FLAGS) src/preview.cpp src/text.cpp -o build/preview
	rm -rf build/artworks && mkdir -p build/artworks
	build/preview build $(SEED) $(ART)
	sips -s format png build/artworks/*.pgm --out build/artworks
	rm build/artworks/*.pgm
	sips -s format png build/settings.pgm --out build/settings.png

# Every artwork with 5 seeds each, side by side: build/gallery.png
gallery: font
	clang++ $(FLAGS) src/preview.cpp src/text.cpp -o build/preview
	build/preview build $(SEED) gallery
	sips -s format png build/gallery.pgm --out build/gallery.png

# Turn the fonts into C++ code, so that they end up inside the binary
font:
	mkdir -p build
	cd assets && (xxd -i font.ttf; xxd -i typewriter.ttf) | sed 's/^unsigned/static const unsigned/' > ../build/font.h

# --- The system

# Compile the encre application for the Kobo
app: font
	docker build --platform linux/arm/v7 -t $(TOOLCHAIN) toolchain
	$(ARM_RUN) $(TOOLCHAIN) g++ $(FLAGS) -static -s \
		src/main.cpp src/screen.cpp src/power.cpp src/device.cpp src/text.cpp -o build/encre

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

# Build the microSD image
image: os
	$(ARM_RUN) -v "$(BACKUP)":/backup.img:ro $(TOOLCHAIN) sh os/image.sh /backup.img $(KERNEL)

# Write the image to a card, erasing it: make flash DISK=disk18
flash: image
	@sh os/flash.sh $(DISK)

.PHONY: preview gallery font app os os-shell kernel image flash
