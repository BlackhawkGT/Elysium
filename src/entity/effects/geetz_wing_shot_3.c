#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "player_record.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "geetz_wing_shot.h"


/* 0x800F1690 */
void GeetzWingShot_Fly(SceneObject *self)
{
    GeetzWingShotData *objectData;
    struct {
        short from[4];
        short to[4];
    } points;
    objectData = (GeetzWingShotData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (--objectData->lifetime == 0) {
        self->state = 2;
    }
    MoveEntityByRotation((EntityBody *)self, 0, 0, -self->velocity.z);
    if ((objectData->hit.flags & (HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
        self->state = 2;
    }
    if (TestEntityMapCollision(self) < 0) {
        self->state = 2;
    }
    objectData->hit.flags = 0;
    objectData->hit.x = self->previousPosition.x.parts.units;
    objectData->hit.z = self->previousPosition.z.parts.units;
    points.from[0] = self->position.components.x.parts.units;
    points.from[1] = self->position.components.y.parts.units;
    points.from[2] = self->position.components.z.parts.units;
    points.to[0] = self->previousPosition.x.parts.units;
    points.to[1] = self->previousPosition.y.parts.units;
    points.to[2] = self->previousPosition.z.parts.units;
    AddHitCapsule(points.from, 16, points.to, 16, &objectData->hit,
                  (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x602000),
                  objectData->attack | (HIT_ATTACK | HIT_KNOCKDOWN));
    DrawGeetzWingShotSprites(self);
}
