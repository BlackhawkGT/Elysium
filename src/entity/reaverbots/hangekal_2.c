#include "random.h"
#include "reaverbot_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hangekal.h"
#include "hangekal_callbacks.h"
#include "hit_record.h"
#include "player_position_words.h"
#include "scalar_types.h"
#include "wrapped_weapon_updates.h"
#include "entity_model_parts.h"

/* 0x800F234C */
void Hangekal_CheckPlayerNear(Actor *self, HangekalData *unusedStateData)
{
    int distance;
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if (distance < 512) {
        self->step = 7;
        self->phase = 0;
    }
}

/* 0x800F2390 */
void Hangekal_SetHitSphere(Actor *self, HangekalData *data)
{
    EntityStats *stats;
    PartPosition *partPosition;
    uint32_t bodyFlags;
    uint32_t sphereHeader;
    uint32_t strengthFlags;
    uint32_t unseenFlag;
    uint32_t attackKind;
    unseenFlag = 0;
    attackKind = HIT_FROM_PLAYER;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    if ((data->status & HANGEKAL_UNSEEN) != 0) {
        if (CheckOutsideViewOrRange((struct EntityBody *)&g_player, (struct EntityBody *)self, 512, 3072) == 0) {
            data->status &= ~HANGEKAL_UNSEEN;
        } else {
            unseenFlag = HIT_NO_LOCK_ON;
        }
    }
    if ((data->status & HANGEKAL_CARRIED) == 0) {
        stats = g_entityStats[self->type];
        if ((data->status & HANGEKAL_THROWN) == 0) {
            partPosition = GetModelPartPosition(self, 0);
            sphereHeader = (uint32_t)self->index << 24;
            bodyFlags = unseenFlag | HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY;
            sphereHeader |= bodyFlags;
            strengthFlags = (uint32_t)stats->hitStrength << 9;
            strengthFlags |= HIT_RECORD_ATTACKER_DIRECTION;
            AddHitSphere(&partPosition->x, &data->hit, sphereHeader | strengthFlags | 0xa,
                         HIT_BODY | stats->attackDamage);
        } else {
            AddHitSphere(&GetModelPartPosition(self, 0)->x, &data->hit,
                         (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0x20000a),
                         attackKind | stats->stunDamage);
        }
    }
}

/* 0x800F0D80 */
void Hangekal_ChooseWaitOrWalk(Actor *self, HangekalData *data)
{
    short random;
    short targetHeading;
    uint8_t turn;
    random = (short)NEXT_RANDOM2();
    self->phase = 0;
    self->subPhase = 0;
    if ((random & 7) == 0) {
        self->step = 1;
        return;
    }
    data->randomTurn = (0xaaaaaaaa >> ((random >> 3) & 0x1f)) & 1;
    self->step = 2;
    random >>= 7;
    if ((random & 0xff) == 0) {
        self->step = 2;
        self->phase = 1;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->animation = 0;
        NEXT_RANDOM2();
        data->timer = g_hangekalWanderTimes[g_randomSeed & 0xf];
        NEXT_RANDOM2();
        turn = (0xaaaaaaaa >> (g_randomSeed & 0x1f)) & 1;
        data->randomTurn = turn;
        targetHeading = -2047;
        if (turn != 0) {
            targetHeading = 2047;
        }
        data->targetHeading = targetHeading;
        data->targetHeading = targetHeading + self->rotation.heading;
    }
}

/* 0x801037FC */
signed char g_hangekalWanderTimes[16] = {
    60, 30, 60, 90, 60, 30, 60, 90, 30, 60, 90, 60, 30, 60, 90, 60,
};
