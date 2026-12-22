#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <cstring>
#include "Gears.h"
#include "MapLabel.h"
#include "FooterProbe.h"
#include "NativeFooter.h"

namespace {
HWND mainWindow{};
bool running = false;
struct Label {
    int64_t panel{}, text{};
    bool created{}, visible{};
    char last[96]{};

    void hide(ScreenDrawAPI_v1* draw) {
        if (!visible) return;
        draw->SetVisibility(text, FALSE);
        draw->SetVisibility(panel, FALSE);
        visible = false;
    }

    void show(ScreenDrawAPI_v1* draw, const char* value) {
        if (!created) {
            // VBS4 26.2 centers this text on the supplied point in player view.
            constexpr ScreenPosition_v3 center{587.f, 106.f};
            if (!APIRESULT_SUCCESS(draw->CreateRectangle(center, 406, 44,
                    {0.025f, 0.065f, 0.1f, 0.92f}, &panel))) return;
            draw->SetFill(panel, TRUE);
            draw->SetZOrder(panel, 1000);
            if (!APIRESULT_SUCCESS(draw->CreateText(center, value, "Consolas", 18,
                    {0.82f, 1.f, 0.93f, 1.f}, &text))) {
                draw->DeletePrimitive(panel);
                return;
            }
            draw->SetZOrder(text, 1001);
            created = true;
        }
        if (std::strcmp(value, last) != 0) {
            if (!APIRESULT_SUCCESS(draw->SetTextString(text, value))) {
                hide(draw);
                return;
            }
            strcpy_s(last, value);
        }
        if (!visible) {
            draw->SetVisibility(panel, TRUE);
            draw->SetVisibility(text, TRUE);
            visible = true;
        }
    }
} label;

bool playerPosition(double* lat, double* lon) {
    auto* mission = Gears::API::MissionAPIv9();
    auto* transform = Gears::API::TransformationAspectAPIv8();
    ObjectHandle_v3 player{};
    GeoPosition_v5 pos{};
    pos.altitude_reference = kAltitudeReference_geoid;
    if (!mission || !transform || !APIRESULT_SUCCESS(mission->GetPlayer(&player))
        || !APIRESULT_SUCCESS(transform->GetPosition(player, &pos))) return false;
    *lat = pos.latitude;
    *lon = pos.longitude;
    return true;
}

bool readPosition(char (&value)[96]) {
    if (!IsWindow(mainWindow)) {
        OSWindowAPI_v5* window = nullptr;
        if (!APIRESULT_SUCCESS(Gears::API::OSServiceAPIv9()->GetMainWindow(&window, 0))
            || !window || !APIRESULT_SUCCESS(Gears::API::OSWindowAPIv5()->GetNativeHandle(window, &mainWindow)))
            return false;
    }
    if (GetForegroundWindow() != mainWindow) return false;
    auto* editor = Gears::API::MissionEditorAPIv3();
    MissionEditorMode_v1 mode = kMissionEditorMode_unknown;
    const bool editorMap = editor && APIRESULT_SUCCESS(editor->GetMode(&mode))
                        && mode == kMissionEditorMode_map;
    bool32_t playing = FALSE;
    auto* mission = Gears::API::MissionAPIv9();
    const bool inMission = mission && APIRESULT_SUCCESS(mission->IsPlaying(&playing)) && playing;
    const auto source = selectSource(editorMap, inMission, [] {
        auto* script = Gears::API::ScriptAPIv3();
        char result[64]{};
        int32_t length = sizeof(result);
        if (!script || script->ExecuteSQF("if (visibleMap) then {1} else {0}",
                result, &length, nullptr) != kAPIResult_GeneralSuccess) return Source::Hidden;
        if (result[0] == '1') return Source::Map;
        if (result[0] == '0') return Source::Player;
        return Source::Hidden;
    });
    if (source == Source::Hidden) return false;
    const bool mapVisible = source == Source::Map;
    ScreenPosition_v3 pixel{};
    if (mapVisible) {
        POINT cursor{};
        RECT area{};
        if (!GetCursorPos(&cursor) || GetAncestor(WindowFromPoint(cursor), GA_ROOT) != mainWindow
            || !ScreenToClient(mainWindow, &cursor) || !GetClientRect(mainWindow, &area)
            || !PtInRect(&area, cursor)) return false;
        pixel = {float(cursor.x), float(cursor.y)};
    }
    return formatPosition(mapVisible, pixel, Gears::API::WorldAPIv10()->MapScreenPositionToLatLong,
                          playerPosition, value);

}
}
APIResult GEARS_API Component_Initialize(const char*) { return kAPIResult_GeneralSuccess; }
APIResult GEARS_API Component_OnStart(APIManager_v6* manager, NativeModuleHandle proxy) {
    Gears::InitializeAPIs(manager, proxy);
    running = Gears::API::OSWindowAPIv5() && Gears::API::OSServiceAPIv9() && Gears::API::WorldAPIv10()
           && Gears::API::ScreenDrawAPIv1();
    return running ? kAPIResult_GeneralSuccess : kAPIResult_GeneralError;
}

void GEARS_API ApplicationListener_OnApplicationReady() {}
void GEARS_API ApplicationListener_OnBeforeUpdate(float, float) {}
void GEARS_API ApplicationListener_OnAfterUpdate(float, float) {
    if (!running) return;
    static const bool probeOnly = [] {
        wchar_t path[MAX_PATH]{};
        auto size = GetTempPathW(MAX_PATH, path);
        if (!size || size >= MAX_PATH-32) return false;
        std::wstring base = std::wstring(path) + L"CHCoordFooter.";
        return GetFileAttributesW((base + L"trial").c_str()) != INVALID_FILE_ATTRIBUTES ||
               GetFileAttributesW((base + L"enable").c_str()) != INVALID_FILE_ATTRIBUTES;
    }();
    if (probeOnly) inspectFooter();
    char value[96]{};
    auto* draw = Gears::API::ScreenDrawAPIv1();
    const bool valid = readPosition(value);
    const bool native = !probeOnly && footer::update(valid ? value : "");
    if (valid && !native) label.show(draw, value);
    else label.hide(draw);
}

APIResult GEARS_API Component_OnStop() {
    running = false;
    footer::update("", true);
    if (label.created) {
        auto* draw = Gears::API::ScreenDrawAPIv1();
        draw->DeletePrimitive(label.text);
        draw->DeletePrimitive(label.panel);
    }
    label = {};
    mainWindow = nullptr;
    Gears::ReleaseAPIs();
    return kAPIResult_GeneralSuccess;
}

#include "Lifecycle.inc"
#include "Registration.inc"
