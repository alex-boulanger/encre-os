#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
#include "views/artwork.h"
#include "device.h"
#include "power.h"
#include "screen.h"

// Today, like "19/12", in the time zone set by os/init.
static std::string date_label() {
    time_t now = rtc_now();
    char text[16];
    strftime(text, sizeof text, "%d/%m", localtime(&now));
    return text;
}

// Like "92%" while charging, "" otherwise.
static std::string battery_label() {
    int percent = battery_percent();
    // The gauge reads 0 for a few seconds after boot: better show nothing.
    if (battery_status() != "Charging" || percent <= 0) return "";
    return std::to_string(percent) + "%";
}

// Temporary: image inverted every other cycle, plus one dot per cycle at the top left.
static Canvas make_image(int cycle, const std::string& battery) {
    Canvas canvas(SCREEN_WIDTH, SCREEN_HEIGHT);
    draw_artwork_view(canvas, date_label(), battery);
    for (int i = 0; i < cycle && i < 30; i++)
        for (int y = 0; y < 12; y++)
            for (int x = 0; x < 12; x++) canvas.set(40 + (i % 10) * 24 + x, 40 + (i / 10) * 24 + y, 0);
    if (cycle % 2 == 0)
        for (auto& pixel : canvas.pixels) pixel = 255 - pixel;
    return canvas;
}

static void log_line(int cycle, const char* text) {
    time_t now = rtc_now();
    char clock[32];
    strftime(clock, sizeof clock, "%d/%m %H:%M:%S", gmtime(&now));
    printf("[%s UTC] cycle %d, battery %d%% %s : %s\n", clock, cycle, battery_percent(), battery_status().c_str(), text);
}

enum class Next { Artwork, Redraw, Quit };

// Shows one image, then sleeps until `target`. Returns early to redraw the same
// artwork when the battery text changes: cable plugged or unplugged.
static Next show_and_sleep(int cycle, long target) {
    const std::string battery = battery_label();
    if (!screen_show(make_image(cycle, battery))) return Next::Quit;

    // The screen's power supply takes a few seconds to shut down after drawing.
    // Until then the kernel refuses to sleep ("waiting for VEE stable").
    if (button_wait(10)) return Next::Quit;
    log_line(cycle, "image shown, going to sleep");

    while (battery_label() == battery) {
        Wake wake = sleep_until(target);
        if (wake == Wake::Alarm) {
            log_line(cycle, "woke up on time");
            return button_wait(0) ? Next::Quit : Next::Artwork;
        }
        if (wake == Wake::Refused) {
            log_line(cycle, "cannot sleep, waiting awake");
            long left = target - rtc_now();
            return button_wait(left > 0 ? int(left) : 0) ? Next::Quit : Next::Artwork;
        }
        log_line(cycle, "woke up early");
        if (button_wait(1)) return Next::Quit;
        if (battery_label() != battery) break;
        if (button_wait(9)) return Next::Quit;  // time to press the button (again)
    }
    log_line(cycle, "battery text changed, drawing again");
    return Next::Redraw;
}

int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);  // write the log immediately

    long interval = argc > 1 ? atol(argv[1]) : 86400;
    if (interval < 30) { printf("interval too short\n"); return 1; }
    if (!button_open() || rtc_now() <= 0) return 1;

    log_line(0, "starting");
    light_off();

    Next next = Next::Artwork;
    for (int cycle = 1; next != Next::Quit; cycle++) {
        long target = rtc_now() + interval;
        do next = show_and_sleep(cycle, target); while (next == Next::Redraw);
    }

    // Blank the screen right away to acknowledge the press, then reboot.
    log_line(0, "button pressed or screen error, rebooting");
    screen_show(Canvas(SCREEN_WIDTH, SCREEN_HEIGHT));
    reboot_device();
    return 1;  // only reached if the reboot failed
}
