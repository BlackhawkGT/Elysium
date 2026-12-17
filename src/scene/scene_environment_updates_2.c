#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_records.h"
#include "spawn_group_triggers.h"

/* 0x801001A0 */
void TriggerSpawnGroupByKind(SmallEntity *trigger)
{
    Spawner *spawner;
    switch ((signed char)trigger->spawn.settings.spawnSetting) {
        case 0:
            break;
        case 1:
            if ((signed char)g_spawnerByKind.kind.trigger >= 0) {
                spawner = g_spawners.groups + g_spawnerByKind.kind.trigger;
                if (spawner->flagData.bytes.flags == 1)
                    SpawnTriggerGroup((signed char)trigger->spawn.settings.spawnSetting2);
                else
                    SpawnGroup(spawner, 0, (signed char)trigger->spawn.settings.spawnSetting2);
            }
            break;
        case 2:
            if ((signed char)g_spawnerByKind.kind.counting >= 0)
                SpawnCountingGroup((signed char)trigger->spawn.settings.spawnSetting2);
            break;
    }
    RemoveSmallEntity(trigger);
}
