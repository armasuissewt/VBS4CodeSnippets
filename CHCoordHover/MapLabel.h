#pragma once
#include <cstdio>
#include <cstring>
#include "SwissCoordinates.h"
enum class Source { Hidden, Player, Map };

// Opening the real-time editor does not stop the mission.
template<class MainMap>
Source selectSource(bool editorMap, bool playing, MainMap mainMap) {
    if (editorMap) return Source::Map;
    if (!playing) return Source::Hidden;
    return mainMap();
}
template<class Pixel, class Lookup, class Player>
bool formatPosition(bool mapVisible, Pixel pixel, Lookup lookup, Player player, char (&value)[96]) {
    double lat{}, lon{};
    if (mapVisible) {
        if (!APIRESULT_SUCCESS(lookup(pixel, &lat, &lon))) return false;
    } else if (!player(&lat, &lon)) {
        return false;
    }
    if (!std::isfinite(lat) || !std::isfinite(lon)) return false;
    // The Swiss polynomial is local. Avoid presenting extrapolated world coordinates.
    if (lat < 45 || lat > 49 || lon < 5 || lon > 11.5) {
        strcpy_s(value, "LV95  |  Outside Swiss grid");
    } else {
        const auto pos = WGS84toLV95(lat, lon);
        std::snprintf(value, sizeof(value), "LV95  |  E %.0f   N %.0f m", pos.east, pos.north);
    }
    return true;
}
