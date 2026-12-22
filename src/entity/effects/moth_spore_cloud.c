#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_dispatch.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "main_resource_sound_dispatch.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "struct_copies.h"
#include "world_functions.h"

typedef struct PositionCopy {
    uint32_t x, y, z;
} PositionCopy;

typedef struct SporePuff {
    short x, y, z;
    union {
        uint16_t word;
        char speedAndFrame;
    } frame;
} SporePuff;

typedef struct MothSporeCloudWork {
    HitRecord hit;
    struct EntityBody *touchedEntity;
    uint16_t collisionRadius, collisionHeight;
    SporePuff puffs[10];
} MothSporeCloudWork;

/* 0x800F7138 */
void MothSporeCloud_Init(Model *self)
{
    uint16_t speed;
    signed char i;
    MothSporeCloudWork *work = (MothSporeCloudWork *)&self->mapCollision;
    i = 0;
    do {
        if (i == 0) {
            work->puffs[0].x = self->position.components.x.parts.units;
            work->puffs[0].y = self->position.components.y.parts.units;
            work->puffs[0].z = self->position.components.z.parts.units;
            work->puffs[0].frame.word = 0;
        } else {
            work->puffs[i].x = (NEXT_RANDOM2() & 0x3f) + self->position.components.x.parts.units - 32;
            work->puffs[i].y = (NEXT_RANDOM2() & 0x7f) + self->position.components.y.parts.units - 32;
            work->puffs[i].z = (NEXT_RANDOM2() & 0x3f) + self->position.components.z.parts.units - 32;
            /* Drift speed in the high four bits, the starting sprite frame in the low four. */
            work->puffs[i].frame.word = ((NEXT_RANDOM2() & 0xf) << 4) | i;
        }
        i++;
    } while (i < 10);
    self->state++;
    speed = (uint16_t)(NEXT_RANDOM2() & 0x7f) - 447;
    self->velocity.y = 0;
    self->acceleration.z = 6;
    self->velocity.z = speed;
    self->acceleration.y = 8;
}

/* 0x800F72B0 */
void MothSporeCloud_SpreadOut(Model *self)
{
    MothSporeCloudWork *work;
    signed char i;
    PositionCopy position;
    work = (MothSporeCloudWork *)&self->mapCollision;
    *(PositionCopy *)&self->previousPosition = *(PositionCopy *)&self->position;
    SAVE_PREVIOUS_FACING(self);
    position = *(PositionCopy *)&self->position;
    i = 0;
    do {
        self->position.components.x.parts.units = work->puffs[i].x;
        self->position.components.y.parts.units = work->puffs[i].y;
        self->position.components.z.parts.units = work->puffs[i].z;
        if (i / 2 != 0) {
            self->velocity.x = (work->puffs[i].frame.speedAndFrame >> 4) & 0xfu;
        } else {
            self->velocity.x = -((work->puffs[i].frame.speedAndFrame >> 4) & 0xfu);
        }
        MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
        work->puffs[i].x = self->position.components.x.parts.units;
        work->puffs[i].y = self->position.components.y.parts.units;
        work->puffs[i].z = self->position.components.z.parts.units;
        i++;
    } while (i < 10);
    if (self->velocity.z < 0) {
        self->velocity.z += self->acceleration.z;
    } else {
        self->velocity.z = 0;
        self->state = 2;
    }
    if (g_frameCounter & 1)
        self->velocity.y += self->acceleration.y;
    MothSporeCloud_DrawCyclingSprites(self);
    work->hit.x = self->previousPosition.x.parts.units;
    work->hit.z = self->previousPosition.z.parts.units;
    work->hit.flags = 0;
    AddHitSphere(&work->puffs[0].x, &work->hit, ((uint32_t)self->index << 24) | 0x600019, 0x104000);
    self->position.components.x.parts.units = work->puffs[0].x;
    self->position.components.y.parts.units = work->puffs[0].y;
    self->position.components.z.parts.units = work->puffs[0].z;
}

/* 0x800F74C8 */
void MothSporeCloud_DrawCyclingSprites(Model *self)
{
    SpritePacket *packet;
    uint32_t nextFrame;
    uint16_t frameData;
    signed char i;
    uint32_t frame;
    MothSporeCloudWork *work;

    i = 0;
    packet = (SpritePacket *)g_nextEffectPacket;
    work = (MothSporeCloudWork *)&self->mapCollision;
    do {
        frameData = work->puffs[i].frame.word;
        nextFrame = frameData & 0xf;
        frame = nextFrame;
        if (nextFrame != 0) {
            nextFrame--;
            work->puffs[i].frame.word = frameData & 0xf0 | nextFrame;
        } else {
            nextFrame = 9;
            work->puffs[i].frame.word = frameData & 0xf0 | nextFrame;
        }
        packet->code = frame * 0x1010 | 0xf0002060;
        packet->clut = frame * 0x40c | 0x22002060;
        FIEffectColorsJumped(packet, frame == 9); /* frame interpolation */
        packet->xy0 = *(uint32_t *)&work->puffs[i].x;
        packet->xy1 = work->puffs[i].z & 0xffff | 0x40000;
        packet->wh = 0;
        packet->tag = ((nextFrame << 2) & 0x3f) << 16 | 0x4000;
        packet++;
        i++;
    } while (i < 10);
    g_nextEffectPacket = (uint32_t *)packet;
}

extern ModelFunc g_mothSporeCloudStates[];

/* 0x800F70FC */
void UpdateMothSporeCloud(Model *self)
{
    ENTITY_HANDLER(self, g_mothSporeCloudStates, state)(self);
}
