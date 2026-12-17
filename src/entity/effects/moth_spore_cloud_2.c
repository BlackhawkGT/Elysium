#include "entity.h"
#include "hit_record.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "effect_functions.h"
#include "game_functions.h"
#include "entity_dispatch.h"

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
