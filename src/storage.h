#pragma once
#include <fstream>
#include <string>
#include "views/settings.h"

inline bool save_settings(const Settings& settings, const std::string& path) {
    std::ofstream file(path);
    // Concat show_date bool (0,1) and index of Refresh Enum
    file << settings.show_date << " " << int(settings.refresh);
    file.close();
    return !file.fail();
}

// Returns false, and changes nothing, if there is no valid file.
inline bool load_settings(Settings& settings, const std::string& path) {
    std::ifstream file(path);
    int date, refresh;
    if (!(file >> date >> refresh)) return false;  // missing, empty or not numbers

    // The file can be edited on any computer: never trust what it says.
    if (refresh < 0 || refresh > int(Refresh::Week)) return false;

    settings.show_date = date == 1;
    settings.refresh = Refresh(refresh);
    return true;
}
