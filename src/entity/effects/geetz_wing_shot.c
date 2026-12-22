#include "effect_functions.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_helpers.h"
#include "entity_state_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wing_shot.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "packet_tags.h"
#include "player_record.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"

extern SceneObjectFunc g_geetzWingShotStates[];

/* 0x800F15FC */
void UpdateGeetzWingShot(SceneObject *self)
{
    ENTITY_HANDLER(self, g_geetzWingShotStates, state)(self);
}

/* 0x800F17E8 */
void GeetzWingShot_BurstAndRemove(SceneObject *self)
{
    if (!self->variant) {
        Unit *burst = CreateCommonUnit();
        if (burst) {
            burst->flags = 1;
            burst->type = 0;
            burst->variant = 0;
            burst->spawnFlags |= 2;
            burst->position.x = self->position.components.x.parts.units;
            burst->position.y = self->position.components.y.parts.units;
            burst->position.z = self->position.components.z.parts.units;
            burst->spawn.values.spawnValue = 256;
        }
    }
    RemoveObject(self);
}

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

/* 0x800F9A44 */
CollisionShape g_geetzWingShotCollisionShape = { -16, 16, -8, 8, -16, 16 };

/* 0x800F1638 */
void GeetzWingShot_Init(SceneObject *self)
{
    GeetzWingShotData *data = GEETZ_WING_SHOT_DATA(self);
    data->hit.flags = 0;
    data->attack = self->spawn.values.spawnValue;
    DrawGeetzWingShotSprites(self);
    data->lifetime = 100;
    self->collisionShape = &g_geetzWingShotCollisionShape;
    self->state = 1;
}

/* 0x800F1874 */
void DrawGeetzWingShotSprites(SceneObject *object)
{
    GeetzWingShotSprites *packet;
    packet = (GeetzWingShotSprites *)g_nextEffectPacket;
    packet->outer.colorCode = 0x2ee02040;
    packet->inner.colorCode = 0x2e404040;
    packet->outer.xy = packet->inner.xy = (uint16_t)object->position.components.x.parts.units |
                                          ((uint32_t)object->position.components.y.parts.units << 16);
    packet->outer.z = packet->inner.z = object->position.components.z.parts.units;
    packet->outer.uv2 = packet->inner.uv2 = 0x3f00;
    packet->outer.uv0Clut = packet->inner.uv0Clut = 0x7c922000;
    packet->outer.uv1Tpage = 0x2f201f;
    packet->inner.uv1Tpage = 0xf201f;
    packet->outer.uv3 = packet->inner.uv3 = 0x3f1f;
    packet->outer.sizeAngle = packet->inner.sizeAngle = ((GEETZ_WING_SHOT_DATA(object)->lifetime & 0xf) << 23) | 0x80;
    packet->outer.x3y3 = packet->inner.x3y3 = 0;
    packet->glow.code = 0xf0e02040;
    packet->glow.clut = 0x22000000;
    packet->glow.xy0 = (uint16_t)object->position.components.x.parts.units |
                       ((uint32_t)object->position.components.y.parts.units << 16);
    packet->glow.xy1 = (uint16_t)object->position.components.z.parts.units | 0x20000;
    packet->glow.wh = GEETZ_WING_SHOT_PACKED_GLOW_SIZE;
    packet->glow.tag = 0x4000;
    ++packet;
    g_nextEffectPacket = (uint32_t *)packet;
}
