#include "power.h"
#include "device.h"

#include <fcntl.h>
#include <sys/klog.h>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>
#include <string>

static const char* RTC_NOW = "/sys/class/rtc/rtc0/since_epoch";
static const char* RTC_ALARM = "/sys/class/rtc/rtc0/wakealarm";
static const char* BATTERY_CAPACITY = "/sys/class/power_supply/mc13892_bat/capacity";
static const char* BATTERY_STATUS = "/sys/class/power_supply/mc13892_bat/status";
static const char* POWER_STATE = "/sys/power/state";
static const char* POWER_EXTENDED = "/sys/power/state-extended";  // Kobo specific

static std::string read_text(const char* path) {
    char buffer[64];
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) { perror(path); return ""; }
    ssize_t n = read(fd, buffer, sizeof buffer);
    close(fd);
    std::string text(buffer, n > 0 ? n : 0);
    while (!text.empty() && text.back() == '\n') text.pop_back();
    return text;
}

static bool write_text(const char* path, const std::string& text) {
    int fd = open(path, O_WRONLY | O_CLOEXEC);
    if (fd < 0) { perror(path); return false; }
    bool ok = write(fd, text.data(), text.size()) == ssize_t(text.size());
    if (!ok) perror(path);
    close(fd);
    return ok;
}

long rtc_now() { return atol(read_text(RTC_NOW).c_str()); }

int battery_percent() {
    std::string text = read_text(BATTERY_CAPACITY);
    return text.empty() ? -1 : atoi(text.c_str());
}

std::string battery_status() {
    return read_text(BATTERY_STATUS);
}


static bool set_alarm(long target) {
    write_text(RTC_ALARM, "0");  // clear any previous alarm, or the kernel refuses
    if (!write_text(RTC_ALARM, std::to_string(target))) return false;
    return atol(read_text(RTC_ALARM).c_str()) == target;  // read back to be sure
}

// Copies the end of the kernel log into ours: it names the driver that refused.
static void print_kernel_log() {
    static char buffer[256 * 1024];
    int n = klogctl(3 /* SYSLOG_ACTION_READ_ALL */, buffer, sizeof buffer);
    if (n < 0) { perror("klogctl"); return; }
    int start = n > 4000 ? n - 4000 : 0;
    printf("--- kernel\n%.*s\n--- end kernel\n", n - start, buffer + start);
}

enum class Attempt { Slept, Refused, Button };

static Attempt try_sleep(long target) {
    // Warn the Kobo drivers, then give them 2 s (KOReader's method).
    if (!write_text(POWER_EXTENDED, "1")) return Attempt::Refused;
    button_waiting(2);

    // Never fall asleep without a confirmed alarm.
    Attempt result = Attempt::Refused;
    if (!set_alarm(target)) {
        printf("alarm not set\n");
    } else {
        sync();  // flush everything to the card before sleeping
        // A press in the last 2 seconds would be forgotten until the next wake up.
        if (button_waiting(0)) {
            result = Attempt::Button;
        } else if (write_text(POWER_STATE, "mem")) {  // <- the machine sleeps on this line
            result = Attempt::Slept;
        }
    }

    write_text(POWER_EXTENDED, "0");
    usleep(100000);
    return result;
}

Wake sleep_until(long target) {
    // A driver that is still busy can refuse to sleep: retry, like KOReader.
    for (int attempt = 1; attempt <= 6; attempt++) {
        long left = target - rtc_now();
        if (left < 10) {  // too short to sleep: just wait
            return left > 0 && button_waiting(int(left)) ? Wake::Early : Wake::Alarm;
        }
        Attempt result = try_sleep(target);
        if (result == Attempt::Button) return Wake::Early;
        if (result == Attempt::Slept) return rtc_now() >= target - 1 ? Wake::Alarm : Wake::Early;
        printf("sleep refused (attempt %d)\n", attempt);
        if (attempt > 1) print_kernel_log();  // a single refusal is common
        if (button_waiting(10)) return Wake::Early;
    }
    return Wake::Refused;
}
