#include "recoilless_battery_states.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "machines_small.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "entity_allocators.h"

/* 0x800F18E4 */
void RecoillessBattery_Init(Actor *self)
{
    RecoillessBatteryData *data = RECOILLESS_BATTERY_DATA(self);
    EntityStats *stats;
    int attached;
    int life;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_recoillessBatteryCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->gunTurn = self->spawn.values.spawnValue;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F2034 */
void RecoillessBattery_ExplodeAndDropPickups(Actor *self)
{
    Model *explosion;
    RecoillessBatteryData *data = RECOILLESS_BATTERY_DATA(self);
    if (self->step == 0) {
        data->timer = 30;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 1;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 180;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 96;
            explosion->spawn.values.spawnValue2 = data->timer;
        }
        self->step = 1;
    }
    if (--data->timer == 0) {
        DropPickups(&self->position.coordinates, g_entityStats[self->type]->dropTable);
        RemoveActor(self);
    }
}

/* 0x800FE828 */
CollisionShape g_recoillessBatteryCollisionShape = { -32, 32, -64, 0, -32, 32 };
