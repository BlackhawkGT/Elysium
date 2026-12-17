#include "entity.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "johnny_defense_platform_data.h"
#include "johnny_defense_platform_functions.h"
#include "scalar_types.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "scene_entity_functions.h"

/* 0x800EFE20 */
void Johnny_DefensePlatform_CarriedOrThrown(Actor *self)
{
    if (self->step == 0) {
        Johnny_DefensePlatform_HoldWhileLifted(self);
        return;
    }
    Johnny_DefensePlatform_TumbleAndBounce(self);
}

/* 0x800F0750 */
int Johnny_DefensePlatform_TakeDamage(Actor *self)
{
    uint32_t hit;
    EntityStats *stats;
    int32_t damage;
    int hitResult;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    hitResult = 0;
    stats = g_entityStats[self->type];
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if ((data->status & JOHNNY_DEFENSE_PLATFORM_IGNORES_HITS) != 0) {
        return 0;
    }
    if ((damage != 0 && (hit & (HIT_BODY | HIT_FROM_PLAYER | HIT_ATTACK)) != 0) || (hit & 0x6080000) != 0) {
        self->spawn.settings.spawnSetting4 = (char)(hit >> 16);
        if (data->waitTimer + damage >= 16 || (hit & 0x6120000) != 0) {
            hitResult = 1;
            data->waitTimer = 0;
        } else {
            data->waitTimer += damage;
        }
        self->tint = ENTITY_TINT_FLASH;
        if ((hit & HIT_FROM_PLAYER) != 0 && hitResult != 0) {
            if ((hit & HIT_HEAVY) == 0) {
                AdjustReputation(-(uint32_t)stats->hitRadiusData.hitReputationCost);
            } else {
                AdjustReputation(-(uint32_t)stats->reputationCost);
                hitResult = 1;
                data->waitTimer = 0;
            }
        }
        if (AddEntityLife(self, -damage) != 0) {
            hitResult = 2;
        }
    }
    return hitResult;
}

/* 0x800F1444 (ST15T), 0x800F0924 (ST16T) */
void Johnny_DefensePlatform_LowerReputation(Actor *self)
{
    SmallEntity *smallEntity;
    int hit = (signed char)self->spawn.settings.spawnSetting4 << 16;
    if (self->state == 2) {
        /* AdjustReputation never reads the second argument, the saved hit flags. */
        ((int (*)())AdjustReputation)(-10000, hit);
        smallEntity = CreateSmallEntity();
        if (smallEntity != 0) {
            smallEntity->flags = 1;
            smallEntity->type = 0x1b;
            smallEntity->variant = 0;
            smallEntity->spawn.values.spawnValue = 0x16;
            smallEntity->spawn.settings.spawnSetting3 = 0x7f;
            smallEntity->extra.gameFlag = -1;
        }
    }
}

/* 0x800EF980 */
void Johnny_DefensePlatform_StandWhilePlayerNear(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    JohnnyDefensePlatformData *data;
    int angleToPlayer;
    int distanceXZ;
    uint32_t value;
    Player *player;

    data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    player = &g_player;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 0;
            value = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            angleToPlayer = ShortestAngleDelta12(self->rotation.heading, value);
            self->turnSpeed = ((angleToPlayer <= 0) - 1 & -64) + 32;
            data->frameCount = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            distanceXZ = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
            value = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            angleToPlayer = ShortestAngleDelta12(self->rotation.heading, value);
            value = distanceXZ + 256;
            if (value > 512 || (uint32_t)(angleToPlayer + 1152) > 2304) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 2:
            break;
    }
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        Johnny_DefensePlatform_StartPathToNearestPoint(self, data);
    }
    if (self->variant != 0 && Johnny_DefensePlatform_HeadToFixedPoint(self, data) == 0) {
        Johnny_DefensePlatform_HeadToPlayerModel(self, data);
    }
}
