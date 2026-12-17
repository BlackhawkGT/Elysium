#include "angles.h"
#include "entity.h"
#include "flag_names.h"
#include "fingerii_energy_ball.h"
#include "fingerii_energy_ring.h"
#include "game_functions.h"
#include "game_globals.h"
#include "hit_record.h"
#include "packet_tags.h"
#include "player.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F5088 */
void UpdateFingeriiEnergyBall(SceneObject *self)
{
    EnergyBallWork *work;
    FingeriiEnergyBallData *data;
    HitRecord *hit;
    uint32_t *packet;
    int size;
    int i;

    work = &g_energyBallWork;
    data = FINGERII_ENERGY_BALL_DATA(self);
    hit = (HitRecord *)&data->hit;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_fingeriiEnergyBallVariantUpdates[self->variant](self);
    if (data->flags & FINGERII_ENERGY_BALL_DONE) {
        RemoveObject(self);
        return;
    }
    work->point.x = self->position.components.x.parts.units;
    work->point.y = self->position.components.y.parts.units;
    work->point.z = self->position.components.z.parts.units;
    size = g_fingeriiEnergyBallSizes[self->variant];
    if ((data->flags & FINGERII_ENERGY_BALL_NO_HIT_SPHERE) == 0) {
        AddHitSphere(&work->point.x, hit, self->index << 24 | HIT_CLASS_ENEMY_ATTACK | size >> 2,
                     (signed char)self->spawn.settings.spawnSetting << 1 | HIT_ATTACK);
    }
    data->flags &= ~(FINGERII_ENERGY_BALL_TOUCHED | FINGERII_ENERGY_BALL_HIT_WALL);
    hit->x = self->position.components.x.parts.units;
    hit->z = self->position.components.z.parts.units;
    hit->flags = 0;
    if (self->flags & ENTITY_VISIBLE) {
        work->tpageAndClut = data->tpageAndClut;
        work->textureCoords = g_fingeriiEnergyBallTextureCoords[self->variant];
        g_corner0Uv = g_corner1Uv = g_corner2Uv = g_corner3Uv = g_energyBallTextureUv;
        g_corner1U += g_energyBallTextureWidth;
        g_corner3U += g_energyBallTextureWidth;
        g_corner2V += g_energyBallTextureHeight;
        g_corner3V += g_energyBallTextureHeight;
        packet = g_nextEffectPacket;
        packet[1] = work->glowColor.word | 0x2e000000;
        packet[2] = (work->point.y << 16) | (uint16_t)work->point.x;
        packet[4] = work->point.z;
        packet[3] = g_corner0Uv | (g_energyBallClut << 16);
        packet[5] = g_corner1Uv | (g_energyBallTpage << 16);
        packet[7] = g_corner2Uv;
        packet[9] = g_corner3Uv;
        packet[6] = work->glowCornerY | (size & 0xffff);
        packet[8] = 0;
        packet += 10;
        for (i = 0; i < data->trailCount; i++) {
            size -= (signed char)self->spawn.settings.spawnSetting2;
            work->point.x += data->trail[i].x << 1;
            work->point.y += data->trail[i].y << 1;
            work->point.z += data->trail[i].z << 1;
            work->glowCornerY = (signed char)data->trail[i].frame << 23;
            work->glowColor.channels.red >>= 1;
            work->glowColor.channels.green >>= 1;
            work->glowColor.channels.blue >>= 1;
            packet[1] = work->glowColor.word | 0x2e000000;
            packet[2] = (work->point.y << 16) | (uint16_t)work->point.x;
            packet[4] = work->point.z;
            packet[3] = g_corner0Uv | (g_energyBallClut << 16);
            packet[5] = g_corner1Uv | (g_energyBallTpage << 16);
            packet[7] = g_corner2Uv;
            packet[9] = g_corner3Uv;
            packet[6] = work->glowCornerY | (size & 0xffff);
            packet[8] = 0;
            packet += 10;
        }
        g_nextEffectPacket = packet;
    }
    self->phase++;
    self->subPhase++;
}

/* 0x800F54D4 */
void FingeriiEnergyBall_HomeInOnPlayer(SceneObject *self)
{
    EnergyBallWork *work;
    FingeriiEnergyBallData *data;
    HitRecord *hit;
    Unit *burst;
    int i;

    work = &g_energyBallWork;
    data = FINGERII_ENERGY_BALL_DATA(self);
    hit = (HitRecord *)&data->hit;
    switch (self->state) {
        case 0:
            self->state = 1;
            self->step = 1;
            self->phase = NEXT_RANDOM2();
            self->rotation.pitch = self->rotation.heading = self->rotation.roll = 0;
            self->subPhase = 16;
            self->velocity.x = self->velocity.y = self->velocity.z = 0;
            self->airborne = 0;
            self->wasAirborne = 0;
            self->collisionShape = &g_fingeriiEnergyBallCollisionShapes[self->variant];
            self->previousPosition = self->position.coordinates;
            SAVE_PREVIOUS_FACING(self);
            ZeroWordRange(&self->data.words[1], &self->data.words[7]);
            data->fade = 32;
            data->trailCount = 4;
            hit->x = self->position.components.x.parts.units;
            hit->z = self->position.components.z.parts.units;
            hit->flags = 0;
            work->glowColor.word = 0;
            PlaySoundAt(SOUND_FINGERII_ENERGY_BALL, &self->position.coordinates);
            break;
        case 1:
            work->glowColor.word = 0;
            work->glowColor.channels.red = ((g_sinTable64[self->subPhase & 0x3f] >> 7) + 0x50) * (32 - data->fade) >> 5;
            work->glowColor.channels.green =
                ((g_cosTable64[self->subPhase >> 1 & 0x3f] >> 7) + 0x50) * (32 - data->fade) >> 5;
            work->glowColor.channels.blue = ((g_sinTable64[self->subPhase >> 2] >> 7) + 0x50) * (32 - data->fade) >> 5;
            if (self->step == 0) {
                data->flags |= FINGERII_ENERGY_BALL_NO_HIT_SPHERE | FINGERII_ENERGY_BALL_DONE;
                return;
            }
            self->step = 0;
            if (data->fade == 0) {
                self->state = 2;
                data->fade = 256;
            } else {
                data->fade--;
            }
            break;
        case 2:
            work->glowColor.word = 0;
            work->glowColor.channels.red = (g_sinTable64[self->subPhase & 0x3f] >> 7) + 0x50;
            work->glowColor.channels.green = (g_cosTable64[self->subPhase >> 1 & 0x3f] >> 7) + 0x50;
            work->glowColor.channels.blue = (g_sinTable64[self->subPhase >> 2] >> 7) + 0x50;
            work->aimPoint = g_player.position.coordinates;
            work->aimPoint.x.parts.units +=
                g_cosTable64[self->phase >> (signed char)self->spawn.settings.spawnSetting4 & 0x3f] >> 6;
            work->aimPoint.y.parts.units -= 128;
            work->aimPoint.z.parts.units +=
                g_sinTable64[self->phase >> (signed char)self->spawn.settings.spawnSetting4 & 0x3f] >> 6;
            self->rotation.heading =
                GetHeadingTo(&work->aimPoint, &self->position.coordinates) - ANGLE_180 & ANGLE_MASK;
            self->rotation.pitch = GetPitchTo(&work->aimPoint, &self->position.coordinates) & ANGLE_MASK;
            work->moveStep = RotateVectorYXZ(
                &self->rotation,
                g_sinTable64[self->phase >> (3 - (signed char)self->spawn.settings.spawnSetting4) & 0x3f] >> 5, 0,
                -192);
            self->position.components.x.value += work->moveStep.x;
            self->position.components.y.value += work->moveStep.y;
            self->position.components.z.value += work->moveStep.z;
            if (data->trailCount != 0) {
                self->acceleration.x = -(work->moveStep.x >> 16);
                self->acceleration.y = -(work->moveStep.y >> 16);
                self->acceleration.z = -(work->moveStep.z >> 16);
                for (i = data->trailCount - 1; i > 0; i--) {
                    data->trail[i] = data->trail[i - 1];
                    data->trail[i].frame = self->spawn.settings.spawnSetting3 - 1;
                    data->trail[i].frame -= i;
                }
                data->trail[0].x = self->acceleration.x;
                data->trail[0].y = self->acceleration.y;
                data->trail[0].z = self->acceleration.z;
                data->trail[0].frame = self->spawn.settings.spawnSetting3 - 1;
            }
            if (data->fade == 0) {
                self->state = 3;
                data->fade = 16;
            } else {
                data->fade--;
            }
            break;
        case 3:
            work->glowColor.word = 0;
            work->glowColor.channels.red = ((g_sinTable64[self->subPhase & 0x3f] >> 6) + 0x60) * data->fade >> 4;
            work->glowColor.channels.green = ((g_cosTable64[self->subPhase >> 1 & 0x3f] >> 6) + 0x60) * data->fade >> 4;
            work->glowColor.channels.blue = ((g_sinTable64[self->subPhase >> 2] >> 6) + 0x60) * data->fade >> 4;
            if (data->fade == 0) {
                data->flags |= FINGERII_ENERGY_BALL_NO_HIT_SPHERE | FINGERII_ENERGY_BALL_DONE;
            } else {
                data->fade--;
            }
            break;
    }
    work->glowCornerY = (signed char)self->spawn.settings.spawnSetting3 << 23;
    self->spawn.settings.spawnSetting3++;
    if (hit->flags & HIT_TOUCH) {
        data->flags |= FINGERII_ENERGY_BALL_TOUCHED | FINGERII_ENERGY_BALL_DONE;
    } else if (TestEntityMapCollision((EntityBody *)self) < 0) {
        data->flags |= FINGERII_ENERGY_BALL_HIT_WALL;
    }
    if (data->flags & FINGERII_ENERGY_BALL_TOUCHED) {
        burst = CreateStageUnit();
        if (burst != 0) {
            burst->flags = 3;
            burst->type = 0xd;
            burst->spawnFlags |= 2;
            burst->variant = 5;
            burst->position.x = self->position.components.x.parts.units;
            burst->position.y = self->position.components.y.parts.units;
            burst->position.z = self->position.components.z.parts.units;
            burst->spawn.spawnSettings = 0;
            *(signed char *)&burst->spawn.settings.spawnSetting4 = -0x18;
            FINGERII_ENERGY_RING_DATA(burst)->rotationX = (self->rotation.pitch - ANGLE_90 & ANGLE_MASK) >> 4;
            FINGERII_ENERGY_RING_DATA(burst)->rotationY =
                GetHeadingTo(&self->position.coordinates, &g_player.position.coordinates) >> 4;
            FINGERII_ENERGY_RING_DATA(burst)->rotationZ = 0;
            FINGERII_ENERGY_RING_DATA(burst)->spinSpeed = 0;
            FINGERII_ENERGY_RING_DATA(burst)->lifetime = 8;
            FINGERII_ENERGY_RING_DATA(burst)->growing = 0;
            FINGERII_ENERGY_RING_DATA(burst)->size = 40;
            FINGERII_ENERGY_RING_DATA(burst)->sizeStep = 20;
            FINGERII_ENERGY_RING_DATA(burst)->red = work->glowColor.channels.red << 1;
            FINGERII_ENERGY_RING_DATA(burst)->green = work->glowColor.channels.green << 1;
            FINGERII_ENERGY_RING_DATA(burst)->blue = work->glowColor.channels.blue << 1;
            FINGERII_ENERGY_RING_DATA(burst)->innerScale = 12;
            FINGERII_ENERGY_RING_DATA(burst)->blend = 12;
            FINGERII_ENERGY_RING_DATA(burst)->orderYXZ = 1;
        }
    } else if ((data->flags & FINGERII_ENERGY_BALL_HIT_WALL) && !(data->flags & FINGERII_ENERGY_BALL_NO_HIT_SPHERE)) {
        self->state = 3;
        data->fade = 16;
        data->flags |= FINGERII_ENERGY_BALL_NO_HIT_SPHERE;
    }
}
