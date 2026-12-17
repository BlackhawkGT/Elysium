#include "ps1_libgte.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fingerii.h"
#include "fingerii_abandoned_mine.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "player_struct.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "wrapped_weapon_updates.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800EE7F0 */
int Fingerii_PlayAnimation7(Actor *self, FingeriiRisingData *unusedStateData)
{
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 7;
    }
    return self->animationStatus >> 7;
}
#include "entity_stats.h"
#include "position_math_functions.h"

/* 0x800ED448 */
void Fingerii_UpdatePartEffects(Actor *self, FingeriiRisingData *data)
{
    int spawnFlags;
    uint8_t ballPower;
    signed char ballId;
    Unit *chargeUnit;
    SceneObject *ballObject;
    PartPosition *partPosition;
    Unit *chargeEffect;
    EntityBody *ball;
    if (data->chargeEffect == 0) {
        if ((data->statusData.status & FINGERII_GLOW) != 0) {
            chargeUnit = CreateStageUnit();
            if (chargeUnit != 0) {
                partPosition = GetModelPartPosition(self, 0);
                chargeUnit->flags = 3;
                chargeUnit->type = 4;
                spawnFlags = chargeUnit->spawnFlags | 6;
                chargeUnit->subtype = 0;
                chargeUnit->variant = 0;
                chargeUnit->spawn.settings.spawnSetting = 1;
                chargeUnit->spawnFlags = spawnFlags;
                chargeUnit->position.x = partPosition->x;
                chargeUnit->position.y = partPosition->y;
                chargeUnit->position.z = partPosition->z;
                chargeUnit->extra.damage = g_entityStats[self->type][self->statsRow].attackDamage << 2;
                HIT_RECORD_DATA(chargeUnit)->flags = 0;
                chargeUnit->data.words[1] = 0;
                data->chargeEffect = chargeUnit->index;
                g_attackClaimFlagsStorage.frames.current |= 2;
            }
        }
    } else {
        if ((data->statusData.status & FINGERII_GLOW_OFF) != 0) {
            data->chargeEffect = 0;
        } else {
            chargeEffect = GetEntityByHandle((uint32_t)data->chargeEffect);
            if (chargeEffect != 0) {
                partPosition = GetModelPartPosition(self, 0);
                chargeEffect->spawn.settings.spawnSetting = 1;
                chargeEffect->position.x = partPosition->x;
                chargeEffect->position.y = partPosition->y;
                chargeEffect->position.z = partPosition->z;
            }
            g_attackClaimFlagsStorage.frames.current |= 2;
        }
    }
    if (data->ball == 0) {
        if ((data->statusData.status & FINGERII_THROW) != 0) {
            data->ball = 0;
            ballObject = CreateStageObject();
            if (ballObject != 0) {
                partPosition = GetModelPartPosition(self, 1);
                ballObject->flags = 3;
                ballObject->type = 4;
                ballObject->spawnFlags |= 2;
                ballObject->subtype = 0;
                ballObject->variant = self->spawn.settings.spawnSetting4;
                ballPower = g_entityStats[self->type][self->statsRow].shotDamage;
                ballObject->spawn.settings.spawnSetting2 = 1;
                ballObject->spawn.settings.spawnSetting = ballPower << 1;
                ballObject->spawn.settings.spawnSetting3 = 0;
                ballObject->spawn.settings.spawnSetting4 = (NEXT_RANDOM2() & 1) + 1;
                ballObject->position.components.x.value = (uint32_t)(int)partPosition->x << 16;
                ballObject->position.components.y.value = (uint32_t)(partPosition->y - 80) << 16;
                ballObject->position.components.z.value = (uint32_t)(int)partPosition->z << 16;
                ballId = ballObject->index;
                FINGERII_ENERGY_BALL_DATA(ballObject)->tpageAndClut = self->meshTextures[1] | 0x20;
                data->ball = ballId;
                data->ballHoldTime = 32;
            }
        }
    } else {
        ball = GetEntityByHandle((uint32_t)data->ball);
        if ((((ball != 0) && ((ball->flags & 1) != 0)) && (ball->type == 4)) &&
            ((ball->state == 1 && ((data->statusData.status & FINGERII_RELEASE) == 0)))) {
            partPosition = GetModelPartPosition(self, 1);
            ball->step = 1;
            ball->position.components.x.value = (uint32_t)(int)partPosition->x << 16;
            ball->position.components.y.value = (uint32_t)(partPosition->y - 80) << 16;
            ball->position.components.z.value = (uint32_t)(int)partPosition->z << 16;
            if ((uint8_t)data->ballHoldTime != 0) {
                data->ballHoldTime--;
            } else {
                data->ball = 0;
                data->ballHoldTime = 0;
            }
        } else {
            data->ball = 0;
            data->ballHoldTime = 0;
        }
    }
    data->statusData.status &= ~(FINGERII_GLOW | FINGERII_GLOW_OFF | FINGERII_THROW | FINGERII_RELEASE);
}

/* 0x800EE90C */
int Fingerii_IsPlayerInBox(Actor *self, FingeriiRisingData *data, short *box)
{
    EntityPosition boxCenter;
    Player *player;
    int angle;
    int distance;
    int x;
    int z;
    x = rcossin_tbl[(data->homeHeading & ANGLE_MASK) * 2] * data->riseHeight >> 12;
    z = *(rcossin_tbl + (data->homeHeading & ANGLE_MASK) * 2 + 1) * data->riseHeight >> 12;
    player = &g_player;
    boxCenter = self->position.coordinates;
    boxCenter.x.parts.units += x;
    x = player->position.components.x.parts.units - boxCenter.x.parts.units;
    boxCenter.z.parts.units += z;
    z = player->position.components.z.parts.units - boxCenter.z.parts.units;
    distance = SquareRoot0(x * x + z * z);
    angle = (GetHeadingTo(&player->position.coordinates, &boxCenter) - (int16_t)data->homeHeading) & ANGLE_MASK;
    x = rcossin_tbl[angle * 2] * distance >> 12;
    z = *(rcossin_tbl + angle * 2 + 1) * distance >> 12;
    if (x > box[0] && x < box[2] && z > box[1] && z < box[3]) {
        return 1;
    }
    return 0;
}
