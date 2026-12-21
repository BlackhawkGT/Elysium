#include "event_timeline.h"
#include "game_functions.h"
#include "weapon_development_scene.h"

/* 0x80101970 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EventStep g_defensePlatformCWeaponDevelopmentTimeline[3] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, DefensePlatformCWeaponDevelopmentEvent_TurnActor),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, DefensePlatformCWeaponDevelopmentEvent_RunMenu),
    EVENT_END,
};
