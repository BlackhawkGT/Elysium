#include "encounter_geometry.h"
#include "encounters.h"
#include "game_globals.h"
#include "random.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "stage_tables.h"

/* 0x800DA280 */
void PlaceSpawnedEntity(void *dst, const void *src, int angleDelta)
{
    EntityBody *entity = dst;
    const FormationSpot *spot = src;
    uint16_t angle;
    *(uint32_t *)&entity->position.components.x.value = *(uint32_t *)&entity->previousPosition.x.value =
        (int32_t)spot->x << 16;
    *(uint32_t *)&entity->position.components.y.value = *(uint32_t *)&entity->previousPosition.y.value =
        (int32_t)spot->y << 16;
    *(uint32_t *)&entity->position.components.z.value = *(uint32_t *)&entity->previousPosition.z.value =
        (int32_t)spot->z << 16;
    *(uint16_t *)&entity->rotation.pitch = *(uint16_t *)&entity->previousRotation.pitch = 0;
    angle = spot->heading + angleDelta;
    *(uint16_t *)&entity->rotation.roll = *(uint16_t *)&entity->previousRotation.roll = 0;
    *(uint16_t *)&entity->rotation.heading = *(uint16_t *)&entity->previousRotation.heading = angle;
}

/* 0x800D954C */
void SetDifficulty(int index)
{
    g_entityStats = g_difficultyEntityStats[index];
    g_entityVariantStats = g_difficultyEntityVariantStats[index];
}

/* 0x800DA1C8 */
int IsInTriggerArea(const void *query, const void *record, int mode)
{
    const EntityBody *entity = query;
    const SpawnTrigger *trigger = record;
    int x, y;
    if (mode == (trigger->flags & 1)) {
        x = (entity->position.components.x.parts.units >> 9) - trigger->x;
        y = (entity->position.components.z.parts.units >> 9) - trigger->z;
        if ((unsigned)x < (unsigned)trigger->width) {
            if ((unsigned)y < (unsigned)trigger->depth)
                return 1;
        }
    }
    return 0;
}

/* 0x800DA234 */
void CopySpawnSettings(void *dst, const void *src)
{
    EntityBody *entity = dst;
    const GroupSpawn *spawn = src;
    entity->flags = spawn->flags;
    entity->engineFlags |= spawn->engineFlags;
    entity->spawnFlags |= spawn->spawnFlags;
    *(uint32_t *)&entity->type = *(const uint32_t *)&spawn->type;
    entity->spawn.spawnSettings = *(const uint32_t *)spawn->settings;
}

/* 0x800DB500 */
void *PickRandomEncounter(void)
{
    const StageEncounters *table = g_stageEncounters;
    uint32_t state = NEXT_RANDOM2();
    uint8_t pick = table->picks[state & 31];
    return &table->encounters[pick];
}
