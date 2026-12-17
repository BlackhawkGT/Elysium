#include "angles.h"
#include "encounters.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "spawner_runtime.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "main_resource_bits.h"

/* 0x800D98E8 */
void SpawnGroup(Spawner *spawner, int mirror, int index)
{
    FlaggedEntitySpawn *spawn;
    uint8_t *entity;
    int angle;
    spawn = (FlaggedEntitySpawn *)g_stageSpawnGroups[index];
    if ((signed char)spawn->flags == -1)
        return;
    do {
        if (IsStageFlagSet(spawn->stageFlag) == 0) {
            angle = 0;
            if (mirror != 0 && (spawn->slot & 0x80) != 0) {
                angle = ANGLE_180;
            }
            switch (spawn->pool) {
                case 0x20:
                    entity = CreateActor();
                    if (entity == 0)
                        break;
                    if (TrackSpawnedEntity(spawner->flagData.bytes.kind, (struct EntityHeader *)entity,
                                           spawn->stageFlag) == 0)
                        break;
                    CopySpawnSettings(entity, spawn);
                    PlaceSpawnedEntity(entity, &spawn->x, angle);
                    spawner->population.group.liveCount++;
                    break;
                case 0x60:
                    entity = CreateStageModel();
                    if (entity == 0)
                        break;
                    if (TrackSpawnedEntity(spawner->flagData.bytes.kind, (struct EntityHeader *)entity,
                                           spawn->stageFlag) == 0)
                        break;
                    CopySpawnSettings(entity, spawn);
                    PlaceSpawnedEntity(entity, &spawn->x, angle);
                    spawner->population.group.liveCount++;
                    break;
                case 0xa0:
                    entity = CreateStageUnit();
                    if (entity == 0)
                        break;
                    if (TrackSpawnedEntity(spawner->flagData.bytes.kind, (struct EntityHeader *)entity,
                                           spawn->stageFlag) == 0)
                        break;
                    CopySpawnSettings(entity, spawn);
                    ((Unit *)entity)->position.x = spawn->x;
                    ((Unit *)entity)->position.y = spawn->y;
                    ((Unit *)entity)->position.z = spawn->z;
                    spawner->population.group.liveCount++;
                    break;
                case 0xe0:
                    entity = CreateSmallEntity();
                    if (entity == 0)
                        break;
                    if (TrackSpawnedEntity(spawner->flagData.bytes.kind, (struct EntityHeader *)entity,
                                           spawn->stageFlag) == 0)
                        break;
                    CopySpawnSettings(entity, spawn);
                    ((SmallEntity *)entity)->position.x = spawn->x;
                    ((SmallEntity *)entity)->position.y = spawn->y;
                    ((SmallEntity *)entity)->position.z = spawn->z;
                    spawner->population.group.liveCount++;
                    break;
            }
        }
        spawn++;
    } while ((signed char)spawn->flags != -1);
}
