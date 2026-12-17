#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_views.h"
#include "rising_smoke_work_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "world_functions.h"
#include "entity_stats.h"
#include "entity_allocators.h"

/* 0x800F3E44 */
void GlydeDrache_DefensePlatform_FlyAway(Model *self)
{
    int16_t *forwardSpeed;
    int result;
    /* The target's fractional parts are whatever was left on the stack. */
    EntityPosition target = {0}; /* original stack */
    ResidualVector exitDirection;
    int distance;
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    if (self->phase == 0) {
        self->spawn.settings.spawnSetting = 1;
        exitDirection = MakeHeadingVectorXZ((short)(self->spawn.settings.spawnSetting4 << 8) >> 4, -14336);
        self->travelHeadingData.targetX += exitDirection.x;
        self->targetZData.targetZ += exitDirection.z;
        data->status = 0;
        data->moveFlags = (data->moveFlags | 3) & ~GLYDE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -32;
        ENTITY_START_PHASE(self, 1);
    }
    target.x.parts.units = self->travelHeadingData.targetX;
    target.z.parts.units = self->targetZData.targetZ;
    result = TurnTowardTargetSmoothly(self, &target, 512, 16);
    if (result == 0) {
        DecayTurnSpeed(self, 16);
    }
    forwardSpeed = &self->velocity.z;
    result = ApproachMagnitude(forwardSpeed, self->acceleration.z, 1280);
    if (result != 0) {
        *forwardSpeed = -1280;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if (distance > (int)((uint32_t)g_drawDistance * 4)) {
        data->status |= GLYDE_DRACHE_NO_LOCK_ON;
    }
    if (distance > 7168) {
        ENTITY_START_STATE(self, 3);
    }
}

/* 0x800F3D88 */
void GlydeDrache_WeaveAndSpawnRisingSmokeTrail(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    int16_t *speed;
    Model *smoke;
    switch (self->phase) {
        case 0:
            self->phase = 1;
            data->legTimer = 20;
        case 1:
            GlydeDrache_TurnTowardAngle(self, 3584, 384, 16);
            if (!--data->legTimer) {
                data->legTimer = 40;
                self->phase = 2;
            }
            break;
        case 2:
            GlydeDrache_TurnTowardAngle(self, 1536, 384, 16);
            if (!--data->legTimer) {
                data->legTimer = 40;
                self->phase = 1;
            }
            break;
    }
    speed = &self->velocity.z;
    if (ApproachMagnitude(speed, self->acceleration.z, 512)) {
        *speed = -512;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *speed);
    if (!(data->legTimer & 1)) {
        smoke = CreateStageModel();
        if (smoke) {
            smoke->flags = 1;
            smoke->type = 3;
            smoke->variant = 0;
            smoke->spawnFlags |= 2;
            smoke->position.components.x.parts.units = self->position.components.x.parts.units;
            smoke->position.components.y.parts.units = self->position.components.y.parts.units;
            smoke->position.components.z.parts.units = self->position.components.z.parts.units;
            smoke->spawn.settings.spawnSetting = 0;
            smoke->spawn.settings.spawnSetting2 = 0;
            smoke->spawn.values.spawnValue2 = 4;
        }
    }
}

/* 0x800ED66C */
void GlydeDracheAce_RuminoaCity_Init(Model *self)
{
    EntityStats *stats;
    int life;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveModel(self);
        return;
    }
    stats = &g_entityVariantStats[self->type][1];
    life = stats->life << 3;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = g_glydeDracheAceRuminoaCityCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->scale.z = 192;
    self->scale.y = 192;
    self->scale.x = 192;
    ENTITY_START_STATE(self, 1);
}
