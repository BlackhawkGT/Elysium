#include "angles.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "models_misc.h"
#include "rotating_ice_blade_functions.h"
#include "scalar_types.h"
#include "callbacks_entity.h"
#include "object_model_numbers.h"
#include "player_struct.h"
#include "player.h"
#include "struct_copies.h"
#include "position_math_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800FECD0 */
int16_t g_rotatingIceBladeHitDistances[2] = { 120, 230 };

/* 0x800FECD4 */
int16_t g_rotatingIceBladeHitSizes[2] = { 80, 70 };

/* 0x800F9B68 */
void RotatingIceBlades_AddHitSpheres(Model *self)
{
    RotatingIceBladesData *data = ROTATING_ICE_BLADES_DATA(self);
    int angle;
    int i;
    short pos[3];
    angle = self->rotation.roll - ANGLE_90;
    for (i = 0; i < 2; i++) {
        pos[0] = self->position.components.x.parts.units;
        pos[1] = self->position.components.y.parts.units;
        pos[2] = self->position.components.z.parts.units;
        MoveShortPositionAtHeading(pos, self->rotation.heading,
                                   *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1) * g_rotatingIceBladeHitDistances[i] >>
                                       8,
                                   rcossin_tbl[(angle & ANGLE_MASK) * 2] * g_rotatingIceBladeHitDistances[i] >> 8, 0);
        AddHitSphere(pos, &data->hit,
                     ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) |
                         (short)(g_rotatingIceBladeHitSizes[i] >> 2),
                     (HIT_KNOCKDOWN | HIT_BODY | 8));
    }
}

/* 0x800F95B8 */
void RotatingIceBlades_Spin(Model *self)
{
    int bladeIndex;
    int cosine;
    int v;
    int sine;
    RotatingIceBladesData *hubData;
    RotatingIceBladesData *data;
    Model *hub;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    IceBladeScreenPoint t;
    IceBladeScreenPoint b;
    data = ROTATING_ICE_BLADES_DATA(self);
    switch (self->variant) {
        case 0:
            self->rotation.roll += 24;
            v = self->rotation.roll + ANGLE_45;
            cosine = g_sinCosPairs[v & ANGLE_MASK][1] * 240 >> 8;
            sine = g_sinCosPairs[v & ANGLE_MASK][0] * 240 >> 8;
            RotatingIceBlades_AddHitCapsule(self, cosine, sine);
            RotatingIceBlades_AddHitCapsule(self, sine, -cosine);
            return;
        case 1:
            bladeIndex = (signed char)self->spawn.settings.spawnSetting4;
            self->rotation.roll += 24;
            hubData = ROTATING_ICE_BLADES_DATA(data->hub);
            hubData->activeBlades &= ~(1 << bladeIndex);
            switch (self->step) {
                case 0:
                    v = data->hit.flags;
                    if ((v & (HIT_ATTACK | HIT_FROM_PLAYER)) != 0) {
                        v &= HIT_DAMAGE;
                        self->life -= v;
                        if (self->phase == 0 && self->life < 20) {
                            self->phase++;
                            AttachEntityModelVariant(self, g_rotatingIceBladesDamagedModel);
                        }
                        if (self->life < 0) {
                            self->step++;
                            self->flags ^= ENTITY_VISIBLE;
                            self->phase = 0;
                            self->targetZData.countdown = 180;
                            PlaySoundAt(SOUND_ICE_BLADE_SHATTER, &self->position.coordinates);
                            v = 0;
                            do {
                                hub = CreateStageModel();
                                if (hub != 0) {
                                    hub->flags = 1;
                                    hub->type = self->type;
                                    hub->subtype = self->subtype;
                                    hub->variant = 3;
                                    hub->spawn.settings.spawnSetting = v;
                                    hub->position = self->position;
                                    COPY_FACING(hub->rotation, self->rotation);
                                }
                                v++;
                            } while (v < 6);
                        }
                    }
                    data->hit.flags = 0;
                    data->hit.x = self->previousPosition.x.parts.units;
                    data->hit.z = self->previousPosition.z.parts.units;
                    RotatingIceBlades_AddHitSpheres(self);
                    hubData->activeBlades |= 1 << (signed char)self->spawn.settings.spawnSetting4;
                    return;
                case 1:
                    if (--self->targetZData.countdown == 0) {
                        self->step++;
                        self->flags ^= ENTITY_VISIBLE;
                        self->tint = 0;
                    }
                    return;
                case 2:
                    v = ++self->targetZData.countdown;
                    if (v == 16) {
                        self->step = 0;
                        self->life = self->maxLife;
                        AttachEntityModelVariant(self, g_rotatingIceBladesModel);
                    }
                    self->tint = v | (v << 5) | (v << 10);
                    return;
            }
            break;
        case 2:
            hub = data->hub;
            hubData = ROTATING_ICE_BLADES_DATA(hub);
            t.y = hub->position.coordinates.y.parts.units;
            b.y = g_player.position.coordinates.y.parts.units - 90;
            v = hub->position.coordinates.y.parts.units;
            v -= b.y;
            if ((uint16_t)(v + 256) <= 512) {
                if ((hub->rotation.heading & 0x400) == 0) {
                    t.x = g_player.position.coordinates.x.parts.units;
                    b.x = hub->position.coordinates.x.parts.units;
                } else {
                    t.x = hub->position.coordinates.z.parts.units;
                    b.x = g_player.position.coordinates.z.parts.units;
                }
                if ((uint16_t)(t.x - b.x + 256) <= 512) {
                    v = GetAngleTo2D((short *)&b, (short *)&t) - hub->rotation.roll;
                    v += ANGLE_45;
                    v >>= 10;
                    v &= 3;
                    if (((signed char)hubData->activeBlades >> v) & 1) {
                        if ((self->rotation.heading & 0x400) == 0) {
                            self->position.coordinates.x.parts.units = g_player.position.coordinates.x.parts.units;
                            self->position.coordinates.y.parts.units = g_player.position.coordinates.y.parts.units;
                        } else {
                            self->position.coordinates.z.parts.units = g_player.position.coordinates.z.parts.units;
                            self->position.coordinates.y.parts.units = g_player.position.coordinates.y.parts.units;
                        }
                        QueueCollisionProbe(self, 0, 0, 0);
                        return;
                    }
                }
            }
            break;
        case 3:
            v = self->velocity.y;
            v += 64;
            self->velocity.y = v;
            self->position.coordinates.y.value += (uint32_t)v << 12;
            if (TestEntityMapCollision((EntityBody *)self) < 0) {
                self->flags &= ~ENTITY_VISIBLE;
                self->state++;
            }
            break;
    }
}
