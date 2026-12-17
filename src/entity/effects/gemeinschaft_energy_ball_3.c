#include "ps1_libgte.h"
#include "effect_sprite.h"
#include "entity.h"
#include "game_functions.h"
#include "gemeinschaft_energy_ball_states.h"
#include "gemeinschaft_energy_ball_work.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "libgte.h"

/* 0x800F9DD4 */
void GemeinschaftEnergyBall_DrawSpriteRing(Model *self)
{
    signed char i;
    int radius;
    int cosine;
    uint16_t width;
    short x;
    short y;
    short z;
    EffectSprite *packet;
    GemeinschaftEnergyBallData *data = GEMEINSCHAFT_ENERGY_BALL_DATA(self);
    GemeinschaftEnergyBallWork *work = GEMEINSCHAFT_ENERGY_BALL_WORK(self);
    for (i = 0; i < 16; i++) {
        width = 48 - (i << 1);
        cosine = rcos(g_gemeinschaftEnergyBallRingAngles[i] + data->ringAngle);
        radius = work->ringRadius - 1;
        x = (cosine * radius >> g_gemeinschaftEnergyBallRingShifts[i]) + self->position.components.x.parts.units;
        y = (g_gemeinschaftEnergyBallRingHeights[i] << 4) * radius + self->position.components.y.parts.units;
        z = (rsin(g_gemeinschaftEnergyBallRingAngles[i] + data->ringAngle) * (work->ringRadius - 1) >>
             g_gemeinschaftEnergyBallRingShifts[i]) +
            self->position.components.z.parts.units;
        packet = (EffectSprite *)g_nextEffectPacket;
        packet->colorCode = data->colorCode;
        packet->xy = (uint32_t)(uint16_t)y << 16 | (uint16_t)x;
        packet->uv0Clut = 0x7d902020;
        packet->z = (uint16_t)z;
        packet->uv1Tpage = 0x2f203f;
        packet->uv2 = 0x3f20;
        packet->uv3 = 0x3f3f;
        packet->sizeAngle = width;
        packet->x3y3 = 0;
        g_nextEffectPacket = (uint32_t *)(packet + 1);
    }
    work->ringRadius++;
}
