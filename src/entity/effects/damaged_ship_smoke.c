#include "angles.h"
#include "damaged_ship_smoke_attached.h"
#include "damaged_ship_smoke_work.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_dispatch.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F75D4 */
void DamagedShipSmoke_Init(Model *self)
{
    DamagedShipSmokeTrail *data;
    self->maxLife = 1;
    self->life = 1;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    data = &((DamagedShipSmokeModel *)self)->smoke.trail;
    ZeroWordRange(data, &((DamagedShipSmokeModel *)self)->smoke.trail.state.puffWidth);
    if (self->variant == 0) {
        *(uint32_t *)&self->velocity = 0;
        self->pitchSpeed = ((NEXT_RANDOM2() & 1) * 16) + 128;
        if ((NEXT_RANDOM2() & 1) != 0) {
            self->pitchSpeed = -self->pitchSpeed;
        }
        self->acceleration.x = (NEXT_RANDOM2() & 1) + 5;
        data->state.puffWidth = 64;
    } else {
        self->velocity.x = 0;
        self->pitchSpeed = 128;
        if ((self->index & 1) != 0) {
            *(int16_t *)&self->pitchSpeed = -128;
        }
        self->acceleration.x = 5;
        data->state.puffWidth = 128;
    }
    data->state.puffTimer = 6;
    data->state.drawHead = 1;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F7C30 */
void DamagedShipSmoke_FlyAndLeaveTrail(Model *self, PaddedShortVector *result)
{
    PaddedShortVector position;
    struct DamagedShipSmokePuff *puff;
    DamagedShipSmokeTrail *trail = &((DamagedShipSmokeModel *)self)->smoke.trail;
    self->velocity.y += 24;
    if (self->velocity.y > 384) {
        self->velocity.y = 384;
    }
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    if (self->step == 0) {
        switch (--trail->state.puffTimer) {
            case 0:
                puff = &trail->puffs[trail->state.nextPuff];
                if ((puff->flags & SMOKE_PUFF_IN_USE) == 0) {
                    puff->flags = SMOKE_PUFF_IN_USE | 1;
                    puff->verticalSpeed = 6;
                    puff->position.vector = position;
                    puff->position.components.angle = 0;
                    puff->width = trail->state.puffWidth;
                    trail->state.fade++;
                }
                trail->state.nextPuff = (trail->state.nextPuff + 1) & 7;
                trail->state.puffTimer = 6;
                break;
        }
        switch (self->variant) {
            case 1:
                trail->state.puffWidth -= 4;
                if (trail->state.puffWidth < 4) {
                    trail->state.drawHead = 0;
                    self->step = 1;
                }
                break;
            case 2:
                self->travelHeadingData.timer--;
                if (self->travelHeadingData.timer == 0) {
                    trail->state.drawHead = 0;
                    self->step = 1;
                }
                break;
        }
    } else {
        trail->state.drawHead = 0;
        trail->state.puffTimer--;
        if ((signed char)trail->state.fade <= 0) {
            RemoveModel(self);
            return;
        }
    }
    *result = position;
}

/* 0x800F4D1C */
int DamagedShipSmoke_GetAttachedPosition(Model *self, PaddedShortVector *position)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    EntityBody *ship;
    int handle = (signed char)self->spawn.settings.spawnSetting;

    if (handle) {
        ship = GetEntityByHandle(handle);
        if (!(ship->flags & ENTITY_ACTIVE) || ship->type != (signed char)self->spawn.settings.spawnSetting3)
            return -1;
        if (ship->spawnFlags & SPAWN_STAGE_TYPE) {
            *(ResidualVector *)position = MakeHeadingVectorXZ((short)(ship->rotation.heading + self->rotation.heading),
                                                              self->position.components.z.parts.units);
            position->x += ship->position.components.x.parts.units;
            position->y = ship->position.components.y.parts.units + self->position.components.y.parts.units;
            position->z += ship->position.components.z.parts.units;
        } else {
            return -1;
        }
    } else {
        *(ResidualVector *)position =
            MakeHeadingVectorXZ(self->rotation.heading, self->position.components.z.parts.units);
        position->y = self->position.components.y.parts.units;
    }
    return 0;
}

/* 0x800F79E4 */
void DamagedShipSmoke_UpdateAttachedTrail(Model *self, uint32_t *position)
{
    struct DamagedShipSmokePuff *puff;
    int detached;
    PaddedShortVector attachedPosition;
    DamagedShipSmokeTrail *trail = &((DamagedShipSmokeModel *)self)->smoke.trail;
    switch (self->step) {
        case 0:
            detached = DamagedShipSmoke_GetAttachedPosition(self, &attachedPosition);
            if (detached != 0) {
                trail->state.drawHead = 0;
                self->step = 1;
            }
            if (--trail->state.puffTimer == 0) {
                puff = &trail->puffs[trail->state.nextPuff];
                if ((puff->flags & SMOKE_PUFF_IN_USE) == 0) {
                    puff->flags = SMOKE_PUFF_IN_USE;
                    puff->verticalSpeed = 6;
                    puff->position.vector = attachedPosition;
                    puff->width = 48;
                    puff->position.components.angle = (short)((NEXT_RANDOM2() & 0x1f) << 5);
                    trail->state.fade++;
                }
                trail->state.nextPuff = trail->state.nextPuff + 1 & 7;
                trail->state.puffTimer = (NEXT_RANDOM2() & 1) + 6;
            }
            if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
                self->step = 2;
            }
            break;
        case 1:
            trail->state.drawHead = 0;
            trail->state.puffTimer--;
            if (trail->state.fade <= 0) {
                RemoveModel(self);
                return;
            }
            break;
        case 2:
            self->position.components.y.parts.units += 4;
            detached = DamagedShipSmoke_GetAttachedPosition(self, &attachedPosition);
            if (detached != 0) {
                trail->state.drawHead = 0;
                self->step = 1;
            }
            trail->state.puffTimer--;
            trail->state.puffWidth -= 4;
            if (trail->state.puffWidth < 4) {
                RemoveModel(self);
                return;
            }
            break;
    }
    /* A detached trail copies whatever was left on the stack. */
    *(PaddedShortVector *)position = attachedPosition;
}

extern ModelFunc g_damagedShipSmokeStates[];

/* 0x800F7598 */
void UpdateDamagedShipSmoke(Model *self)
{
    ENTITY_HANDLER(self, g_damagedShipSmokeStates, state)(self);
}

/* 0x800F772C */
void DamagedShipSmoke_UpdateAndDrawTrail(Model *self)
{
    PaddedShortVector screen;
    DamagedShipSmokePuff *puff;
    DamagedShipSmokeTrail *trail;
    DamagedShipSmokeFrame *frame;
    EffectSprite *packet;
    uint32_t frameIndex;
    unsigned int i;
    int u, v, uw, vw;

    trail = &((DamagedShipSmokeModel *)self)->smoke.trail;
    if (self->variant == 0)
        DamagedShipSmoke_UpdateAttachedTrail(self, (uint32_t *)&screen);
    else
        DamagedShipSmoke_FlyAndLeaveTrail(self, &screen);
    if (self->flags & ENTITY_ACTIVE) {
        packet = (EffectSprite *)g_nextEffectPacket;
        if (trail->state.drawHead != 0) {
            u = trail->state.textureOffset;
            packet->colorCode = 0x2e808080;
            uw = u + 0x1f;
            packet->xy =
                ((uint32_t)(uint16_t)screen.y << (g_mapScaleShift + 16)) | ((uint16_t)screen.x << g_mapScaleShift);
            packet->z = (uint16_t)screen.z << g_mapScaleShift;
            packet->uv0Clut = u | 0x7cd24000;
            packet->uv1Tpage = uw | 0x2f4000;
            packet->uv2 = u | 0x5f00;
            packet->uv3 = uw | 0x5f00;
            packet->sizeAngle = trail->state.puffWidth;
            packet->x3y3 = 0;
            packet++;
            trail->state.textureOffset += 32;
        }
        puff = trail->puffs;
        i = 7;
        do {
            if (puff->flags & SMOKE_PUFF_IN_USE) {
                frameIndex = puff->flags & 0x7f;
                puff->position.components.y -= puff->verticalSpeed;
                puff->verticalSpeed++;
                puff->width += self->acceleration.x;
                puff->position.components.angle += self->pitchSpeed;
                if (trail->state.puffTimer & 1) {
                    frameIndex++;
                    puff->flags = frameIndex | SMOKE_PUFF_IN_USE;
                    if (frameIndex == 8) {
                        puff->flags = 0;
                        trail->state.fade--;
                        puff++;
                        continue;
                    }
                }
                frame = &g_damagedShipSmokeFrames[frameIndex];
                u = frame->u;
                v = frame->v;
                uw = u + frame->size;
                vw = (v + frame->size) << 8;
                packet->colorCode = frame->color | 0x2e000000;
                packet->xy = ((uint32_t)(uint16_t)puff->position.components.y << (g_mapScaleShift + 16)) |
                             ((uint16_t)puff->position.components.x << g_mapScaleShift);
                packet->z = (uint16_t)puff->position.components.z << g_mapScaleShift;
                packet->uv0Clut = ((uint32_t)frame->clut << 16) | (v << 8) | u;
                packet->uv1Tpage = ((uint32_t)frame->texturePage << 16) | (v << 8) | uw;
                packet->uv2 = vw | u;
                packet->uv3 = vw | uw;
                packet->sizeAngle = ((uint32_t)puff->position.components.angle << 16) | (uint16_t)puff->width;
                packet->x3y3 = 0;
                FIEffectPlace(packet, (int)(puff - trail->puffs), 0); /* frame interpolation */
                packet++;
            }
            puff++;
        } while (i-- > 0);
        g_nextEffectPacket = (uint32_t *)packet;
    }
}
