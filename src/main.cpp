// encre: stops Nickel, then loops draw -> sleep -> wake.
// Usage: encre [seconds between two drawings]
// Power button: reboots to Nickel.
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include "art.h"
#include "kobo.h"
#include "power.h"
#include "screen.h"

// Temporary: image inverted every other cycle, plus one dot per cycle at the top left.
static Canvas make_image(int cycle) {
    Canvas canvas(SCREEN_WIDTH, SCREEN_HEIGHT);
    draw_art(canvas);
    for (int i = 0; i < cycle && i < 30; i++)
        for (int y = 0; y < 12; y++)
            for (int x = 0; x < 12; x++) canvas.set(40 + (i % 10) * 24 + x, 40 + (i / 10) * 24 + y, 0);
    if (cycle % 2 == 0)
        for (auto& pixel : canvas.pixels) pixel = 255 - pixel;
    return canvas;
}

// Blank the screen right away to acknowledge the press, then reboot.
static int quit() {
    screen_show(Canvas(SCREEN_WIDTH, SCREEN_HEIGHT));
    reboot_to_nickel();
    return 1;  // only reached if the reboot failed
}

static void log_line(int cycle, const char* text) {
    time_t now = rtc_now();
    char clock[32];
    strftime(clock, sizeof clock, "%d/%m %H:%M:%S", gmtime(&now));
    printf("[%s UTC] cycle %d, battery %d%% %s : %s\n", clock, cycle, battery_percent(), battery_status().c_str(), text);
}

int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);  // write the log immediately
    signal(SIGHUP, SIG_IGN);              // survive the death of Nickel, which launched us
    setsid();

    long interval = argc > 1 ? atol(argv[1]) : 86400;
    if (interval < 30) { printf("interval too short\n"); return 1; }
    // Without the button or the clock there is no way back: leave Nickel alone.
    if (!button_open() || rtc_now() <= 0) return 1;

    log_line(0, "starting");
    if (!stop_nickel()) { printf("Nickel does not stop\n"); reboot_to_nickel(); return 1; }
    log_line(0, "Nickel stopped, remaining processes:");
    system("ps | grep -v '\\['");
    light_off();

    for (int cycle = 1;; cycle++) {
        long target = rtc_now() + interval;
        if (!screen_show(make_image(cycle))) break;
        // The screen's power supply takes a few seconds to shut down after drawing.
        // Until then the kernel refuses to sleep ("waiting for VEE stable").
        if (button_wait(10)) { log_line(cycle, "button pressed"); return quit(); }
        log_line(cycle, "image shown, going to sleep");

        // Sleep until the target time, even if something wakes us on the way.
        while (true) {
            Wake wake = sleep_until(target);
            log_line(cycle, wake == Wake::Alarm ? "woke up on time"
                          : wake == Wake::Early ? "woke up early" : "cannot sleep, waiting awake");
            // Early wake: allow 10 s to press the button (again).
            long left = target - rtc_now();
            int listen = wake == Wake::Alarm ? 0 : wake == Wake::Early ? 10 : int(left > 0 ? left : 0);
            if (button_wait(listen)) {
                log_line(cycle, "button pressed");
                return quit();
            }
            if (wake != Wake::Early) break;
        }
    }
    reboot_to_nickel();
    return 1;
}
