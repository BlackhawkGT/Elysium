#include "dust_puff_work.h"
#include "entity.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "math_macros.h"

void RemoveUnit(void *object);
/* Called without a prototype, so it is declared as returning int. */
int MoveShortPositionAtHeading(short *position, unsigned int heading, int localX, int localY, int localZ);

/* 0x800D8F38 */
void DustPuff_DriftAndFade(Unit *self, DustPuffWork *work)
{
    int frameU;
    int frameV;
    uint32_t color;
    uint32_t dimColor;
    uint32_t tint;
    int size;
    short age;
    uint32_t *packet;

    if (self->step == 0) {
        age = work->age;
        frameU = (age & 3) * 0x30;
        frameV = ((age >> 2) & 1) * 0x30;
        if (age > 2) {
            self->step++;
        }
    } else if (work->age & 1) {
        frameU = 0x90;
        frameV = 0;
    } else {
        frameU = 0;
        frameV = 0x30;
    }
    color = ((work->lifetime - ABS(work->lifetime - work->age * 2)) * 0xc0) / work->lifetime;
    size = work->settings->widthGrowth * work->age / work->lifetime + 16;
    dimColor = (color * 3) >> 2;
    tint = work->settings->primaryColor;
    color = ((color * (tint & 0xff) >> 8) & 0xff) | (color * ((tint >> 8) & 0xff) & 0xff00) |
            (((color * ((tint >> 16) & 0xff) >> 8) & 0xff) << 16);
    tint = work->settings->secondaryColor;
    dimColor = ((dimColor * (tint & 0xff) >> 8) & 0xff) | (dimColor * ((tint >> 8) & 0xff) & 0xff00) |
               (((dimColor * ((tint >> 16) & 0xff) >> 8) & 0xff) << 16);
    if (work->age < work->lifetime) {
        work->forwardSpeed -= work->speedStep;
        MoveShortPositionAtHeading(&self->position.x, (uint16_t)self->spawn.values.spawnValue, work->xSpeed,
                                   work->ySpeed, -work->forwardSpeed);
        packet = g_nextEffectPacket;
        if (color != 0) {
            packet[1] = color | 0x2e000000;
            packet[2] = *(uint32_t *)&self->position.x;
            packet[4] = self->position.z;
            packet[3] = frameV << 8 | EFFECT_SPRITE_PALETTE_BITS << 8 | frameU;
            packet[5] = frameV << 8 | 0x2e0000 | (frameU + 0x2f);
            packet[7] = (frameV + 0x2f) << 8 | frameU;
            packet[9] = (frameV + 0x2f) << 8 | (frameU + 0x2f);
            packet[6] = ((work->age * 64) & 0xfff) << 16 | size;
            packet[8] = 0;
            packet += 10;
        }
        if (dimColor != 0) {
            packet[1] = dimColor | 0x2e000000;
            packet[2] = *(uint32_t *)&self->position.x;
            packet[4] = self->position.z;
            packet[3] = frameV << 8 | EFFECT_SPRITE_PALETTE_BITS << 8 | frameU;
            packet[5] = frameV << 8 | 0x4e0000 | (frameU + 0x2f);
            packet[7] = (frameV + 0x2f) << 8 | frameU;
            packet[9] = (frameV + 0x2f) << 8 | (frameU + 0x2f);
            packet[6] = ((work->age * 64) & 0xfff) << 16 | size;
            packet[8] = 0;
            packet += 10;
        }
        g_nextEffectPacket = packet;
        work->age++;
    } else {
        RemoveUnit(self);
    }
}
