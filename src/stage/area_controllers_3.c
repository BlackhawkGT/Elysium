#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "stage_spawn_record_views.h"
#include "game_globals.h"
#include "game_macros.h"
#include "angles.h"
#include "random.h"
#include "player_struct.h"
#include "entity_allocators.h"

/* 0x800FD108 */
Actor *SpawnPlacedActor(FlaggedEntitySpawn *spawn, signed char untracked)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = spawn->flags;
        actor->spawnFlags |= 2;
        ((ActorAllocationData *)actor)->initialization.typeWord = ((FlaggedEntitySpawnWords *)spawn)->words.typeWord;
        actor->spawn.spawnSettings = ((FlaggedEntitySpawnWords *)spawn)->words.spawnSettings;
        actor->position.components.x.value = spawn->x * 65536;
        actor->position.components.y.value = spawn->y * 65536;
        actor->position.components.z.value = spawn->z * 65536;
        actor->rotation.heading = spawn->heading;
        if (untracked == 0) {
            TrackCountingSpawn(actor, spawn->stageFlag);
        }
    }
    return actor;
}

/* 0x800F7560 */
void SpawnAttachedUnderwaterBubbles(Player *parent)
{
    uint16_t parentHeading;
    Model *model;
    uint32_t backHeading;
    uint32_t random;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->spawnFlags |= 5;
        model->type = 0x48;
        model->variant = 0x80;
        model->position.attachment.source.point = &parent->partPositions[1].x;
        backHeading = parent->rotation.heading - ANGLE_180 & ANGLE_MASK;
        model->position.attachment.xOffset =
            (short)(((int)(short)rcossin_tbl[(backHeading & ANGLE_MASK) * 2] << 5) >> 12);
        model->position.attachment.yOffset = 0xfff8;
        model->position.attachment.zOffset =
            (short)(((int)(short)*(rcossin_tbl + (backHeading & ANGLE_MASK) * 2 + 1) << 5) >> 12);
        model->rotation.pitch = 0;
        parentHeading = parent->rotation.heading;
        model->spawn.settings.spawnSetting = 7;
        random = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        g_randomSeed = random;
        model->spawn.settings.spawnSetting2 = (random & 0xf) + 16;
        model->rotation.roll = 0;
        model->rotation.heading = parentHeading;
        model->velocity.z = 0;
        random = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        g_randomSeed = random;
        model->spawn.settings.spawnSetting3 = (random & 3) + 2;
    }
}
