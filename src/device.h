// Device specifics: lights, power button, touch screen, power off.
#pragma once

struct Input {
    enum Kind { None, Tap, ShortPress, LongPress } kind = None;
    int x = 0, y = 0;  // where the finger landed, for a Tap
};

bool light_off();     // turns the front light off
bool blink_off();     // stops the blinking status light
bool blink_twice();   // two short flashes, to acknowledge an action
bool button_open();   // starts listening to the power button
bool touch_open();    // starts listening to the touch screen
void touch_forget();  // ignores the taps made before now

// Waits for the power button, and for the finger too if `touch` is true.
// Returns Input::None when the time is up.
Input input_wait(int seconds, bool touch);

// Waits too, but returns true as soon as the button has something to say, and
// leaves it for input_wait to read.
bool button_waiting(int seconds);

void power_off();
