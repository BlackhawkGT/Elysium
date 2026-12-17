#include "listed_actor_spawns.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "stage_spawner_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "calbania_base_front_stage.h"
#include "counted_spawn_views.h"
#include "entity_allocation_views.h"
#include "stage_functions.h"
#include "angles.h"
#include "player_struct.h"
#include "flag_names.h"
#include "main_resource_bits.h"

/* 0x800FE8E0 */
void *SpawnFrongel(int spawnX, int spawnZ, int spawnSetting, int spawnSetting2)
{
    Actor *actor;
    unsigned random;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 1;
        actor->type = 0x31;
        actor->subtype = 0;
        actor->variant = 0;
        actor->spawn.settings.spawnSetting = spawnSetting;
        actor->spawn.settings.spawnSetting2 = spawnSetting2;
        actor->position.components.x.parts.units = spawnX;
        actor->spawnFlags |= 2;
        actor->position.components.y.parts.units = -1152;
        actor->position.components.z.parts.units = spawnZ;
        random = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        g_randomSeed = random;
        actor->rotation.heading = (short)((random & 0x1f) << 7);
    }
    return actor;
}

/* 0x800FFB9C */
void SpawnCountedJakkoKind2(SpawnSpot *position, uint32_t stageFlag)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 3;
        actor->type = 3;
        actor->variant = 1;
        actor->statsRow = 1;
        actor->subtype = 0;
        actor->spawn.settings.spawnSetting2 = 0;
        actor->spawn.settings.spawnSetting3 = 2;
        actor->spawnFlags |= 2;
        actor->position.components.x.parts.units = position->x;
        actor->position.components.y.parts.units = -2560;
        actor->position.components.z.parts.units = position->z;
        ClearStageFlag(stageFlag);
        TrackCountingSpawn(actor, stageFlag);
    }
}

/* 0x800FBBF4 */
void SpawnActorsByAliveCount(SmallEntity *spawner)
{
    int aliveCount;
    int spawnCount;
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(spawner);
    Actor *actor;

    aliveCount = GetCountingGroupAlive();
    if (aliveCount == 0) {
        spawnCount = 3;
    } else if (aliveCount < 3 || IsStageFlagSet(STAGE_FLAG_CALBANIA_BASE_FRONT_TANK_1_DESTROYED) != 0) {
        spawnCount = 2;
    } else {
        spawnCount = 1;
    }
    if (spawnCount - 1 != 0) {
        do {
            spawnCount--;
            actor = CreateActor();
            if (actor != 0) {
                actor->flags = g_calbaniaBaseFrontActorSpawns[spawnCount].spawn.flags;
                actor->spawnFlags |= g_calbaniaBaseFrontActorSpawns[spawnCount].spawn.spawnFlags;
                ((ActorAllocationData *)actor)->initialization.typeWord =
                    COUNTED_SPAWN_TYPE_WORD(g_calbaniaBaseFrontActorSpawns, spawnCount);
                actor->spawn.spawnSettings = COUNTED_SPAWN_SETTINGS_WORD(g_calbaniaBaseFrontActorSpawns, spawnCount);
                actor->position.components.x.parts.units = g_calbaniaBaseFrontActorSpawns[spawnCount].spawn.x;
                actor->position.components.y.parts.units = g_calbaniaBaseFrontActorSpawns[spawnCount].spawn.y;
                actor->position.components.z.parts.units = g_calbaniaBaseFrontActorSpawns[spawnCount].spawn.z;
                actor->rotation.heading = g_calbaniaBaseFrontActorSpawns[spawnCount].spawn.heading;
                actor->spawn.settings.spawnSetting = spawnCount & 1;
                actor->spawn.settings.spawnSetting3 = data->extra.actors.actorA;
                actor->spawn.settings.spawnSetting4 = data->extra.actors.actorB;
                TrackCountingSpawn(actor, g_calbaniaBaseFrontActorSpawns[spawnCount].stageFlag);
            }
        } while (spawnCount != 1);
    }
}

/* 0x800FFADC */
void SpawnCountedJakkoKind6(SpawnSpot *position, uint32_t stageFlag)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 3;
        actor->type = 3;
        actor->variant = 1;
        actor->statsRow = 1;
        actor->spawn.settings.spawnSetting2 = 1;
        actor->subtype = 0;
        actor->spawn.settings.spawnSetting3 = 6;
        actor->spawnFlags |= 2;
        actor->position.components.x.parts.units = position->x;
        actor->position.components.y.parts.units = -1376;
        actor->position.components.z.parts.units = position->z;
        ClearStageFlag(stageFlag);
        TrackCountingSpawn(actor, stageFlag);
    }
}

/* 0x800FB8C0 */
void SpawnTwoListedActors(SmallEntity *spawner)
{
    Actor *actor;
    uint32_t i;
    uint8_t *handle;
    i = 2;
    handle = &SMALL_SPAWNER_DATA(spawner)->extra.actorIndices[2];
    do {
        handle--;
        i--;
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = g_calbaniaBaseFrontTwoActorSpawns[i].flags;
            actor->spawnFlags |= g_calbaniaBaseFrontTwoActorSpawns[i].spawnFlags;
            ((ActorAllocationData *)actor)->initialization.typeWord =
                LISTED_ACTOR_TYPE_WORD(g_calbaniaBaseFrontTwoActorSpawns, i);
            actor->spawn.spawnSettings = LISTED_ACTOR_SETTINGS_WORD(g_calbaniaBaseFrontTwoActorSpawns, i);
            actor->position.components.x.parts.units = g_calbaniaBaseFrontTwoActorSpawns[i].x;
            actor->position.components.y.parts.units = g_calbaniaBaseFrontTwoActorSpawns[i].y;
            actor->position.components.z.parts.units = g_calbaniaBaseFrontTwoActorSpawns[i].z;
            actor->rotation.heading = g_calbaniaBaseFrontTwoActorSpawns[i].heading;
            *handle = actor->index;
        } else {
            *handle = 0;
        }
    } while (i != 0);
}

/* 0x800FBADC */
void SpawnSixListedActors(SmallEntity *spawner)
{
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(spawner);
    Actor *actor;
    int i;
    i = 6;
    do {
        i--;
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.flags;
            actor->spawnFlags |= g_calbaniaBaseFrontLaterActorSpawns[i].spawn.spawnFlags;
            ((ActorAllocationData *)actor)->initialization.typeWord =
                LISTED_COUNTED_ACTOR_TYPE_WORD(g_calbaniaBaseFrontLaterActorSpawns, i);
            actor->spawn.spawnSettings = LISTED_COUNTED_ACTOR_SETTINGS_WORD(g_calbaniaBaseFrontLaterActorSpawns, i);
            actor->position.components.x.parts.units = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.x;
            actor->position.components.y.parts.units = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.y;
            actor->position.components.z.parts.units = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.z;
            actor->rotation.heading = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.heading;
            actor->spawn.settings.spawnSetting3 = data->extra.actors.actorA;
            actor->spawn.settings.spawnSetting4 = data->extra.actors.actorB;
            TrackCountingSpawn(actor, g_calbaniaBaseFrontLaterActorSpawns[i].stageFlag);
        }
    } while (i != 0);
}

/* 0x80101984 */
void MirumijeeAmbushSpawner_SpawnActorByPlayerAngle(SmallEntity *self)
{
    short *spot;
    int angle;
    int count;
    int i;
    int halfWidth;
    int halfDepth;
    Actor *actor;

    spot = (short *)&self->data;
    if (self->variant == 0) {
        spot[0] = (short)(g_player.position.components.x.value >> 16);
        spot[1] = self->position.y;
        spot[2] = (short)(g_player.position.components.z.value >> 16);
        i = GetHeadingToShort(spot, &self->position.x);
        angle = (signed char)self->spawn.settings.spawnSetting * 16;
        i = (angle - i) & ANGLE_MASK;
        if (i < 3072 && i > 1024) {
            goto spawn;
        }
        return;
    } else {
        i = g_player.position.components.x.parts.units - self->position.x;
        count = g_player.position.components.z.parts.units - self->position.z;
        halfWidth = self->spawn.settings.spawnSetting3 << 8;
        halfDepth = self->spawn.settings.spawnSetting4 << 8;
        if ((uint32_t)(i + halfWidth) >= (uint32_t)(halfWidth * 2)) {
            return;
        }
        if ((uint32_t)(count + halfDepth) >= (uint32_t)(halfDepth * 2)) {
            return;
        }
        spot[0] = self->position.x;
        spot[1] = self->position.y;
        spot[2] = self->position.z;
        angle = GetHeadingToShort(spot, &self->position.x);
    }
spawn:
    self->state++;
    MoveShortPositionAtHeading(spot, angle + ANGLE_180, 0, 0, -12288);
    count = (signed char)self->spawn.settings.spawnSetting2;
    if (count == 0) {
        count = 4;
    }
    for (i = 0; i < count; i++) {
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = 3;
            actor->type = 0x2a;
            actor->subtype = 0;
            actor->variant = 2;
            actor->statsRow = 0;
            actor->spawnFlags |= 2;
            actor->position.components.x.value = spot[0] << 16;
            actor->position.components.y.value = spot[1] << 16;
            actor->position.components.z.value = spot[2] << 16;
            actor->rotation.heading = angle;
        }
    }
}
