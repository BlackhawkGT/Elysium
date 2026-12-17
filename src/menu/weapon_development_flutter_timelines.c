#include "event_timeline.h"
#include "game_functions.h"
#include "weapon_development_scene.h"

/* 0x800F3B18 */
EventStep g_flutterWeaponDevelopmentTimeline[] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, FlutterWeaponDevelopmentEvent_SpawnActor),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, FlutterWeaponDevelopmentEvent_RunMenu),
    EVENT_END,
};
