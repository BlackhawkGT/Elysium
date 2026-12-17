#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "wojigairon_trail_work.h"
#include "random.h"
#include "wojigairon_shot_collision.h"
#include "effect_functions.h"
#include "hit_record.h"
#include "weapon_functions.h"
#include "entity_variant_dispatch.h"
#include "world_functions.h"
#include "sound_names.h"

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

extern SceneObjectFunc g_wojigaironShotVariants[];

/* 0x800F7CD0 */
void UpdateWojigaironShot(SceneObject *self)
{
    ENTITY_HANDLER(self, g_wojigaironShotVariants, variant)(self);
}
