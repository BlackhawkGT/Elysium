#include "event_timeline.h"
#include "game_functions.h"
#include "weapon_development_scene.h"

/* 0x80101970 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EventStep g_defensePlatformCWeaponDevelopmentTimeline[3] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, DefensePlatformCWeaponDevelopmentEvent_TurnActor),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, DefensePlatformCWeaponDevelopmentEvent_RunMenu),
    EVENT_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_weapon_development_defense_platform_timelines[] = {
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCWeaponDevelopmentTimeline, sizeof(g_defensePlatformCWeaponDevelopmentTimeline)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCWeaponDevelopmentTimeline, sizeof(g_defensePlatformCWeaponDevelopmentTimeline)},
    {0},
};
