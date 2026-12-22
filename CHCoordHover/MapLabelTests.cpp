#include <windows.h>
#include <CoreAPI.h>
#include "MapLabel.h"
#include <limits>

int main() {
    const LV95 origin = WGS84toLV95(169028.66 / 3600, 26782.5 / 3600);
    if (std::abs(origin.east - 2600072.37) > 0.001 ||
        std::abs(origin.north - 1200147.07) > 0.001) return 1;

    double longitude = 7.438632;
    bool available = true;
    auto map = [&](int x, double* lat, double* lon) {
        *lat = 46.951083;
        *lon = longitude + x * 0.001;
        return available ? kAPIResult_GeneralSuccess : kAPIResult_GeneralError;
    };
    bool hasPlayer = false;
    double playerLon = 7.438632;
    auto player = [&](double* lat, double* lon) {
        *lat = 46.951083;
        *lon = playerLon;
        return hasPlayer;
    };
    char value[96]{};
    if (!formatPosition(true, 0, map, player, value)) return 2;
    std::puts(value);
    if (!std::strstr(value, "2600000") || !std::strstr(value, "1200000")) return 3;
    char moved[96]{};
    if (!formatPosition(true, 1, map, player, moved) || !std::strcmp(value, moved)) return 4;
    longitude += 0.01;
    if (!formatPosition(true, 0, map, player, moved) || !std::strcmp(value, moved)) return 5;
    available = false;
    if (formatPosition(true, 0, map, player, moved)) return 6;
    if (formatPosition(false, 0, map, player, moved)) return 12;
    hasPlayer = true;
    if (formatPosition(true, 0, map, player, moved)) return 13;
    // In 3D the projection still succeeds and changes as the camera rotates.
    available = true;
    if (!formatPosition(false, 0, map, player, moved) || std::strcmp(value, moved)) return 9;
    if (!formatPosition(false, 50, map, player, moved) || std::strcmp(value, moved)) return 14;
    // Walk about two metres while the camera direction remains fixed.
    playerLon += 0.00003;
    if (!formatPosition(false, 50, map, player, moved) || !std::strcmp(value, moved)) return 10;
    longitude = 7.438632;
    if (!formatPosition(true, 0, map, player, moved) || std::strcmp(value, moved)) return 11;
    // M opens the admin editor while playing and visibleMap can stay false.
    int probes = 0;
    auto mainMapClosed = [&] { ++probes; return Source::Player; };
    auto frame = [&](bool editorMap, int x, char (&out)[96]) {
        auto src = selectSource(editorMap, true, mainMapClosed);
        return src != Source::Hidden && formatPosition(src == Source::Map, x, map, player, out);
    };
    char before[96]{}, after[96]{}, hover[96]{};
    if (!frame(false, 0, before) || !frame(true, 0, hover) || !std::strcmp(before, hover)) return 15;
    if (!frame(true, 15, moved) || !std::strcmp(hover, moved)) return 16;
    if (!frame(false, 15, after) || std::strcmp(before, after) || probes != 2) return 17;
    if (selectSource(true, false, mainMapClosed) != Source::Map) return 18;
    if (selectSource(false, false, mainMapClosed) != Source::Hidden) return 19;
    if (selectSource(false, true, [] { return Source::Map; }) != Source::Map) return 20;
    longitude = std::numeric_limits<double>::quiet_NaN();
    if (formatPosition(true, 0, map, player, moved)) return 7;
    longitude = -30;
    if (!formatPosition(true, 0, map, player, moved) || !std::strstr(moved, "Outside")) return 8;
}
