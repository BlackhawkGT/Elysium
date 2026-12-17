#include "entity_spawn.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void RunSkippableEventTimeline(EventScene *scene);
void StartDefensePlatformCWeaponDevelopmentEvent(EventScene *scene);
void FinishDefensePlatformCWeaponDevelopmentEvent(EventScene *scene);

/* 0x80101988 */
EventSceneStepFunc g_defensePlatformCWeaponDevelopmentEventSteps[] = {
    StartDefensePlatformCWeaponDevelopmentEvent,
    RunSkippableEventTimeline,
    FinishDefensePlatformCWeaponDevelopmentEvent,
};

/* 0x80101994 */
EntitySpawn g_ninoEvent32Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x04, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -14336, 8192, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_weapon_development_defense_platform_6_data[] = {
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCWeaponDevelopmentEventSteps, sizeof(g_defensePlatformCWeaponDevelopmentEventSteps)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoEvent32Slot0Spawn, sizeof(g_ninoEvent32Slot0Spawn)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCWeaponDevelopmentEventSteps, sizeof(g_defensePlatformCWeaponDevelopmentEventSteps)},
    {"DAT/ST19T.BIN", (void *)&g_ninoEvent32Slot0Spawn, sizeof(g_ninoEvent32Slot0Spawn)},
    {0},
};
