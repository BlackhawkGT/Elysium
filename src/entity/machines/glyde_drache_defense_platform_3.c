#include "ps1_libc.h"
#include "angles.h"
#include "collision_shape.h"
#include "glyde_drache_platform_init.h"
#include "damaged_ship_smoke_work.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "entity_stats.h"
#include "entity_allocators.h"

/* 0x800F3288 */
void GlydeDrache_DefensePlatform_Init(Model *self)
{
    EntityStats *stats;
    unsigned life;
    EntityPosition target;
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    stats = VariantStatsOf(self->type);
    life = stats->life;
    self->collisionShape = &g_glydeDracheDefensePlatformCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    self->maxLife = (uint16_t)life;
    self->life = (uint16_t)life;
    if ((self->spawn.settings.spawnSetting & 0xf) == 0) {
        Player *player = &g_player;
        self->travelHeadingData.targetX = player->position.components.x.parts.units;
        self->targetZData.targetZ = player->position.components.z.parts.units;
    }
    target.x.value = (int32_t)self->travelHeadingData.targetX << 16;
    target.z.value = (int32_t)self->targetZData.targetZ << 16;
    self->spawn.settings.spawnSetting4 = (uint32_t)GetHeadingTo(&target, &self->position.coordinates) >> 4;
    self->mapCollision = self->position.components.y.parts.units + 1200;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
}

extern CollisionShape g_glydeDracheAceVariant2CollisionShape[2];

/* 0x800F9348 */
void GlydeDracheAce_Variant2_InitAndRaiseDust(Model *self)
{
    int i;
    Model *smoke;
    int angle;
    int randomAngle;
    int distance;
    ResidualVector drift;
    i = 0;
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveModel(self);
        return;
    }
    self->collisionShape = g_glydeDracheAceVariant2CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(int *)&self->velocity = 0;
    self->velocity.z = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    do {
        smoke = CreateStageModel();
        if (smoke != 0) {
            smoke->flags = 1;
            smoke->spawnFlags |= 2;
            smoke->type = 3;
            smoke->variant = 0x10;
            smoke->position = self->position;
            smoke->position.components.y.parts.units = GetEntityFloorHeight(self) - 10;
            randomAngle = (rand() & 0x3ff) + ANGLE_45;
            angle = self->rotation.heading + randomAngle;
            if ((rand() & 1) != 0) {
                angle ^= ANGLE_180;
            }
            smoke->rotation.heading = angle;
            MoveEntityLocal((struct EntityBody *)smoke, 0, 0, -1280);
            if ((rand() & 1) != 0) {
                smoke->variant = 0x11;
                distance = (rand() & 0x1f) + 48;
                drift = MakeHeadingVectorXZ((short)angle, distance);
            } else {
                distance = (rand() & 0x3f) + 64;
                drift = MakeHeadingVectorXZ((short)angle, distance);
            }
            smoke->spawn.settings.spawnSetting = (uint16_t)drift.x >> 2;
            smoke->spawn.settings.spawnSetting2 = (uint16_t)drift.z >> 2;
            smoke->spawn.values.spawnValue2 = 0;
            smoke->position.components.x.value <<= 1;
            smoke->position.components.y.value <<= 1;
            smoke->position.components.z.value <<= 1;
        }
        i++;
    } while (i < 16);
}

/* 0x80104E78 */
CollisionShape g_glydeDracheDefensePlatformCollisionShape = { -128, 128, -240, 240, -250, 250 };

/* 0x800F5784 */
void GlydeDrache_DefensePlatform_Variant1_Init(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int life;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveModel(self);
        return;
    }
    life = g_entityVariantStats[self->type][1].life << 3;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = g_glydeDracheDefensePlatformVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
}
