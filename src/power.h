// Sleep, wake and battery, talking to the kernel through /sys.
#pragma once
#include <string>

enum class Wake {
    Alarm,    // woke up at the expected time
    Early,    // woke up too soon: button, USB cable...
    Refused,  // the kernel never agreed to sleep
};

long rtc_now();                // time from the RTC chip, in seconds
int battery_percent();         // -1 if unreadable
std::string battery_status();  // Charging | Discharging
Wake sleep_until(long target); // sleeps until `target` (RTC time)
