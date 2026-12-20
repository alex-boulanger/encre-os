# encre-os

A minimal Linux system that turns an old Kobo e-reader into a generative art
frame. It draws, sets an alarm, sleeps, and wakes up to draw again. Fully offline.

This is a learning project: the goal is to understand how an OS and a kernel
work, from the bootloader to the application.

> **Status: work in progress.** encre-os boots on the device, with our own kernel,
> and shows a test image. The real artworks and the settings screen come next.

## Hardware

Kobo Aura Edition 2, model N236, **first version** (i.MX6 SoloLite). Nothing else
is supported.

## How it works

```
U-Boot -> Linux 3.0.35 -> init -> encre
```

| Path         | Role                                             |
| ------------ | ------------------------------------------------ |
| `src/`       | `encre`, the application: artwork, screen, sleep |
| `os/`        | our system: `init`, root filesystem, card image  |
| `kernel/`    | builds the kernel from the Quill OS sources      |
| `toolchain/` | ARM compiler, in Docker                          |
| `PRD.md`     | what we are building                             |
| `NOTES.md`   | what I learned along the way (in French)         |

## Requirements

- macOS and Docker
- A microSD card, 8 to 32 GB
- A full backup of **your own** original card, at
  `~/kobo-backup/kobo-original.img`

The backup provides the bootloader and the data specific to your device. Keep the
original card safe: it is the way back to a normal e-reader.

## Usage

```sh
make preview             # draw every artwork on the Mac: build/artworks/*.png
make preview SEED=42     # same, with another seed
make preview ART=tension # only the artwork you choose
make gallery             # every artwork with 5 seeds each: build/gallery.png
make image               # build the system and the card image
make flash DISK=diskN    # write it to the card (erases everything on it)
```

Run `make kernel` once before the first image: it compiles our own kernel, which
takes a while.

## Do not share

`build/encre-os.img` and the backup contain your serial number and Kobo's
proprietary files. Git ignores them: keep it that way.

## Credits

[Quill OS](https://github.com/Quill-OS/kernel) (kernel sources),
[FBInk](https://github.com/NiLuJe/FBInk) (e-ink refresh),
[KOReader](https://github.com/koreader/koreader) (sleep method).
