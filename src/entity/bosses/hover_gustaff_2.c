#include "angles.h"
#include "attached_flame_work.h"
#include "boss_functions.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hangekal.h"
#include "hover_gustaff.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "hover_gustaff_steps.h"
#include "sound_names.h"
#include "main_tables.h"
#include "model_part_transform_views.h"

/* 0x800F26C8 */
void AimHoverGustaffPartAtPlayer(Actor *self, short *localPoint, int part, int aimMode)
{
    struct {
        union {
            EntityPosition coordinates;
            LongVector value;
        } pos;
        union {
            EntityPosition coordinates;
            LongVector value;
        } vec;
        short out[4];
    } points;
    int delta;
    int step;
    int angle;
    points.pos.coordinates = g_player.position.coordinates;
    points.pos.coordinates.y.parts.units -= 90;
    TransformPointByModelPart(self, part, localPoint, points.out);
    points.vec.coordinates.x.value = points.out[0] << 16;
    points.vec.coordinates.y.value = points.out[1] << 16;
    points.vec.coordinates.z.value = points.out[2] << 16;
    if (aimMode != 1) {
        delta = ShortestAngleDelta12(self->rotation.pitch,
                                     (short)(ANGLE_180 - GetPitchTo(&points.pos.coordinates, &points.vec.coordinates)));
        if (delta >= 16) {
            self->rotation.pitch += 16;
        } else if (delta <= -16) {
            self->rotation.pitch -= 16;
        } else {
            self->rotation.pitch += (short)delta;
        }
    }
    step = 64;
    if (aimMode == 2)
        step = 24;
    angle = (int)GetHeadingTo(&points.pos.coordinates, &points.vec.coordinates);
    delta = ShortestAngleDelta12(self->rotation.heading, (short)angle);
    if (delta >= step) {
        self->rotation.heading += (short)step;
    } else if (delta <= -step) {
        self->rotation.heading -= (short)step;
    } else {
        self->rotation.heading += (short)delta;
    }
}

/* 0x800ED8AC */
signed char HoverGustaff_ApproachTarget(Actor *self)
{
    int heading;
    HoverGustaffData *data = (HoverGustaffData *)&self->data;
    if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_actors[data->target].position.coordinates, 64) != 0) {
        self->rotation.heading =
            GetHeadingTo(&g_actors[data->target].position.coordinates, &self->position.coordinates);
        if (GetDistanceXZ(&self->position.coordinates, &g_actors[data->target].position.coordinates) < 224) {
            self->step = 3;
            self->phase = 0;
            self->animation = 25;
            g_actors[data->target].spawn.settings.spawnSetting4 = 8;
            data->savedHeadingData.heading.savedHeading = self->rotation.heading;
        }
        return 0;
    }
    heading = GetHeadingTo(&g_actors[data->target].position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 32);
    if (self->velocity.z < -160) {
        self->velocity.z += 4;
        MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
        MoveEntityWithMapCollision((struct EntityBody *)self);
    } else {
        self->velocity.z = -160;
    }
    return 1;
}

/* 0x800F2124 */
void HoverGustaff_SetHitSpheres(Actor *self)
{
    HoverGustaffData *data;
    EntityStats *stats;
    struct {
        PaddedShortVector local;
        PaddedShortVector world;
    } points;
    data = (HoverGustaffData *)&self->data;
    stats = g_entityStats[self->type] + self->variant;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    data->secondHit.x = self->previousPosition.x.parts.units;
    data->secondHit.z = self->previousPosition.z.parts.units;
    data->secondHit.flags = 0;
    points.local.x = 0;
    points.local.y = 0;
    points.local.z = 0;
    TransformPointByModelPart(self, 0, &points.local, &points.world);
    AddHitSphere(
        &points.world.x, &data->hit,
        (((uint32_t)self->index << 24) | ((((uint32_t)stats->hitStrength << 9) | HIT_CLASS_ENEMY) & 0x00FFFFFF)) | 0x28,
        stats->contactDamage | HIT_BODY);
    points.local.x = 0;
    points.local.y = 128;
    points.local.z = 0;
    TransformPointByModelPart(self, 4, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 (((uint32_t)self->index << 24) |
                  ((((uint32_t)stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF)) |
                     0x18,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 80;
    points.local.y = 96;
    points.local.z = 0;
    TransformPointByModelPart(self, 6, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->secondHit,
                 (((uint32_t)self->index << 24) |
                  ((((uint32_t)stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF)) |
                     0x20,
                 stats->contactDamage | HIT_ARMOR);
    points.local.x = -96;
    points.local.y = 16;
    points.local.z = 0;
    TransformPointByModelPart(self, 7, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 (((uint32_t)self->index << 24) |
                  ((((uint32_t)stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF)) |
                     0x18,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 96;
    points.local.y = 16;
    points.local.z = 0;
    TransformPointByModelPart(self, 7, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 (((uint32_t)self->index << 24) |
                  ((((uint32_t)stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF)) |
                     0x18,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 0;
    points.local.y = 0;
    points.local.z = 0;
    TransformPointByModelPart(self, 8, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 (((uint32_t)self->index << 24) |
                  ((((uint32_t)stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF)) |
                     0x18,
                 stats->contactDamage | HIT_BODY);
}

/* 0x800EC980 */
void HoverGustaff_SaulKadaRuinsB_Variant1_RunStep(Actor *self)
{
    HoverGustaffData *data;
    EntityStats *stats;
    struct {
        PaddedShortVector local;
        PaddedShortVector world;
    } points;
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
                data->statusData.bytes.statusLow &= ~HOVER_GUSTAFF_CARRYING_TARGET;
            }
            data->statusData.bytes.statusLow |= 2;
            self->step = 2;
            self->phase = 0;
            if (IsCurrentStreamStopped() != 0) {
                PlayVoiceClip(0x8039);
            }
        }
    }
    g_hoverGustaffSaulKadaRuinsBVariant1Steps[self->step](self);
    data->hit.x = data->secondHit.x = self->previousPosition.x.parts.units;
    data->hit.z = data->secondHit.z = self->previousPosition.z.parts.units;
    data->hit.flags = data->secondHit.flags = 0;
    points.local.x = 0;
    points.local.y = 0;
    points.local.z = 0;
    TransformPointByModelPart(self, 0, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 ((uint32_t)self->index << 24) |
                     (((uint32_t)stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) & 0x00FFFFFFu) | 0x28,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 0;
    points.local.y = 128;
    points.local.z = 0;
    TransformPointByModelPart(self, 4, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 ((uint32_t)self->index << 24) |
                     (((uint32_t)stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) & 0x00FFFFFFu) | 0x18,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 80;
    points.local.y = 96;
    points.local.z = 0;
    TransformPointByModelPart(self, 6, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->secondHit,
                 ((uint32_t)self->index << 24) |
                     (((uint32_t)stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) & 0x00FFFFFFu) | 0x20,
                 stats->contactDamage | HIT_ARMOR);
    points.local.x = -96;
    points.local.y = 16;
    points.local.z = 0;
    TransformPointByModelPart(self, 7, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 ((uint32_t)self->index << 24) |
                     (((uint32_t)stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) & 0x00FFFFFFu) | 0x18,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 96;
    points.local.y = 16;
    points.local.z = 0;
    TransformPointByModelPart(self, 7, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 ((uint32_t)self->index << 24) |
                     (((uint32_t)stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) & 0x00FFFFFFu) | 0x18,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 0;
    points.local.y = 0;
    points.local.z = 0;
    TransformPointByModelPart(self, 8, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 ((uint32_t)self->index << 24) |
                     (((uint32_t)stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) & 0x00FFFFFFu) | 0x18,
                 stats->contactDamage | HIT_BODY);
}