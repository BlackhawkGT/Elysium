#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "flag_names.h"
#include "hit_record.h"
#include "object_functions.h"
#include "damaging_particle_work.h"
#include "effect_sprite.h"
#include "random.h"
#include "packet_tags.h"

/* 0x800F2544 */
void UpdateDamagingParticles(SceneObject *self)
{
    DamagingParticleWork *data = (DamagingParticleWork *)&self->matrix;
    DamagingParticle *particle;
    EffectSprite *packet;
    unsigned int k;
    int turnAmount;
    int verticalSpeed;
    uint32_t left;
    uint32_t right;
    uint32_t shade;
    int textureTop = 0x40;
    int textureBottom = 0x5f;
    switch (self->step) {
        case 0:
            particle = &data->particles[data->activeCount++];
            particle->state = 1;
            particle->position.x = self->position.components.x.parts.units;
            particle->position.y = self->position.components.y.parts.units;
            particle->position.z = self->position.components.z.parts.units;
            particle->heading = self->rotation.heading;
            particle->size = 16;
            particle->textureU = 0;
            particle->shade = 240;
            particle->verticalSpeed = -16;
            particle->forwardSpeed = -512;
            if (data->activeCount == 3) {
                self->step = 1;
            }
            break;
        case 1:
            if (data->activeCount == 0) {
                RemoveObject(self);
                return;
            }
            break;
    }
    particle = data->particles;
    packet = (EffectSprite *)g_nextEffectPacket;
    k = 2;
    do {
        if (particle->state != 0) {
            if (particle->size > 96) {
                particle->verticalSpeed += 16;
                particle->forwardSpeed += 4;
            }
            if (particle->size > 64 && particle->shade > 23) {
                particle->shade -= 24;
            }
            if (particle->state == 1 && (particle->hit.flags & HIT_BODY)) {
                turnAmount = (NEXT_RANDOM2() & 0xf) * 4 + 512;
                particle->heading += turnAmount * ((NEXT_RANDOM2() & 2) - 1);
                verticalSpeed = (NEXT_RANDOM2() & 0xf) * 4 + 192;
                particle->verticalSpeed = verticalSpeed * g_particleDriftDirections[NEXT_RANDOM2() & 3];
                particle->state = 2;
            }
            MoveShortPositionAtHeading(&particle->position.x, particle->heading, 0, particle->verticalSpeed,
                                       particle->forwardSpeed);
            if ((particle->size += 8) > 128) {
                particle->state = 0;
                data->activeCount--;
                particle++;
                continue;
            }
            particle->hit.flags = 0;
            particle->hit.x = self->position.components.x.parts.units;
            particle->hit.z = self->position.components.z.parts.units;
            if (particle->state == 1) {
                AddHitSphere(&particle->position.x, &particle->hit,
                             ((uint32_t)self->index << 24) | HIT_ARMOR | (particle->size >> 2), HIT_TOUCH | HIT_WATER);
            }
            shade = particle->shade;
            left = particle->textureU;
            right = left + 31;
            particle->textureU += 0x20;
            shade = shade | shade << 8 | shade << 16;
            packet->colorCode = shade | 0x2e000000;
            packet->xy = ((uint32_t)(uint16_t)particle->position.y << 16) | (uint16_t)particle->position.x;
            packet->z = (uint16_t)particle->position.z;
            packet->uv0Clut = (textureTop << 8) | 0x7c920000 | left;
            packet->uv1Tpage = (textureTop << 8) | 0x2f0000 | right;
            packet->uv2 = (textureBottom << 8) | left;
            packet->uv3 = (textureBottom << 8) | right;
            packet->sizeAngle = particle->size;
            packet->x3y3 = 0;
            FIEffectPlace(packet, (int)(particle - data->particles), 0); /* frame interpolation */
            packet++;
        }
        particle++;
    } while (k-- > 0);
    g_nextEffectPacket = (uint32_t *)packet;
}
