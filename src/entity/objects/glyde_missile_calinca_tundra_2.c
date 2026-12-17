#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "drill_bon.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_props.h"
#include "object_functions.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F70D0 */
void GlydeMissile_CalincaTundra_Init(Model *self)
{
    uint32_t result;
    Actor *actor;
    int life;
    int distance3D;
    EntityPosition target;
    GlydeMissileData *data = (GlydeMissileData *)&self->data;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    life = g_entityVariantStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->collisionShape = &g_glydeMissileCollisionShape;
    self->extraCollisionShapes = g_glydeMissileExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    ZeroWordRange(data, &self->data.words[3]);
    GetGlydeMissileTarget(self, &target);
    distance3D = GetDistance3D(&self->position.coordinates, &target);
    /* The flight time is divided as an unsigned word before narrowing. */
    data->flightTime = (short)(((uint32_t)distance3D << 4) / 768 >> 2);
    data->timer = data->flightTime + 300;
    ENTITY_START_STATE(self, 1);
    self->spawn.owner = NO_OWNER;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 1;
        actor->type = 0xb;
        actor->variant = 0;
        actor->spawnFlags |= 2;
        actor->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        actor->spawn.settings.spawnSetting = self->index;
        actor->spawn.values.spawnValue2 = 0x20;
        actor->position.components.x.parts.units = 0;
        actor->position.components.y.parts.units = 0;
        actor->position.components.z.parts.units = 0;
        actor->animation = 0;
        actor->previousAnimation = ANIMATION_NONE;
        self->spawn.owner = (EntityBody *)actor;
    }
    GlydeMissile_CalincaTundra_SpawnChild(self, data);
}

/* 0x800FD954 */
CollisionShape g_glydeMissileCollisionShape = { -16, 16, -16, 16, -16, 16 };

/* 0x800FD960 */
CollisionCylinder g_glydeMissileExtraCollisionShapes[1] = { { 0, 0, 0, 180, -180, 180 } };
