#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
#include <unistd.h>
#include "views/artwork.h"
#include "views/gray_chart.h"
#include "views/settings.h"
#include "device.h"
#include "power.h"
#include "schedule.h"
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

static void log_line(int cycle, const char* text) {
    time_t now = rtc_now();
    char clock[32];
    strftime(clock, sizeof clock, "%d/%m %H:%M:%S", gmtime(&now));
    printf("[%s UTC] cycle %d, battery %d%% %s : %s\n", clock, cycle, battery_percent(), battery_status().c_str(), text);
    sync();  // on the card right away: if the machine freezes, the log says where
}

// What to do after the current screen.
enum class Next { Settings, Artwork, Redraw, PowerOff, Error };

static Next after_press(Input::Kind press) {
    return press == Input::LongPress ? Next::PowerOff : Next::Settings;
}

// The settings screen: every tap changes `settings`, then everything is drawn again.
static Next show_settings(Settings& settings) {
    log_line(0, "settings screen");
    touch_forget();
    while (true) {
        Canvas canvas(SCREEN_WIDTH, SCREEN_HEIGHT);
        draw_settings_view(canvas, settings);
        if (!screen_show(canvas)) return Next::Error;

        for (bool changed = false; !changed;) {
            Input input = input_wait(3600, true);
            if (input.kind == Input::LongPress) return Next::PowerOff;
            if (input.kind != Input::Tap) continue;
            if (START_BUTTON.contains(input.x, input.y)) return Next::Artwork;
            changed = tap_settings(settings, input.x, input.y);
        }
    }
}

// Shows one image, then sleeps until `target`. Returns early to redraw the same
// artwork when the battery text changes: cable plugged or unplugged.
static Next show_artwork(int cycle, uint32_t seed, long target, const Settings& settings) {
    const std::string battery = battery_label();
    const std::string date = settings.show_date ? date_label() : "";
    Canvas canvas(SCREEN_WIDTH, SCREEN_HEIGHT);
    const clock_t before = clock();
    const char* name = draw_artwork_view(canvas, seed, date, battery);
    printf("artwork %s, seed %u, computed in %ld ms\n", name, seed, long((clock() - before) / (CLOCKS_PER_SEC / 1000)));
    if (!screen_show(canvas)) return Next::Error;

    // The screen's power supply takes a few seconds to shut down after drawing.
    // Until then the kernel refuses to sleep ("waiting for VEE stable").
    Input input = input_wait(10, false);
    if (input.kind != Input::None) return after_press(input.kind);
    log_line(cycle, "image shown, going to sleep");

    while (battery_label() == battery) {
        Wake wake = sleep_until(target);
        log_line(cycle, wake == Wake::Alarm ? "woke up on time"
                      : wake == Wake::Early ? "woke up early" : "cannot sleep, trying again in a minute");
        input = input_wait(wake == Wake::Alarm ? 0 : 1, false);
        if (input.kind != Input::None) return after_press(input.kind);
        if (wake == Wake::Alarm) return Next::Artwork;
        if (battery_label() != battery) break;

        // Time to press the button (again).
        input = input_wait(wake == Wake::Early ? 9 : 60, false);
        if (input.kind != Input::None) return after_press(input.kind);
    }
    // Only when the cable is plugged in, not each time the percentage changes.
    if (battery.empty() && !battery_label().empty()) blink_twice();
    log_line(cycle, "battery text changed, drawing again");
    return Next::Redraw;
}

// Usage: encre [seconds]. With a number, the artwork changes at that interval
// instead of following the settings, after a first test card: handy for tests.
int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);  // write the log immediately

    long test_interval = argc > 1 ? atol(argv[1]) : 0;
    if (argc > 1 && test_interval < 30) { printf("interval too short\n"); return 1; }
    if (!button_open() || rtc_now() <= 0) return 1;

    log_line(0, "starting");
    light_off();
    blink_off();

    Settings settings;
    const bool has_touch = touch_open();
    Next next = has_touch ? Next::Settings : Next::Artwork;
    int cycle = 0;
    long target = 0;
    uint32_t seed = 0;
    if (test_interval) {
        Canvas chart(SCREEN_WIDTH, SCREEN_HEIGHT);
        draw_gray_chart(chart);
        if (!screen_show(chart)) return 1;
        touch_forget();
        // One minute, or until a tap or a short press.
        if (input_wait(60, true).kind == Input::LongPress) next = Next::PowerOff;
    }
    while (next != Next::PowerOff && next != Next::Error) {
        if (next == Next::Settings && has_touch) { next = show_settings(settings); continue; }
        if (next != Next::Redraw) {
            cycle++;
            long now = rtc_now();
            target = test_interval ? now + test_interval : next_refresh(now, settings.refresh);
            seed = test_interval ? uint32_t(now) : period_seed(now, settings.refresh);
        }
        next = show_artwork(cycle, seed, target, settings);
    }

    if (next == Next::Error) { log_line(cycle, "screen error"); return 1; }  // init starts us again
    // Blank the screen right away to acknowledge the press.
    log_line(cycle, "long press, powering off");
    screen_show(Canvas(SCREEN_WIDTH, SCREEN_HEIGHT));
    power_off();
    return 1;  // only reached if it failed
}
