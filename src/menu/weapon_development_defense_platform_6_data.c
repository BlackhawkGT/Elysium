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
