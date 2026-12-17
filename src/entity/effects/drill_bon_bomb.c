#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "damaged_ship_smoke_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "entity.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "map_piece.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "player_views.h"
#include "save_state_views.h"
#include "save_summary.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity_helpers.h"
#include "scene_entity_functions.h"
#include "entity_state_dispatch.h"
#include "player_struct.h"
#include "entity_allocators.h"

/* 0x800FBB54 */
void DrillBonBomb_Init(SceneObject *self)
{
    int attached;
    ShotHitData *hitResult = (ShotHitData *)&self->data;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveObject(self);
        return;
    }
    self->airborne = 1;
    self->flags |= (ENTITY_VISIBLE | ENTITY_MODEL_ATTACHED);
    self->collisionShape = g_drillBonBombCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->state++;
    hitResult->hit.flags = 0;
    DrillBonBomb_FallUntilImpact(self);
}

/* 0x800FBBCC */
void DrillBonBomb_FallUntilImpact(SceneObject *self)
{
    uint32_t pitch;
    int mapHit;
    ShotHitData *hitResult = (ShotHitData *)&self->data;
    Model *smoke;
    ShortVector center;

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    pitch = GetPitchTo(&self->position.coordinates, &self->previousPosition);
    self->rotation.pitch = ANGLE_180 - (short)pitch;
    mapHit = TestEntityMapCollision(self);
    if (mapHit < 0) {
        smoke = CreateCommonModel();
        if (smoke != 0) {
            smoke->flags = 1;
            smoke->type = 7;
            smoke->variant = 0;
            smoke->spawnFlags |= 2;
            smoke->position.components.x.parts.units = self->position.components.x.parts.units;
            smoke->position.components.y.parts.units = self->position.components.y.parts.units;
            smoke->position.components.z.parts.units = self->position.components.z.parts.units;
            smoke->spawn.values.spawnValue = 128;
            smoke->spawn.values.spawnValue2 = (short)(signed char)self->spawn.settings.spawnSetting;
        }
        self->state = 2;
        return;
    }
    hitResult->hit.x = self->previousPosition.x.parts.units;
    hitResult->hit.z = self->previousPosition.z.parts.units;
    hitResult->hit.flags = 0;
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    AddHitSphere(&center.x, &hitResult->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x600011),
                 (int)*(signed char *)&self->spawn.settings.spawnSetting | HIT_ATTACK);
}

/* 0x800FBD80 */
void LobDrillBonProjectileAtPlayer(Actor *self, signed char slow)
{
    EntityPosition *targetPosition;
    SceneObject *shot;
    uint32_t heading;
    uint32_t speedY;
    EntityPosition target;

    target = g_player.position.coordinates;
    shot = CreateStageObject();
    if (shot != 0) {
        targetPosition = &target;
        shot->flags = 1;
        shot->type = 0x1c;
        shot->variant = 0;
        shot->spawnFlags |= 2;
        shot->position.components.x.value = self->position.components.x.value;
        shot->position.components.y.value = self->position.components.y.value;
        shot->position.components.z.value = self->position.components.z.value;
        shot->rotation.pitch = 0;
        heading = GetHeadingTo(targetPosition, &self->position.coordinates);
        shot->rotation.heading = (short)heading;
        shot->rotation.roll = 0;
        shot->velocity.x = 0;
        if (slow == 0) {
            speedY = CalcArcSpeedY(&shot->position.coordinates, targetPosition, 1536, 48, 0xffffffff);
            shot->velocity.y = (short)speedY;
            shot->velocity.z = -1536;
        } else {
            speedY = CalcArcSpeedY(&shot->position.coordinates, targetPosition, 768, 48, 0xffffffff);
            shot->velocity.y = (short)speedY;
            shot->velocity.z = -768;
        }
        shot->acceleration.y = 48;
        shot->spawn.values.spawnValue = (uint16_t)g_entityStats[self->type][self->variant].shotDamage;
    }
}

extern SceneObjectFunc g_drillBonBombStates[];

/* 0x800FBB18 */
void UpdateDrillBonBomb(SceneObject *self)
{
    ENTITY_HANDLER(self, g_drillBonBombStates, state)(self);
}
