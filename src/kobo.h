// Kobo specifics: Nickel, front light, power button.
#pragma once

bool stop_nickel();           // stops Kobo's app and its helpers
bool light_off();             // turns the front light off
bool button_open();           // starts listening to the power button
bool button_wait(int seconds);  // true if the button is pressed before the timeout
void reboot_to_nickel();      // reboots: Nickel comes back by itself
