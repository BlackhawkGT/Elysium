#include "drill_bon_steps.h"
#include "entity.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "hit_record.h"
#include "hover_gustaff.h"
#include "struct_copies.h"
#include "boss_functions.h"
#include "actor_animation_status.h"
#include "sound_names.h"
#include "audio_functions.h"
#include "model_part_transform_views.h"

extern void (*g_drillBonSaulKadaRuinsBVariant1Steps[])(struct Actor *self);

/* 0x800EAA68 */
void DrillBon_SaulKadaRuinsB_Variant1_RunStep(Actor *self)
{
    EntityStats *stats;
    HoverGustaffData *data;
    HitRecord *secondHit;
    PaddedShortVector point;
    PaddedShortVector center;
    data = (HoverGustaffData *)&self->data;
    stats = g_entityStats[self->type] + self->subtype;
    if (self->life <= 0) {
        data->statusData.bytes.statusLow |= HOVER_GUSTAFF_CHASES_PLAYER;
    }
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0 && (data->statusData.bytes.statusLow & 2) == 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (AddEntityLife(self, -(int)(data->hit.flags & HIT_DAMAGE)) == 0) {
            if (self->step == 3) {
                g_actors[data->target].spawn.settings.spawnSetting4 &= 0xf3;
            }
            data->statusData.bytes.statusLow = data->statusData.bytes.statusLow & 0xd6 | 2;
            self->step = 2;
            self->phase = 0;
            PlaySoundPanned(0x22f, 0, 0);
        }
    }
    g_drillBonSaulKadaRuinsBVariant1Steps[self->step](self);
    data->hit.x = data->secondHit.x = self->previousPosition.x.parts.units;
    data->hit.z = data->secondHit.z = self->previousPosition.z.parts.units;
    secondHit = &data->secondHit;
    data->secondHit.flags = 0;
    data->hit.flags = 0;
    point.x = 0;
    point.y = 32;
    point.z = -224;
    TransformPointByModelPart(self, 1, &point, &center);
    AddHitSphere(&center.x, &data->hit,
                 (self->index << 24) | (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF) |
                     0x19,
                 stats->contactDamage | HIT_BODY);
    point.x = 64;
    point.y = -64;
    point.z = 0;
    TransformPointByModelPart(self, 0, &point, &center);
    AddHitSphere(&center.x, secondHit,
                 (self->index << 24) | (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF) |
                     0x0f,
                 stats->contactDamage | HIT_ARMOR);
    point.y = point.x = -64;
    point.z = 0;
    TransformPointByModelPart(self, 0, &point, &center);
    AddHitSphere(&center.x, secondHit,
                 (self->index << 24) | (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF) |
                     0x0f,
                 stats->contactDamage | HIT_ARMOR);
    point.x = 0;
    point.y = -64;
    point.z = 64;
    TransformPointByModelPart(self, 0, &point, &center);
    AddHitSphere(&center.x, secondHit,
                 (self->index << 24) | (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF) |
                     0x0f,
                 stats->contactDamage | HIT_ARMOR);
    point.x = 0;
    point.y = -64;
    point.z = -88;
    TransformPointByModelPart(self, 0, &point, &center);
    AddHitSphere(&center.x, secondHit,
                 (self->index << 24) | (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF) |
                     0x19,
                 stats->contactDamage | HIT_ARMOR);
    point.x = 0;
    point.y = -64;
    point.z = 0;
    TransformPointByModelPart(self, 7, &point, &center);
    AddHitSphere(&center.x, secondHit,
                 (self->index << 24) | (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF) |
                     0x28,
                 stats->contactDamage | HIT_ARMOR);
}

/* 0x800EEF64 */
void DrillBon_RecoverFromFall(Actor *self)
{
    EntityPosition savedPosition;
    short floorHeight;
    DrillBonData *data = DRILL_BON_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 21;
            self->phase++;
            break;
        case 1:
            if (self->animationFrame > 2) {
                if (data->status & DRILL_BON_SINKING) {
                    self->velocity.y = 325;
                    self->acceleration.y = 23;
                } else {
                    self->velocity.y = 152;
                    self->acceleration.y = 8;
                }
                self->phase++;
            }
            break;
        case 2:
            self->velocity.y -= self->acceleration.y;
            MoveEntityLocal((EntityBody *)self, 0, -self->velocity.y, 0);
            savedPosition = self->position.coordinates;
            self->position.components.y.parts.units -= 512;
            floorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.coordinates = savedPosition;
            if (self->position.components.y.parts.units < floorHeight - 59) {
                self->acceleration.y = 64;
                self->velocity.y = 512;
                self->phase++;
            }
            break;
        case 3:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                data->status &= ~DRILL_BON_SINKING;
                data->flags &= ~DRILL_BON_BURNING;
                self->position.components.y.parts.units -= 133;
                self->animation = 1;
                self->collisionShape = &g_drillBonCollisionShape;
                self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self) - 192;
                data->status = 1;
                self->phase++;
            }
            break;
        case 4:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
                    if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) > 1280) {
                        data->flags &= ~DRILL_BON_LIFTED;
                        data->hoverWave = 0;
                        self->step = 7;
                        self->phase = 0;
                        self->subPhase = 0;
                        data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                            self->position.components.y.parts.units;
                    } else {
                        data->flags &= ~(DRILL_BON_LIFTED | DRILL_BON_ALERTED);
                        self->animation = 0;
                        data->hoverWave = 0;
                        self->step = 0;
                        self->phase = 0;
                        self->subPhase = 0;
                        data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                            self->position.components.y.parts.units;
                    }
                } else {
                    data->flags &= ~DRILL_BON_LIFTED;
                    data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                        self->position.components.y.parts.units;
                    self->phase = 0;
                    self->subPhase = 0;
                    if ((int16_t)self->maxLife / 2 < self->life) {
                        self->step = 6;
                        data->status |= DRILL_BON_SKIP_ARM_LAUNCH;
                    } else {
                        self->step = 8;
                    }
                }
            }
            break;
    }
}
