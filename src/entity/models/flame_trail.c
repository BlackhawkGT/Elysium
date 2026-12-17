#include "frame_counter.h"
#include "entity.h"
#include "game_functions.h"
#include "owner_trail.h"
#include "angles.h"
#include "game_macros.h"
#include "game_globals.h"
#include "player_struct.h"
#include "flag_names.h"
#include "random.h"
#include "effect_sprite.h"
#include "packet_tags.h"
#include "effects_small.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800EEEA4 */
Model *SpawnFlameTrail(EntityBody *owner, uint8_t kind, const short *position)
{
    Model *child = CreateStageModel();
    if (child != 0) {
        child->flags = 1;
        child->type = 0x32;
        child->spawnFlags |= 2;
        child->variant = kind;
        if (kind != 0) {
            child->position.components.x.parts.units = position[0];
            child->position.components.y.parts.units = position[1];
            child->position.components.z.parts.units = position[2];
        }
        ((OwnerTrail *)&child->matrix)->owner = owner;
    }
    return child;
}

void FlameTrail_Update(Model *self);

/* 0x800EE684 */
void FlameTrail_Reset(Model *self)
{
    signed char i;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    OwnerTrail *trail = (OwnerTrail *)&self->matrix;
    self->state = 1;
    trail->count = 0;
    trail->done = 0;
    for (i = 0; i < 4; i++) {
        trail->rec[i].pos[0].x = 0;
        trail->rec[i].pos[0].y = 0;
        trail->rec[i].pos[0].z = 0;
        trail->rec[i].pos[1].x = 0;
        trail->rec[i].pos[1].y = 0;
        trail->rec[i].pos[1].z = 0;
    }
    FlameTrail_Update(self);
}

/* 0x800EE708 */
void FlameTrail_Update(Model *self)
{
    OwnerTrail *trail = (OwnerTrail *)&self->matrix;
    ResidualVector sideStep;
    PartPosition *partPosition;
    EffectSprite *packet;
    int floorY = 0;
    int age;
    int textureTop;
    int size;
    int textureLeft;
    uint32_t random;
    short steps;
    signed char i;
    signed char side;
    signed char frame;

    if (trail->owner == (EntityBody *)&g_player) {
        if (!(g_player.status & PLAYER_ON_HOT_FLOOR)) {
            trail->done = 1;
        }
    } else if ((signed char)trail->owner->flags == 0) {
        trail->done = 1;
    } else if (trail->owner->typeWorkWord != 0) {
        trail->done = 1;
    }
    if (trail->done == 0 && !(g_frameCounter & 1) && trail->count < 4) {
        trail->rec[trail->count].timer = 48;
        if (trail->owner == (EntityBody *)&g_player) {
            sideStep = MakeHeadingVectorXZ((int16_t)(trail->owner->rotation.heading + ANGLE_90), 2);
            trail->rec[trail->count].pos[0].w = sideStep.x;
            trail->rec[trail->count].pos[1].w = sideStep.z;
        } else {
            sideStep = MakeHeadingVectorXZ((int16_t)(trail->owner->rotation.heading + ANGLE_90), 8);
            trail->rec[trail->count].pos[0].w = sideStep.x;
            trail->rec[trail->count].pos[1].w = sideStep.z;
        }
        if (self->variant == 0) {
            if (trail->owner == (EntityBody *)&g_player) {
                floorY = GetEntityFloorHeight((EntityBody *)&g_player);
                for (side = 0; side < 2; side++) {
                    trail->rec[trail->count].pos[side].x = g_player.position.components.x.parts.units;
                    trail->rec[trail->count].pos[side].y = floorY;
                    trail->rec[trail->count].pos[side].z = g_player.position.components.z.parts.units;
                    trail->rec[trail->count].cnt = 0;
                }
            } else {
                partPosition = GetModelPartPosition(trail->owner, 3);
                for (side = 0; side < 2; side++) {
                    trail->rec[trail->count].pos[side].x = partPosition->x;
                    trail->rec[trail->count].pos[side].y = trail->owner->position.components.y.parts.units - 144;
                    trail->rec[trail->count].pos[side].z = partPosition->z;
                    trail->rec[trail->count].cnt = 0;
                }
            }
        } else if (trail->owner == (EntityBody *)&g_player) {
            for (side = 0; side < 2; side++) {
                trail->rec[trail->count].pos[side].x = g_player.position.components.x.parts.units;
                trail->rec[trail->count].pos[side].y = floorY;
                trail->rec[trail->count].pos[side].z = g_player.position.components.z.parts.units;
                trail->rec[trail->count].cnt = 0;
            }
        } else {
            for (side = 0; side < 2; side++) {
                trail->rec[trail->count].pos[side].x = self->position.components.x.parts.units;
                trail->rec[trail->count].pos[side].y = self->position.components.y.parts.units;
                trail->rec[trail->count].pos[side].z = self->position.components.z.parts.units;
                trail->rec[trail->count].cnt = 0;
            }
        }
        trail->count++;
    }

    i = 0;
    if (trail->count == 0) {
        self->state = 2;
        return;
    }
    for (; i < trail->count; i++) {
        steps = trail->rec[i].cnt;
        if ((char)steps == 20) {
            if (i == trail->count - 1) {
                self->state = 2;
                return;
            }
        } else {
            trail->rec[i].cnt = steps + 1;
            trail->rec[i].timer--;
            for (side = 0; side < 2; side++) {
                age = 64 - trail->rec[i].timer;
                frame = age >> 3;
                textureLeft = g_flameTrailDustFrames[frame];
                textureTop = (frame >= 4) ? 0x30 : 0;
                packet = (EffectSprite *)g_nextEffectPacket;
                g_nextEffectPacket += 10;
                FIEffectPlace(packet, 2 * i + side, 0); /* frame interpolation */
                packet->colorCode = 0x2e101080;
                packet->xy = (uint16_t)trail->rec[i].pos[side].x | (trail->rec[i].pos[side].y << 16);
                packet->z = trail->rec[i].pos[side].z;
                packet->uv0Clut = textureTop << 8 | EFFECT_SPRITE_PALETTE_BITS << 8 | textureLeft;
                packet->uv1Tpage = textureTop << 8 | (0x2e0000 | (textureLeft + 0x2f));
                packet->uv2 = ((textureTop + 0x2f) << 8) | textureLeft;
                packet->uv3 = ((textureTop + 0x2f) << 8) | (textureLeft + 0x2f);
                if (trail->owner == (EntityBody *)&g_player) {
                    size = (age * 4 + 64) * 5 >> 4;
                } else {
                    size = (age * 128 + 2048) >> 6;
                }
                packet->sizeAngle = size & 0xffff;
                packet->x3y3 = 0;
                if (trail->owner == (EntityBody *)&g_player) {
                    random = NEXT_RANDOM2();
                    if (side == 0) {
                        trail->rec[i].pos[0].x -= trail->rec[i].pos[0].w + ((random & 0xf) - 7);
                        trail->rec[i].pos[0].z -= trail->rec[i].pos[1].w + (((random >> 5) & 0xf) - 7);
                    } else {
                        trail->rec[i].pos[side].x += trail->rec[i].pos[0].w + ((random & 0xf) - 7);
                        trail->rec[i].pos[side].z += trail->rec[i].pos[1].w + (((random >> 5) & 0xf) - 7);
                    }
                } else {
                    random = NEXT_RANDOM2();
                    if (side == 0) {
                        trail->rec[i].pos[0].x -= trail->rec[i].pos[0].w + ((random & 0x1f) - 15);
                        trail->rec[i].pos[0].z -= trail->rec[i].pos[1].w + (((random >> 5) & 0x1f) - 15);
                    } else {
                        trail->rec[i].pos[side].x += trail->rec[i].pos[0].w + ((random & 0x1f) - 15);
                        trail->rec[i].pos[side].z += trail->rec[i].pos[1].w + (((random >> 5) & 0x1f) - 15);
                    }
                }
            }
        }
    }
}

extern ModelFunc g_flameTrailStates[];

/* 0x800EC7F8 */
void UpdateFlameTrail(Model *self)
{
    g_flameTrailStates[self->state](self);
}
