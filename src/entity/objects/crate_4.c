#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x80105BCC */
CollisionShape g_crateCollisionShape = { -80, 80, -160, 0, -80, 80 };

/* 0x80105BD8 */
CollisionCylinder g_crateExtraCollisionShapes[1] = { { 0, 0, 0, 48, -160, 160 } };

/* 0x800F6A08 */
void Crate_Init(Model *self)
{
    uint8_t variant = self->variant & 0x7f;
    EntityStats *stats;
    SmallEntity *child;
    unsigned life;
    uint8_t originalVariant;
    if (AttachEntityModelVariant(self, &variant) == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    stats = g_entityVariantStats[self->type];
    life = stats[self->variant & 0x7f].life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->travelHeadingData.collisionMode = 0;
    self->targetZData.contacts = 0;
    self->spawn.settings.spawnSetting4 = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_crateCollisionShape;
    self->extraCollisionShapes = g_crateExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->acceleration.y = 64;
    child = CreateSmallEntity();
    if (child != 0) {
        child->flags = 1;
        child->type = 0x14;
        child->spawnFlags |= 6;
        child->spawn.settings.spawnSetting = self->index;
        child->spawn.settings.spawnSetting2 = 0x25;
        child->spawn.settings.spawnSetting3 = self->spawnFlags;
    }
    originalVariant = self->variant;
    ENTITY_START_STATE(self, 1);
    if ((originalVariant & 0x80) != 0) {
        self->spawn.settings.spawnSetting4 = 1;
        ENTITY_START_STATE(self, 3);
        self->spawn.settings.spawnSetting = 1;
    }
}
