#include "device.h"

#include <fcntl.h>
#include <poll.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include "canvas.h"

// Sends a command to the driver that controls the lights.
static bool ntx_command(const char* name, int command, int value) {
    int fd = open("/dev/ntx_io", O_RDWR | O_CLOEXEC);
    bool ok = fd >= 0 && ioctl(fd, command, value) >= 0;
    if (!ok) perror(name);
    if (fd >= 0) close(fd);
    return ok;
}

bool light_off() { return ntx_command("front light", 241, 0); }  // 0 = off

// The kernel blinks the status light from boot, until a program tells it to stop.
bool blink_off() { return ntx_command("status light", 127, 0); }
bool blink_twice() { return ntx_command("status light", 127, 2); }

// An input event, as sent by a 32-bit ARM kernel.
struct InputEvent { uint32_t sec, usec; uint16_t type, code; int32_t value; };
static_assert(sizeof(InputEvent) == 16, "kernel format");

// Event types and codes, from linux/input.h.
static const int EV_SYN = 0, EV_KEY = 1, EV_ABS = 3;
static const int KEY_POWER = 116, BTN_TOUCH = 330, ABS_X = 0, ABS_Y = 1;

static int button_fd = -1;
static int touch_fd = -1;

static int open_input(const char* path) {
    int fd = open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) perror(path);
    return fd;
}

bool button_open() { return (button_fd = open_input("/dev/input/event0")) >= 0; }
bool touch_open() { return (touch_fd = open_input("/dev/input/event1")) >= 0; }

static bool next_event(int fd, InputEvent& event) {
    return fd >= 0 && read(fd, &event, sizeof event) == ssize_t(sizeof event);
}

static long monotonic_ms() {
    timespec t{};
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000L + t.tv_nsec / 1000000;
}

// Sleeps until one of the files has something to read, or the time is up.
static void wait_for_data(bool touch, long ms) {
    pollfd files[] = {{button_fd, POLLIN, 0}, {touch_fd, POLLIN, 0}};
    int count = touch && touch_fd >= 0 ? 2 : 1;
    if (poll(files, count, int(ms)) < 0) sleep(1);
    for (int i = 0; i < count; i++)
        if (files[i].revents & (POLLERR | POLLHUP | POLLNVAL)) sleep(1);  // never spin on a broken file
}

bool button_waiting(int seconds) {
    pollfd button{button_fd, POLLIN, 0};
    return poll(&button, 1, seconds * 1000) > 0 && (button.revents & POLLIN);
}

// Looks for the next key event of the power button: 1 = pressed, 0 = released.
static bool read_button(int value) {
    InputEvent event;
    while (next_event(button_fd, event))
        if (event.type == EV_KEY && event.code == KEY_POWER && event.value == value) return true;
    return false;
}

// Looks for a finger landing on the screen.
static bool read_tap(Input& tap) {
    // Kept between calls: the kernel does not repeat a coordinate that did not change.
    static int raw_x = 0, raw_y = 0;
    static bool landed = false;
    InputEvent event;
    while (next_event(touch_fd, event)) {
        if (event.type == EV_ABS && event.code == ABS_X) raw_x = event.value;
        if (event.type == EV_ABS && event.code == ABS_Y) raw_y = event.value;
        if (event.type == EV_KEY && event.code == BTN_TOUCH) landed = event.value == 1;
        // SYN: the description of the event is complete.
        if (event.type == EV_SYN && event.code == 0 && landed) {
            landed = false;
            // The panel is mounted sideways: swap the axes, then mirror x.
            tap = {Input::Tap, SCREEN_WIDTH - 1 - raw_y, raw_x};
            printf("tap: raw %d,%d -> screen %d,%d\n", raw_x, raw_y, tap.x, tap.y);
            return true;
        }
    }
    return false;
}

void touch_forget() {
    Input ignored;
    while (read_tap(ignored)) {}
}

// The button is down: still down after 1.5 s means a long press.
static Input::Kind press_length() {
    long end = monotonic_ms() + 1500;
    while (true) {
        if (read_button(0)) return Input::ShortPress;
        long left = end - monotonic_ms();
        if (left <= 0) return Input::LongPress;
        wait_for_data(false, left);
    }
}

Input input_wait(int seconds, bool touch) {
    long end = monotonic_ms() + seconds * 1000L;
    while (true) {
        Input input;
        if (read_button(1)) {
            blink_twice();  // right away: the e-ink screen takes a moment to react
            input.kind = press_length();
            printf("button: %s press\n", input.kind == Input::LongPress ? "long" : "short");
            return input;
        }
        if (touch && read_tap(input)) return input;
        long left = end - monotonic_ms();
        if (left <= 0) return input;
        wait_for_data(touch, left);
    }
}

void power_off() {
    printf("powering off\n");
    sync();
    execl("/sbin/poweroff", "poweroff", (char*)nullptr);
    perror("poweroff");
}
