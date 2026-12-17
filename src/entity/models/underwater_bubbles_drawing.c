#include "underwater_bubbles.h"
#include "player_struct.h"
#include "random.h"
#include "colors.h"
#include "packet_tags.h"
#include "effect_sprite.h"
#include "position_math_functions.h"

/* 0x800F0940 */
void DrawUnderwaterBubbles(Model *self, PuffCloud *puffs)
{
    short spawnPoint[3];
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    EffectSprite *packet;
    uint32_t color, textureLeft;
    uint32_t textureRight;
    int i;
    int newPuff;
    int lifetime;
    int value;
    i = NEXT_RANDOM2();
    switch (self->variant >> 6) {
        case 0:
            spawnPoint[0] = self->position.components.x.parts.units + (i & 0x1f) - 16;
            spawnPoint[1] = self->position.components.y.parts.units + (i >> 8 & 0x1f) - 16;
            spawnPoint[2] = self->position.components.z.parts.units + (i >> 16 & 0x1f) - 16;
            break;
        case 1:
            spawnPoint[0] =
                self->position.attachment.source.player->position.components.x.parts.units + (i & 0x1f) - 16;
            spawnPoint[1] =
                self->position.attachment.source.player->position.components.y.parts.units + (i >> 8 & 0x1f) - 16;
            spawnPoint[2] =
                self->position.attachment.source.player->position.components.z.parts.units + (i >> 16 & 0x1f) - 16;
            break;
        case 2:
            spawnPoint[0] =
                self->position.attachment.source.point[0] + self->position.attachment.xOffset + (i & 0x1f) - 16;
            spawnPoint[1] =
                self->position.attachment.source.point[1] + self->position.attachment.yOffset + (i >> 8 & 0x1f) - 16;
            spawnPoint[2] =
                self->position.attachment.source.point[2] + self->position.attachment.zOffset + (i >> 16 & 0x1f) - 16;
            break;
    }
    if (puffs->spawned < (signed char)self->spawn.settings.spawnSetting3) {
        newPuff = puffs->spawned;
        value = (signed char)self->spawn.settings.spawnSetting;
        lifetime = (signed char)self->spawn.settings.spawnSetting2;
        puffs->positions[newPuff].x = spawnPoint[0];
        puffs->positions[newPuff].y = spawnPoint[1];
        puffs->positions[newPuff].z = spawnPoint[2];
        puffs->positions[newPuff].life = lifetime;
        puffs->motions[newPuff].angles.pitch = (NEXT_RANDOM2() & 0x1ff) + self->rotation.pitch - 256;
        puffs->motions[newPuff].angles.heading = (NEXT_RANDOM2() & 0x1ff) + self->rotation.heading - 256;
        puffs->motions[newPuff].angles.roll = 0;
        puffs->motions[newPuff].size = (NEXT_RANDOM2() & value) + 1;
        puffs->spawned++;
        puffs->alive++;
        puffs->lastLifetime = lifetime;
    }
    packet = (EffectSprite *)g_nextEffectPacket;
    for (i = 0; i < puffs->spawned; i++) {
        if (puffs->positions[i].life <= 0) {
            if (puffs->positions[i].life == 0) {
                puffs->positions[i].life--;
                puffs->alive--;
            }
        } else {
            MoveShortPositionByRotation(&puffs->positions[i].x, &puffs->motions[i].angles, 0, 0, -self->velocity.z);
            value = NEXT_RANDOM2();
            puffs->positions[i].x += ((value & 0xff) - 128) >> 4;
            puffs->positions[i].y += ((value >> 8 & 0x3f) - 256) >> 4;
            puffs->positions[i].z += ((value >> 16 & 0xff) - 128) >> 4;
            if (puffs->positions[i].life < 8) {
                color = puffs->positions[i].life << 4;
                color = color | color << 8 | color << 16;
            } else {
                color = COLOR_NEUTRAL;
            }
            textureLeft = (puffs->positions[i].life & 3) << 5;
            textureRight = textureLeft + 0x1f;
            packet->colorCode = 0x2e000000 | color;
            packet->xy = *(uint32_t *)&puffs->positions[i].x;
            packet->z = (uint16_t)puffs->positions[i].z;
            packet->uv0Clut = textureLeft | 0x3cb8c000;
            packet->uv1Tpage = 0x2ec000 | textureRight;
            packet->uv2 = 0xdf00 | textureLeft;
            packet->uv3 = 0xdf00 | textureRight;
            packet->sizeAngle = puffs->motions[i].size;
            packet->x3y3 = 0;
            FIEffectPlace(packet, i, 0); /* frame interpolation */
            packet++;
            puffs->positions[i].life--;
        }
    }
    g_nextEffectPacket = (uint32_t *)packet;
}
