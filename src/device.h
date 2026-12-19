// Device specifics: front light, power button, reboot.
#pragma once

bool light_off();               // turns the front light off
bool button_open();             // starts listening to the power button
bool button_wait(int seconds);  // true if the button is pressed before the timeout
void reboot_device();
