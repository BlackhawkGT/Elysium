#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "main_resource_sound_dispatch.h"
#include "map_piece.h"
#include "models_misc.h"
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800EDC90 */
void UpdateWojigaironHomingOrb(SceneObject *self)
{
    g_wojigaironHomingOrbStates[self->state](self);
    self->position.components.y.parts.units -= 256;
    AddShadow((EntityBody *)self, 96, 256, 0);
    self->position.components.y.parts.units += 256;
}

/* 0x800EE0B8 */
void WojigaironHomingOrb_TurnTowardGoal(SceneObject *self, const EntityPosition *unused)
{
    HoverGustaffLockOnData *data = HOVER_GUSTAFF_LOCK_ON_DATA(self);
    TurnEntityTowardNoSnap((EntityBody *)self, data->goalHeading, 16);
    if (data->goalPitch - self->rotation.pitch > 0)
        self->rotation.pitch += 16;
    else
        self->rotation.pitch -= 16;
}

/* 0x800EDDE4 */
void WojigaironHomingOrb_HomeInOnPlayer(SceneObject *self)
{
    EntityPosition target;
    short point[4];
    EntityPosition *position;
    HomingOrbData *data;
    short wave;
    data = (HomingOrbData *)&self->data;
    position = &self->position.coordinates;
    target.x.value = g_player.position.components.x.value;
    target.y.value = g_player.position.components.y.value - WORLD_UNITS(128);
    target.z.value = g_player.position.components.z.value;
    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&position->x;
    SAVE_PREVIOUS_FACING(self);
    wave = (data->wave + (signed char)data->waveStep) & 0xfff;
    data->wave = wave;
    wave = (short)rsin(wave) >> 6;
    MovePositionAtHeading(position, self->rotation.heading, 0, wave, 0);
    data->distance = GetDistanceXZ(&target, position);
    data->heading = GetHeadingTo(&target, position);
    data->pitch = ANGLE_180 - GetPitchTo(&target, position);
    if (data->timer < 370) {
        data->flags |= HOMING_ORB_STEERING;
    } else {
        data->flags &= ~HOMING_ORB_STEERING;
    }
    if ((data->flags & HOMING_ORB_STEERING) != 0) {
        WojigaironHomingOrb_TurnTowardGoal(self, &target);
    }
    MoveEntityByRotation((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (data->timer == 0) {
        self->state = 2;
    } else {
        if (data->timer < 100) {
            data->fade--;
        }
        data->timer--;
    }
    QueueTintedQuadAtObject(self);
    if (CheckShieldArmBlockAndSpawnFlash((EntityBody *)self, 96) != 0) {
        self->state = 2;
        return;
    }
    if (data->timer > 370) {
        if ((data->hit.flags & (HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
            self->state = 2;
        }
    } else {
        if ((data->hit.flags & (HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
            self->state = 2;
        }
    }
    if (TestEntityMapCollision(self) < 0) {
        self->state = 2;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    point[0] = self->position.components.x.parts.units;
    point[1] = self->position.components.y.parts.units;
    point[2] = self->position.components.z.parts.units;
    AddHitSphere(point, &data->hit, ((uint32_t)self->index << 24) | (HIT_NO_LOCK_ON | (HIT_CLASS_OBJECT | 0x18)),
                 (signed char)self->spawn.settings.spawnSetting | (HIT_NO_DAMAGE_FROM_TARGETS | HIT_ATTACK));
}

/* 0x800EE034 */
void WojigaironHomingOrb_FadeOutAndRemove(SceneObject *self)
{
    HomingOrbData *data = HOMING_ORB_DATA(self);
    if (!data->frame)
        PlaySoundAt(SOUND_SMALL_EXPLOSION, &self->position.coordinates);
    ++data->frame;
    data->spin += 32;
    QueueTintedQuadAtObject(self);
    if (data->frame >= 7)
        RemoveObject(self);
}
