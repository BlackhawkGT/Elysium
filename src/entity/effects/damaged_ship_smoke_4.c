#include "damaged_ship_smoke_work.h"
#include "scene_entity_functions.h"
#include "effect_sprite.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"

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
