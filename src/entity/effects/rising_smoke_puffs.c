#include "effect_sprite.h"
#include "entity.h"
#include "game_macros.h"
#include "packet_tags.h"
#include "rising_smoke_puffs.h"
#include "effect_functions.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "entity_dispatch.h"
#include "model_effect_state_dispatch.h"

/* 0x80100E84 */
uint8_t g_risingSmokePuffsFrameColumns[8] = { 0, 48, 96, 144, 0, 48, 96, 144 };

/* 0x800F5DE4 */
void RisingSmokePuffs_RiseAndDraw(Model *self)
{
    signed char i;
    uint32_t color;
    int age;
    uint16_t size;
    signed char frame;
    uint32_t texU;
    uint32_t texV;
    uint16_t texturePage;
    EffectSprite *packet;
    short timer;
    RisingSmokePuffWork *data = RISING_SMOKE_PUFF_WORK(self);
    for (i = 0; i < 8; i++) {
        if (data->timer[i] >= 0) {
            data->ageLeft[i]--;
            texturePage = 0x2E;
            if (data->timer[i] % 5 == 0) {
                data->shade[i]--;
            }
            if (data->riseSpeed[i] > 4 && data->timer[i] % 2 == 0) {
                data->riseSpeed[i]--;
            }
            color = (uint32_t)data->shade[i] << 16 | (uint32_t)data->shade[i] << 8 | (uint32_t)data->shade[i];
            age = 64 - data->ageLeft[i];
            frame = age >> 3;
            texU = g_risingSmokePuffsFrameColumns[frame];
            texV = (frame >= 4) ? 0x30 : 0;
            packet = (EffectSprite *)g_nextEffectPacket;
            g_nextEffectPacket = (uint32_t *)(packet + 1);
            FIEffectPlace(packet, i, data->timer[i] == 0); /* frame interpolation */
            packet->colorCode = color | 0x2E000000;
            packet->xy = (uint16_t)self->position.components.x.parts.units | ((uint32_t)data->height[i] << 16);
            packet->z = self->position.components.z.parts.units;
            packet->uv0Clut = texV << 8 | (EFFECT_SPRITE_PALETTE_BITS << 8) | texU;
            packet->uv1Tpage = (texturePage << 16) | (texV << 8) | (texU + 0x2F);
            packet->uv2 = (texV + 0x2F) << 8 | texU;
            packet->uv3 = (texV + 0x2F) << 8 | (texU + 0x2F);
            if (texU == 0 && texV == 0) {
                size = age * 32 + 48;
            } else {
                size = age * 8 + 48;
            }
            packet->sizeAngle = size;
            FIEffectSizeJumped(packet, age == 8); /* frame interpolation */
            packet->x3y3 = 0;
            data->height[i] -= data->riseSpeed[i];
            timer = data->timer[i];
            if ((uint8_t)timer == 60) {
                if (i == 7) {
                    self->state = 2;
                } else {
                    data->timer[i] = -2048;
                }
            } else {
                data->timer[i] = timer + 1;
            }
        } else {
            data->timer[i]++;
        }
    }
}

/* 0x800F5D68 */
void RisingSmokePuffs_Init(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    signed char i;
    RisingSmokePuffWork *data = RISING_SMOKE_PUFF_WORK(self);
    self->state = 1;
    data->phase = 0;
    for (i = 0; i < 8; i++) {
        int16_t height = self->position.components.y.parts.units;
        data->timer[i] = -(i * 4);
        data->height[i] = height;
        data->ageLeft[i] = 64;
        data->riseSpeed[i] = 24;
        data->shade[i] = 31;
    }
}

/* 0x800F5D2C */
void UpdateRisingSmokePuffs(Model *self)
{
    ENTITY_HANDLER(self, g_risingSmokePuffsStates, state)(self);
}
