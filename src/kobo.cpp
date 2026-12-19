#include "kobo.h"

#include <fcntl.h>
#include <poll.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>

static bool nickel_runs() { return system("pkill -0 nickel") == 0; }

bool stop_nickel() {
    // List taken from KOReader's method, limited to what exists on this model.
    system("killall -q -TERM nickel hindenburg sickel fickel");
    for (int i = 0; i < 16 && nickel_runs(); i++) usleep(250000);
    if (nickel_runs()) {
        system("killall -q -KILL nickel");
        sleep(1);
    }
    // With no reader left, this pipe would block system scripts writing to it.
    unlink("/tmp/nickel-hardware-status");
    return !nickel_runs();
}

bool light_off() {
    const int FRONT_LIGHT_SET = 241;  // Kobo driver command, 0 = off
    int fd = open("/dev/ntx_io", O_RDWR | O_CLOEXEC);
    bool ok = fd >= 0 && ioctl(fd, FRONT_LIGHT_SET, 0) >= 0;
    if (!ok) perror("front light");
    if (fd >= 0) close(fd);
    return ok;
}

// A key event, as sent by a 32-bit ARM kernel.
struct InputEvent { uint32_t sec, usec; uint16_t type, code; int32_t value; };
static_assert(sizeof(InputEvent) == 16, "kernel format");

static int button_fd = -1;

bool button_open() {
    button_fd = open("/dev/input/event0", O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (button_fd < 0) perror("power button");
    return button_fd >= 0;
}

static long monotonic() {
    timespec t{};
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec;
}

bool button_wait(int seconds) {
    const int KEY = 1, POWER = 116;
    long end = monotonic() + seconds;
    while (true) {
        InputEvent event;
        while (read(button_fd, &event, sizeof event) == ssize_t(sizeof event))
            if (event.type == KEY && event.code == POWER && event.value == 1) return true;
        long left = end - monotonic();
        if (left <= 0) return false;
        pollfd p{button_fd, POLLIN, 0};
        if (poll(&p, 1, int(left * 1000)) < 0 || (p.revents & (POLLERR | POLLHUP | POLLNVAL))) sleep(1);
    }
}

void reboot_to_nickel() {
    printf("rebooting\n");
    sync();
    execl("/sbin/reboot", "reboot", (char*)nullptr);
    perror("reboot");
}
