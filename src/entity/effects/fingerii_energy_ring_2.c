#include "effect_sprite.h"
#include "entity.h"
#include "packet_tags.h"
#include "rising_puff_sprites.h"
#include "scene_entity_functions.h"

/* 0x800F96DC */
void StartRisingPuffsWhenVisible(Unit *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    RisingPuffData *puffs = RISING_PUFF_DATA(self);
    signed char i;
    if (IsPointHiddenFromCamera(self) == 0) {
        self->state = 1;
        for (i = 0; i < 4; i++) {
            puffs->heights[i] = self->position.y - g_risingPuffStartHeights[i];
            puffs->delays[i] = g_risingPuffStartTimers[i];
            puffs->frames[i] = g_risingPuffStartFramesLeft[i];
        }
        DrawRisingPuffSprites(self);
    }
}

/* 0x800F97A0 */
void DrawRisingPuffSprites(Unit *self)
{
    RisingPuffData *puffs;
    signed char i;
    int age, size;
    signed char frame;
    uint32_t textureU, textureV;
    EffectSprite *packet;

    puffs = RISING_PUFF_DATA(self);
    i = 0;
    if (IsPointHiddenFromCamera(self)) {
        self->state = 0;
        return;
    }
    for (; i < 4; i++) {
        if (puffs->delays[i] >= 0) {
            puffs->frames[i]--;
            age = 64 - puffs->frames[i];
            frame = age >> 3;
            textureU = g_risingPuffTextureU[frame];
            textureV = frame >= 4 ? 0x30 : 0;
            packet = (EffectSprite *)g_nextEffectPacket;
            FIEffectPlace(packet, i, puffs->delays[i] == 0); /* frame interpolation */
            g_nextEffectPacket += sizeof(EffectSprite) / sizeof(uint32_t);
            packet->colorCode = 0x2e101010;
            packet->xy = (uint16_t)self->position.x | (uint32_t)puffs->heights[i] << 16;
            packet->z = self->position.z;
            packet->uv0Clut = (textureV << 8) | 0x7c910000 | textureU;
            packet->uv1Tpage = (textureV << 8) | (0x2e0000 | (textureU + 0x2f));
            packet->uv2 = (textureV + 0x2f) << 8 | textureU;
            packet->uv3 = (textureV + 0x2f) << 8 | (textureU + 0x2f);
            if (textureU == 0 && textureV == 0)
                size = age * 8 + 48;
            else
                size = age * 2 + 48;
            packet->sizeAngle = size & 0xffff;
            packet->x3y3 = 0;
            puffs->heights[i] -= 8;
            /* The delay byte is read again, unsigned, for this test. */
            if ((puffs->delays[i] & 0xff) == 20) {
                puffs->heights[i] = self->position.y;
                puffs->delays[i] = 0;
                puffs->frames[i] = 64;
            } else {
                puffs->delays[i]++;
            }
        } else {
            puffs->delays[i]++;
        }
    }
}
