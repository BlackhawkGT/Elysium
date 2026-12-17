#include "entity.h"
#include "boss_functions.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "glyde_missile_targets.h"
#include "models_props.h"
#include "object_functions.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "world_units.h"
#include "entity_stats.h"
#include "glyde_missile_homing.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "scene_objects.h"
#include "sera.h"
#include "smoke_ribbon_trail.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "glyde_missile_nino_roof_states.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "life_and_energy.h"
#include "model_part_transform_views.h"

/* 0x800F789C */
int GlydeMissile_ApplyDamage(Model *self, GlydeMissileData *data)
{
    uint32_t hit = data->hit.flags;
    if ((hit & HIT_DAMAGE) && (hit & HIT_FROM_PLAYER)) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -(int)(hit & HIT_DAMAGE)))
            return 1;
    }
    return (hit & (HIT_TOUCH | HIT_BODY)) != 0;
}

/* 0x800F76A0 */
void GlydeMissile_CalincaTundra_HomeOnTarget(Model *self)
{
    int16_t localPoint[4];
    int16_t worldPoint[4];
    EntityPosition targetPosition;
    EntityBody *target;
    GlydeMissileData *data = (GlydeMissileData *)&self->data;

    if (GlydeMissile_ApplyDamage(self, data) == 0) {
        if (data->target != 0) {
            target = GetEntityByHandle(data->target);
            if ((target->flags & 1) != 0) {
                if (target->type == 0x7a) {
                    localPoint[0] = 81;
                    localPoint[1] = -610;
                    localPoint[2] = 1024;
                    TransformPointByModelPart(target, 0, localPoint, worldPoint);
                    targetPosition.x.value = (int32_t)worldPoint[0] << 16;
                    targetPosition.y.value = (int32_t)worldPoint[1] << 16;
                    targetPosition.z.value = (int32_t)worldPoint[2] << 16;
                    GlydeMissile_AimAtTarget(self, &targetPosition);
                } else {
                    GlydeMissile_AimAtTarget(self, &target->position.coordinates);
                }
            } else {
                data->target = 0;
            }
        }
        MoveEntityByRotation((struct EntityBody *)self, 0, 0, -1280);
        if (TestEntityMapCollision(self) >= 0) {
            --data->flightTime;
            if (data->flightTime != 0)
                return;
        }
    }
    GlydeMissile_CalincaTundra_Explode(self);
}

/* 0x800F73B8 */
void GetGlydeMissileTarget(Model *self, EntityPosition *target)
{
    int16_t *spot;
    Player *player = &g_player;
    uint32_t seed;

    switch (self->variant) {
        case 0:
            target->x.value = player->position.components.x.value;
            target->y.value = player->position.components.y.value - WORLD_UNITS(140);
            target->z.value = player->position.components.z.value;
            break;
        case 1:
            target->x.value = 0;
            target->y.value = -0xe000000;
            target->z.value = 0;
            return;
        case 2:
            seed = NEXT_RANDOM_SEED2(g_randomSeed);
            spot = g_glydeMissileTargets[seed & 3];
            target->x.value = (int)spot[0] * 0x10000;
            target->y.value = (int)spot[1] * 0x10000;
            target->z.value = (int)spot[2] * 0x10000;
            g_randomSeed = seed;
            return;
    }
}

void GetGlydeMissileStage18Target(Model *self, EntityPosition *target)
{
    int16_t *spot;
    Player *player = &g_player;
    uint32_t seed;

    switch (self->variant) {
        case 0:
            target->x.value = player->position.components.x.value;
            target->y.value = player->position.components.y.value - WORLD_UNITS(140);
            target->z.value = player->position.components.z.value;
            break;
        case 1:
            target->x.value = 0;
            target->y.value = -0xe000000;
            target->z.value = 0;
            return;
        case 2:
            seed = NEXT_RANDOM_SEED2(g_randomSeed);
            spot = g_ninoRoofGlydeMissileTargets[seed & 3];
            target->x.value = (int)spot[0] * 0x10000;
            target->y.value = (int)spot[1] * 0x10000;
            target->z.value = (int)spot[2] * 0x10000;
            g_randomSeed = seed;
            return;
    }
}

/* 0x800F78F8 */
void GlydeMissile_CalincaTundra_SpawnChild(Model *self, GlydeMissileData *data)
{
    Model *trail = CreateCommonModel();
    if (trail) {
        trail->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        trail->spawnFlags |= SPAWN_LATE_UPDATE;
        trail->flags = 1;
        trail->type = 6;
        trail->variant = 1;
        trail->spawn.owner = (EntityBody *)self;
        data->trail = trail->index;
    }
}

/* 0x800F5930 */
void GlydeMissile_NinoRoof_SpawnChild(Model *self, GlydeMissileData *data)
{
    Model *trail = CreateCommonModel();
    if (trail) {
        trail->flags = 1;
        trail->spawnFlags |= SPAWN_LATE_UPDATE;
        trail->type = 6;
        trail->variant = 1;
        trail->spawn.owner = (EntityBody *)self;
        data->trail = trail->index;
    }
}

/* 0x800F575C */
void GlydeMissile_NinoRoof_HomeOnTarget(Model *self)
{
    EntityBody *target;
    GlydeMissileData *data = (GlydeMissileData *)&self->data;

    if (GlydeMissile_ApplyDamage(self, data) == 0) {
        if (data->target != 0) {
            target = GetEntityByHandle(data->target);
            if ((target->flags & 1) != 0)
                GlydeMissile_AimAtTarget(self, &target->position.coordinates);
            else
                data->target = 0;
        }
        MoveEntityByRotation((struct EntityBody *)self, 0, 0, -1280);
        if (TestEntityMapCollision(self) >= 0) {
            --data->flightTime;
            if (data->flightTime != 0)
                return;
        }
    }
    GlydeMissile_NinoRoof_Explode(self);
}

/* 0x800F5828 */
void GlydeMissile_NinoRoof_Explode(Model *self)
{
    EntityStats *stats = g_entityVariantStats[self->type];
    Model *explosion;
    CountEnemyDefeat();
    explosion = CreateCommonModel();
    if (explosion) {
        explosion->spawnFlags |= 2;
        explosion->flags = 1;
        explosion->type = 7;
        explosion->variant = 0;
        *(EntityPosition *)&explosion->position = self->position.coordinates;
        explosion->spawn.values.spawnValue = 160;
        explosion->spawn.values.spawnValue2 = stats->attackDamage;
    }
    RemoveModel(self);
}

/* 0x800F77DC */
void GlydeMissile_CalincaTundra_Explode(Model *self)
{
    EntityStats *stats = g_entityVariantStats[self->type] + self->statsRow;
    Model *explosion;
    CountEnemyDefeat();
    explosion = CreateCommonModel();
    if (explosion) {
        explosion->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        explosion->spawnFlags |= 2;
        explosion->flags = 1;
        explosion->type = 7;
        explosion->variant = 0;
        *(EntityPosition *)&explosion->position = self->position.coordinates;
        explosion->spawn.values.spawnValue = 160;
        explosion->spawn.values.spawnValue2 = stats->attackDamage;
    }
    RemoveModel(self);
}

/* 0x800F7554 */
void GlydeMissile_CalincaTundra_CarriedThenThrown(Model *self)
{
    if (!self->step) {
        GlydeMissile_CalincaTundra_Carried(self);
        return;
    }
    GlydeMissile_CalincaTundra_HomeOnTarget(self);
}

/* 0x800F5610 */
void GlydeMissile_NinoRoof_CarriedThenThrown(Model *self)
{
    if (self->step == 0) {
        GlydeMissile_NinoRoof_Carried(self);
        return;
    }
    GlydeMissile_NinoRoof_HomeOnTarget(self);
}

/* 0x800F5318 */
void GlydeMissile_NinoRoof_FlyAtTarget(Model *self)
{
    EntityPosition target;
    int collision;
    GlydeMissileData *data = (GlydeMissileData *)&self->data;
    Model *trail;

    if (self->step == 0) {
        data->status = 0;
        self->pitchSpeed = 8;
        self->turnSpeed = 8;
        self->step = 1;
        PlaySound(SOUND_GLYDE_MISSILE_LAUNCH);
    }
    if (GlydeMissile_ApplyDamage(self, data) == 0) {
        if (data->flightTime == 0) {
            GetGlydeMissileStage18Target(self, &target);
            GlydeMissile_AimAtTarget(self, &target);
        } else {
            --data->flightTime;
        }
        MoveEntityByRotation((struct EntityBody *)self, 0, 0, -768);
        collision = TestEntityMapCollision(self);
        if (collision >= 0) {
            --data->timer;
            if (data->timer != 0)
                goto liftMissile;
        }
    }
    GlydeMissile_NinoRoof_Explode(self);
    return;

liftMissile:
    if (TryPlayerLiftEntity(self, 0) == 0)
        return;
    ENTITY_START_STATE(self, 2);
    data->status |= 2;
    if (data->trail == 0)
        return;
    trail = &g_models[data->trail - MODEL_FIRST_INDEX];
    if ((trail->flags & ENTITY_ACTIVE) == 0)
        return;
    RemoveModel(trail);
    data->trail = 0;
}

/* 0x800F7250 */
void GlydeMissile_CalincaTundra_FlyAtTarget(Model *self)
{
    EntityPosition target;
    int collision;
    GlydeMissileData *data = (GlydeMissileData *)&self->data;
    Model *trail;

    if (self->step == 0) {
        data->status = 0;
        self->pitchSpeed = 24;
        self->turnSpeed = 24;
        self->step = 1;
    }
    if (GlydeMissile_ApplyDamage(self, data) != 0 || self->position.components.y.parts.units < -4096) {
        GlydeMissile_CalincaTundra_Explode(self);
        return;
    }
    if (data->flightTime == 0) {
        GetGlydeMissileTarget(self, &target);
        GlydeMissile_AimAtTarget(self, &target);
    } else {
        --data->flightTime;
    }
    MoveEntityByRotation((struct EntityBody *)self, 0, 0, -768);
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        GlydeMissile_CalincaTundra_Explode(self);
        return;
    }
    --data->timer;
    if (data->timer == 0) {
        GlydeMissile_CalincaTundra_Explode(self);
        return;
    }
    if (TryPlayerLiftEntity(self, 0) == 0)
        return;
    ENTITY_START_STATE(self, 2);
    data->status |= 2;
    if (data->trail == 0)
        return;
    trail = &g_models[data->trail - MODEL_FIRST_INDEX];
    if ((trail->flags & ENTITY_ACTIVE) == 0)
        return;
    RemoveModel(trail);
    data->trail = 0;
}

/* 0x800F74A4 */
void GlydeMissile_AimAtTarget(Model *self, const EntityPosition *target)
{
    int angle, delta, step;
    int pitch;
    angle = GetHeadingTo(target, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, angle, self->turnSpeed);
    angle = GetPitchTo(&self->position.coordinates, target) + ANGLE_180;
    delta = ShortestAngleDelta12(self->rotation.pitch, angle);
    step = *(int16_t *)&self->pitchSpeed;
    if ((unsigned)(delta + step) < (unsigned)(step * 2)) {
        self->rotation.pitch = (int16_t)angle;
        return;
    }
    pitch = self->rotation.pitch;
    if (delta <= 0)
        pitch -= step;
    else
        pitch += step;
    self->rotation.pitch = pitch;
}
