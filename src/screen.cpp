#include "screen.h"

#include <fcntl.h>
#include <linux/fb.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <cstdint>
#include <cstdio>

// Contract with the e-ink driver (EPDC) of Kobo's 3.0.35 kernel.
// Field order and sizes must match the kernel's exactly.
// Reference: FBInk, eink/mxcfb-kobo.h (mxcfb_update_data_v1_ntx).
struct Rect { uint32_t top, left, width, height; };

struct AltBuffer { void* virt_addr; uint32_t phys_addr, width, height; Rect region; };

struct Update {
    Rect region;
    uint32_t waveform_mode, update_mode, update_marker;
    int temp;
    unsigned int flags;
    AltBuffer alt_buffer;
};

static_assert(sizeof(Update) == 68, "must be compiled for 32-bit ARM");

#define SEND_UPDATE _IOW('F', 0x2E, Update)
#define WAIT_FOR_UPDATE _IOW('F', 0x2F, uint32_t)

static const uint32_t WAVEFORM_GC16 = 2;         // 16 gray levels, best quality
static const uint32_t UPDATE_FULL = 1;           // full flash, clears ghosting
static const int TEMP_USE_AMBIENT = 0x1000;      // the driver reads the temperature itself

// Nickel normally does this. On our own system the screen starts in another mode.
static void set_mode(int fd, fb_var_screeninfo& var) {
    for (uint32_t rotate : {3u, 1u}) {  // some Kobo kernels swap the two portrait modes
        var.bits_per_pixel = 32;
        var.grayscale = 0;
        var.rotate = rotate;
        if (ioctl(fd, FBIOPUT_VSCREENINFO, &var) < 0) perror("FBIOPUT_VSCREENINFO");
        ioctl(fd, FBIOGET_VSCREENINFO, &var);
        printf("asked rotation %u, got %u\n", rotate, var.rotate);
        if (var.rotate == 3) return;
    }
}

static bool fail(const char* step, int fd) {
    perror(step);
    if (fd >= 0) close(fd);
    return false;
}

bool screen_show(const Canvas& canvas) {
    int fd = open("/dev/fb0", O_RDWR | O_CLOEXEC);
    if (fd < 0) return fail("open /dev/fb0", fd);

    // 1. Ask the kernel for the shape of the screen.
    fb_var_screeninfo var{};
    fb_fix_screeninfo fix{};
    if (ioctl(fd, FBIOGET_VSCREENINFO, &var) < 0) return fail("VSCREENINFO", fd);
    if (var.bits_per_pixel != 32 || var.rotate != 3) set_mode(fd, var);
    if (ioctl(fd, FBIOGET_FSCREENINFO, &fix) < 0) return fail("FSCREENINFO", fd);
    printf("screen %ux%u, %u bits, %u bytes per line, yoffset %u, rotation %u\n",
           var.xres, var.yres, var.bits_per_pixel, fix.line_length, var.yoffset, var.rotate);
    if (var.bits_per_pixel != 32 || int(var.xres) != canvas.width || int(var.yres) != canvas.height) {
        fprintf(stderr, "unexpected screen format, drawing nothing\n");
        close(fd);
        return false;
    }

    // 2. View the screen memory as a plain array, and copy the canvas into it.
    void* map = mmap(nullptr, fix.smem_len, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) return fail("mmap", fd);
    uint8_t* screen = static_cast<uint8_t*>(map) + var.yoffset * fix.line_length;
    for (int y = 0; y < canvas.height; y++) {
        uint32_t* row = reinterpret_cast<uint32_t*>(screen + y * fix.line_length);
        for (int x = 0; x < canvas.width; x++) {
            uint32_t g = canvas.pixels[y * canvas.width + x];
            row[x] = 0xFF000000u | g << 16 | g << 8 | g;
        }
    }
    munmap(map, fix.smem_len);

    // 3. Request the physical ink refresh, then wait for it to finish.
    Update update{};
    update.region = {0, 0, var.xres, var.yres};
    update.waveform_mode = WAVEFORM_GC16;
    update.update_mode = UPDATE_FULL;
    update.update_marker = uint32_t(getpid());
    update.temp = TEMP_USE_AMBIENT;
    if (ioctl(fd, SEND_UPDATE, &update) < 0) return fail("SEND_UPDATE", fd);
    if (ioctl(fd, WAIT_FOR_UPDATE, &update.update_marker) < 0) return fail("WAIT_FOR_UPDATE", fd);

    close(fd);
    printf("display done\n");
    return true;
}
