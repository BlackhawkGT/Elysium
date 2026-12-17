#include "ps1_libgte.h"
#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "position_math_functions.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "leopordo_move_pattern.h"
#include "leopordo_steps.h"
#include "machine_functions.h"
#include "player.h"
#include "struct_copies.h"
#include "random.h"
#include "entity_allocators.h"

/* 0x800EE808 */
int Leopordo_GetGroundPitch(Actor *self, int searchFloor)
{
    uint32_t angle;
    int first;
    int second;
    int value;
    short spot[3];
    FloorSpot front;
    FloorSpot back;
    angle = self->rotation.heading;
    value = (angle >> 6) & 0x3f;
    spot[0] = (g_sinTable64[value] * -192 >> 12) + self->position.components.x.parts.units;
    spot[1] = self->position.components.y.parts.units;
    spot[2] = (g_cosTable64[value] * -192 >> 12) + self->position.components.z.parts.units;
    front = BonneTank_GetCellFloorPosition(self, spot, searchFloor);
    if ((front.needsFloorHeight & (searchFloor ^ 1)) != 0) {
        front.y = spot[1];
    }
    value = ((angle + ANGLE_180) >> 6) & 0x3f;
    spot[0] = (g_sinTable64[value] * -192 >> 12) + self->position.components.x.parts.units;
    spot[1] = self->position.components.y.parts.units;
    spot[2] = (g_cosTable64[value] * -192 >> 12) + self->position.components.z.parts.units;
    back = BonneTank_GetCellFloorPosition(self, spot, searchFloor);
    if ((back.needsFloorHeight & (searchFloor ^ 1)) != 0) {
        back.y = spot[1];
    }
    angle = 0;
    first = front.x - back.x;
    second = front.z - back.z;
    value = SquareRoot0(first * first + second * second);
    first = front.y;
    second = back.y;
    if (first > second) {
        angle = ratan2(first - second, value);
    }
    if (first < second) {
        angle = -ratan2(second - first, value);
    }
    angle &= 0xffff;
    if (front.needsFloorHeight != 0) {
        angle |= 0x80000000;
    }
    return angle;
}

extern void (*g_leopordoStates[])(Actor *);

/* 0x800ED240 */
void UpdateLeopordo(Actor *self)
{
    LeopordoMovePatternData *data;
    EntityStats *stats;
    uint8_t status;
    uint32_t noLockOn;
    short hitCenter[3];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    data = (LeopordoMovePatternData *)&self->data;
    g_leopordoStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    g_poseParts[1].heading += self->moveHeading;
    if ((data->actionFlags & TANK_RECOIL) != 0) {
        g_poseParts[0].pitch -= 16;
        data->actionFlags &= ~TANK_RECOIL;
    }
    UpdateAnimationRootTransform(self);
    if ((data->actionFlags & TANK_LOB_SHOT) != 0) {
        Leopordo_LobShotAtPlayer(self, data->moveSoundTimer);
    }
    if ((data->actionFlags & TANK_FIRE_SHOT) != 0) {
        FireLeopordoShotAtPlayer(self, data->timedMove);
    }
    data->actionFlags &= ~(TANK_LOB_SHOT | TANK_FIRE_SHOT);
    if ((self->flags & ENTITY_VISIBLE) == 0) {
        return;
    }
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    stats = g_entityStats[self->type] + self->variant;
    hitCenter[0] = self->position.components.x.parts.units;
    hitCenter[1] = self->position.components.y.parts.units - 128;
    hitCenter[2] = self->position.components.z.parts.units;
    status = data->actionFlags;
    noLockOn = ((status & TANK_NO_LOCK_ON) != 0) * HIT_NO_LOCK_ON;
    if ((status & TANK_NO_HIT_SPHERE) == 0) {
        if (self->life >= 0) {
            AddHitSphere(hitCenter, &data->hit,
                         (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                             stats->hitStrength << 9 | 0x30,
                         HIT_BODY);
        } else {
            AddHitSphere(hitCenter, &data->hit,
                         (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                             stats->hitStrength << 9 | 0x30,
                         HIT_TOUCH);
        }
        QueueCollisionProbe(self, 1, -1, stats->contactDamage | HIT_BODY);
    }
}

/* 0x800EF67C */
void SpawnTankTreadEffectsAt(int x, int y, int z)
{
    uint32_t zone;
    uint32_t seed;
    Unit *effect;
    EntityPosition point;
    point.x.parts.units = x;
    point.y.parts.units = y;
    point.z.parts.units = z;
    zone = GetMapCellZone(&point);
    if ((int)zone < 0) {
        zone = 1;
    }
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 3;
        effect->type = 0;
        effect->variant = 7;
        effect->spawnFlags |= 2;
        effect->position.x = x;
        effect->position.y = y;
        effect->position.z = z;
        effect->spawn.values.spawnValue = 160;
    }
    switch (zone) {
        case 0:
            effect = CreateStageUnit();
            if (effect != 0) {
                effect->flags = 1;
                effect->type = 1;
                effect->variant = 1;
                effect->spawnFlags |= 2;
                effect->position.x = x;
                effect->position.y = y;
                effect->position.z = z;
                seed = NEXT_RANDOM2();
                effect->extra.heading = (seed & 0x1f) << 7;
                *(uint32_t *)&effect->spawn.spawnSettings = 0xff409000;
            }
            break;
        case 1:
        case 4:
            effect = CreateCommonUnit();
            if (effect != 0) {
                effect->flags = 3;
                effect->type = 0;
                effect->variant = 6;
                effect->spawnFlags |= 2;
                effect->position.x = x;
                effect->position.y = y;
                effect->position.z = z;
                effect->spawn.values.spawnValue = 128;
                return;
            }
            break;
    }
}
