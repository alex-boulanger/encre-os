# PRD — Daily Art OS

## Overview

Repurpose an old Kobo e-reader into a standalone generative art
frame running encre-os: our own minimal Linux system, without Nickel.

The main goal is to learn how an embedded OS is built, from the init
process up to the application. The art frame is the reason it exists.

The device generates and displays one unique artwork every day,
entirely offline, with minimal power consumption.

## Target Hardware

- Device: Kobo Aura Edition 2 (N236, V1)
- CPU: NXP i.MX6 SoloLite, ARM Cortex-A9, 1 GHz
- RAM: 256 MB
- Display: 758 × 1024 monochrome E-Ink
- Storage: Removable internal microSD
- Original kernel: Linux 3.0.35+
- Original firmware: 4.28.18220

## Core Requirements

- Generate one unique procedural artwork per period: hour, day (default)
  or week.
- Perform all computations locally on the device.
- Use the date as a deterministic random seed.
- Display the artwork in fullscreen.
- Optionally display a small, discreet date in the bottom-right corner.
- Automatically wake up once a day using the hardware RTC.
- Enter low-power suspend after refreshing the display.
- Operate without Wi-Fi, internet access, or external services.
- Resume normal operation automatically after a reboot.

## Technical Architecture

- Language: C++.
- Kernel: Linux 3.0.35 for the N236, built from the Quill OS sources.
- Bootloader: U-Boot, Kobo's at first.
- Root filesystem: ours, built by hand, then reproducibly by a script.
- Userspace: BusyBox, our own init, and the encre application.
- Build: static ARM binaries (musl), compiled in Docker.
- Display: Linux framebuffer and EPDC, using FBInk if necessary.
- Scheduling: Hardware RTC alarms instead of cron.
- Prefer a read-only root filesystem.

No Nickel, NickelMenu, Qt, systemd, or unnecessary services.
NickelMenu is only a development tool to test encre on the stock system.

### Distribution

- Installed on a second microSD card: the original card stays untouched
  and is the way back to a normal e-reader.
- Must not contain Kobo proprietary files or device-specific data
  (serial number, account). How to provide the bootloader, kernel and
  device configuration is still an open question.

## Settings Screen

A single touch screen, shown when encre-os starts:

- Date: on or off.
- Refresh: hour, day or week.
- "Encre" button: starts the artwork with these settings.
- Battery level and charging status.

Settings are saved on the card. If the device reboots by itself while the
artwork is running, it goes straight back to the artwork.

Power button: a short press on the artwork returns to this screen, a long
press turns the device off.

## Debugging

- A shell on the device from the computer, over the USB cable.

## Power Management

The device should follow this daily lifecycle:

1. Wake up from suspend using an RTC alarm.
2. Check the current date.
3. Generate the artwork if the date has changed.
4. Perform a full E-Ink refresh.
5. Schedule the next daily RTC alarm.
6. Return to low-power suspend.

RTC wakeup reliability must be validated on the actual hardware
before implementing the complete system.

Cold boot from full shutdown is optional; suspend-to-RAM is
sufficient if power consumption is acceptably low.

## Artistic Direction

- Monochrome, minimalist, and algorithmic.
- Strong contrast suitable for E-Ink.
- Geometric compositions, flow fields, organic patterns,
  fractals, and other procedural techniques.
- No visible interface while the artwork is shown.
- The date should resemble an artist's signature rather than
  a calendar widget.

The final object should feel like a perpetual generative art
calendar rather than an electronic device.

## Development Milestones

1. Back up the original microSD card.
2. Validate framebuffer, E-Ink refresh, RTC, and suspend support.
3. Run the full sleep/draw cycle with Nickel stopped, launched by hand.
4. Build a minimal root filesystem and try it on the Mac.
5. Boot it on the Kobo, from a second microSD card.
6. Replace what Nickel provided: USB access, charging, power button.
7. Measure power consumption overnight.
8. Implement the C++ artwork generator, one artwork per day.
9. Package a reproducible, installable release.
10. Integrate the device into a physical picture frame.

## Acceptance Criteria

- Boots directly into encre-os.
- Displays a new artwork every day without user intervention.
- Operates entirely offline.
- Successfully wakes from suspend for consecutive daily cycles.
- Does not regenerate the artwork unnecessarily after a reboot.
- Retains the displayed artwork while suspended.
- Provides documented, reproducible build and install instructions.

## Non-Goals

- Ebook reading.
- AI-generated imagery.
- Cloud integration.
- Networking.
- Any interface beyond the single settings screen.
- Support for devices other than the target Kobo model initially.

## Development Philosophy

Keep the system as small, understandable, and independent as possible.
Prioritize reliability, energy efficiency, and simplicity over features.
Preserve the original microSD card as a recovery mechanism.
