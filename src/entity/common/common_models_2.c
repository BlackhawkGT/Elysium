#include "frame_counter.h"
#include "entity.h"
#include "effect_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_struct.h"
#include "weapon_functions.h"
#include "player.h"
#include "common_model_functions.h"
#include "player_status_particle_work.h"
#include "player_status_particles.h"
#include "effect_light.h"
#include "packet_tags.h"
#include "random.h"
#include "game_macros.h"
#include "flag_names.h"
#include "sound_names.h"

/* 0x800D1350 */
int PullPickupTowardPlayer(Model *pickup, struct DroppedPickupData *data)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Player *player = &g_player;
    int weaponIndex = player->currentSpecialWeapon;
    int level;
    if ((player->specialWeaponInUse & 2) != 0) {
        if (GetEntityDistance((EntityBody *)pickup, (EntityBody *)player) <= GetWeaponRange(player, weaponIndex)) {
            level = (signed char)player->weaponLevels[weaponIndex][4];
            if (level >= 3) {
                player->specialWeaponInUse ^= 2;
                pickup->position.coordinates = player->position.coordinates;
                pickup->previousPosition = player->position.coordinates;
            } else {
                MovePositionAtHeading(&pickup->position.coordinates,
                                      GetHeadingTo(&pickup->position.coordinates, &player->position.coordinates), 0, 0,
                                      (level + 1) * 128);
            }
            return 1;
        }
    }
    return 0;
}

/* 0x800D5C2C */
void DrawPlayerStatusParticles(void *self, PlayerStatusParticleWork *data, int side)
{
    Player *player = &g_player;
    EffectSprite *packet;
    signed char *bodyPoints;
    uint32_t color;
    uint32_t clut;
    uint32_t textureU;
    int i;
    int v;
    short collisionTop;
    if ((player->flags & ENTITY_VISIBLE) == 0) {
        return;
    }
    player->eyeFrame = 4;
    player->mouthFrame = 4;
    if (side != 0) {
        color = 0x2e282828;
        clut = 0x7dd10000;
    } else {
        color = 0x2e383838;
        clut = 0x7cd20000;
    }
    packet = (EffectSprite *)g_nextEffectPacket;
    bodyPoints = &g_statusParticleBodyPoints[(data->bodySet >> 1) * 16];
    for (i = 0; i < 15; i++) {
        v = bodyPoints[i];
        if (v < 0)
            break;
        collisionTop = player->collisionShape->maxY;
        if (collisionTop < -48 && (v == 10 || v == 13))
            break;
        if (collisionTop < -24 && (v == 11 || v == 14))
            break;
        textureU = ((g_frameCounter + i) & 7) << 5;
        packet->colorCode = color;
        packet->xy = *(uint32_t *)(player->partPositions + v);
        packet->z = (uint16_t)(player->partPositions + v)->z;
        packet->uv0Clut = clut | 0x4000 | textureU;
        packet->uv1Tpage = textureU + 0x1f | 0x2f4000;
        packet->uv2 = textureU | 0x5f00;
        packet->uv3 = textureU + 0x1f | 0x5f00;
        packet->sizeAngle = 48;
        packet->x3y3 = 0;
        FIEffectPlace(packet, v, 0); /* frame interpolation */
        packet++;
    }
    for (i = 0; i < data->count; i++) {
        v = data->particles[i].timeLeft;
        if (v != 0) {
            data->particles[i].x += (NEXT_RANDOM2() & 0xf) - 8;
            data->particles[i].y += -8 - (NEXT_RANDOM2() & 7);
            data->particles[i].z += (NEXT_RANDOM2() & 0xf) - 8;
            data->particles[i].timeLeft--;
        } else {
            data->particles[i].x = (NEXT_RANDOM2() & 0x3f) + player->position.components.x.parts.units - 32;
            data->particles[i].y = player->position.components.y.parts.units - (NEXT_RANDOM2() & 0x7f) - 32;
            data->particles[i].z = (NEXT_RANDOM2() & 0x3f) + player->position.components.z.parts.units - 32;
            data->particles[i].timeLeft = 11;
        }
        if (side != 0) {
            textureU = ((g_frameCounter + i) & 7) << 5;
            packet->colorCode = v * 0x30303 | 0x2e000000;
            packet->xy = *(uint32_t *)&data->particles[i];
            packet->z = (uint16_t)data->particles[i].z;
            packet->uv0Clut = textureU | 0x7c114000;
            packet->uv1Tpage = textureU + 0x1f | 0x2f4000;
            packet->uv2 = textureU | 0x5f00;
            packet->uv3 = textureU + 0x1f | 0x5f00;
            packet->sizeAngle = 48;
            packet->x3y3 = 0;
            FIEffectPlace(packet, 15 + i, v == 0); /* frame interpolation */
            packet++;
        } else {
            ((EffectLight *)packet)->color = v * 0x1010 | 0xf0000000;
            ((EffectLight *)packet)->outerColor = v * 0x40c | 0x22002060;
            FIEffectPlace(packet, i, v == 0); /* frame interpolation */
            FIEffectColorsJumped(packet, v == 11); /* frame interpolation */
            *(uint32_t *)&((EffectLight *)packet)->x = *(uint32_t *)&data->particles[i];
            *(uint32_t *)&((EffectLight *)packet)->z = (uint16_t)data->particles[i].z | 0x40000;
            *(uint32_t *)&((EffectLight *)packet)->innerSize = 0x10000;
            ((EffectLight *)packet)->arcShape = ((data->particles[i].timeLeft << 2) & 0x3f) << 16 | 0x4000;
            packet = (EffectSprite *)((EffectLight *)packet + 1);
        }
    }
    g_nextEffectPacket = (uint32_t *)packet;
    if (--data->soundTimer == 0) {
        data->soundTimer = 24;
        PlaySoundAtPlayer(SOUND_PLAYER_STATUS_PARTICLES);
    }
}
