#include "effect_functions.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_helpers.h"
#include "entity_variant_dispatch.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sound_names.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "wojigairon_shot_collision.h"
#include "wojigairon_trail_work.h"
#include "world_functions.h"

extern SceneObjectFunc g_wojigaironShotFlyingStates[];

/* 0x800F7D0C */
void WojigaironShot_RunFlyingStates(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_wojigaironShotFlyingStates[self->state](self);
}

extern SceneObjectFunc g_wojigaironShotImpactTrailStates[];

/* 0x800F7F14 */
void WojigaironShot_RunImpactTrailStates(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_wojigaironShotImpactTrailStates[self->state](self);
}

/* 0x800F7D88 */
void WojigaironShot_InitFlying(SceneObject *self)
{
    WojigaironShotData *data = (WojigaironShotData *)&self->data;
    self->collisionShape = &g_wojigaironShotCollisionShape;
    data->unusedRandomWord = NEXT_RANDOM2() & 0x1f;
    data->unusedRandomByte = (NEXT_RANDOM2() & 0x3f) + 112;
    data->textureScroll = 0;
    data->hit.flags = 0;
    data->hit.x = self->position.coordinates.x.parts.units;
    data->hit.z = self->position.coordinates.z.parts.units;
    self->state++;
    PlaySoundAt(SOUND_FLAME_SPRAY, &self->position.coordinates);
}

/* 0x80100EE4 */
CollisionShape g_wojigaironShotCollisionShape = { -64, 64, -64, 64, -64, 64 };

/* 0x800F7F90 */
void WojigaironShot_InitImpactTrail(SceneObject *self)
{
    WojigaironTrailWork *work = WOJIGAIRON_TRAIL_WORK(self);
    signed char i;
    self->collisionShape = &g_wojigaironShotCollisionShape;
    work->initialTextureOffset = NEXT_RANDOM2() & 0x1f;
    work->width = (NEXT_RANDOM2() & 0x1f) + 32;
    i = 0;
    work->textureOffset = 0;
    self->acceleration.y = 192;
    work->age = 0;
    work->timeLeft = 60;
    do {
        work->points[i].position.x = self->position.coordinates.x.parts.units;
        work->points[i].position.y = self->position.coordinates.y.parts.units;
        work->points[i].position.z = self->position.coordinates.z.parts.units;
        work->points[i].heading = (short)i << 9;
        work->verticalSpeeds[i] = -768;
        work->forwardSpeeds[i] = -768;
        i++;
    } while (i < 8);
    self->state++;
}

/* 0x800F7E3C */
void WojigaironShot_FlyWithTrail(SceneObject *self)
{
    WojigaironShotData *data = (WojigaironShotData *)&self->data;
    int collision;
    ShortVector position;

    MoveEntityByRotation((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        self->state = 2;
        WojigaironShot_SpawnImpactTrail(self);
        return;
    }
    if ((data->hit.flags & HIT_TOUCH) != 0) {
        self->state = 2;
        WojigaironShot_SpawnImpactTrail(self);
        return;
    }
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    position.x = self->position.coordinates.x.parts.units;
    position.y = self->position.coordinates.y.parts.units;
    position.z = self->position.coordinates.z.parts.units;
    AddHitSphere(&position.x, &data->hit, (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x600008),
                 self->subPhase | HIT_ATTACK);
    DrawScrollingSegmentStrip(self);
}

/* 0x800F8084 */
void WojigaironShot_DrawImpactTrailUntilDone(SceneObject *self)
{
    WojigaironTrailWork *work = WOJIGAIRON_TRAIL_WORK(self);
    if ((int16_t)work->timeLeft != 0) {
        DrawScrollingSegmentTrail(self);
        --work->timeLeft;
        return;
    }
    self->state = 2;
}

/* 0x800F8500 */
void WojigaironShot_SpawnImpactTrail(SceneObject *self)
{
    SceneObject *object = CreateStageObject();
    if (object) {
        object->flags = 1;
        object->type = 0xf;
        object->spawnFlags |= 2;
        object->subtype = 0;
        object->variant = 1;
        object->statsRow = 0;
        self->rotation.roll = 0;
        object->rotation.pitch = 0;
        object->rotation.heading = self->rotation.heading;
        object->position.components.x.value = self->position.components.x.value;
        object->position.components.y.value = self->position.components.y.value;
        object->position.components.z.value = self->position.components.z.value;
    }
}

extern SceneObjectFunc g_wojigaironShotVariants[];

/* 0x800F7CD0 */
void UpdateWojigaironShot(SceneObject *self)
{
    ENTITY_HANDLER(self, g_wojigaironShotVariants, variant)(self);
}
