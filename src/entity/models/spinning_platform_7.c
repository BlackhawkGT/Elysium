#include "entity.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "models_props.h"
#include "spinning_platform.h"
#include "entity_allocators.h"
#include "main_resource_bits.h"

/* 0x800FA1E0 */
void SpinningPlatform_Init(Model *self)
{
    SpinningPlatformData *data;
    EntityStats *stats;
    Actor *spawnedActor;
    int stageFlag;
    Model *spawnedModel;
    data = SPINNING_PLATFORM_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveModel(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = VariantStatsOf(self->type);
    self->life = self->maxLife = stats->life;
    self->collisionShape = &g_spinningPlatformCollisionShape;
    self->extraCollisionShapes = g_spinningPlatformExtraCollisionShapes;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->spawn.values.spawnValue = self->spawn.settings.spawnSetting * 0x200 - 0x85;
    ZeroWordRange(data, &self->data.words[3]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->modeData.bytes.rider = 0;
    if ((self->variant & 1) != 0) {
        data->modeData.bytes.speed = 254;
    } else {
        data->modeData.bytes.speed = 127;
    }
    if ((self->variant & 4) != 0) {
        self->flags |= ENTITY_VISIBLE;
        ENTITY_START_STATE(self, 2);
        return;
    }
    self->flags &= ~ENTITY_VISIBLE;
    self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
    spawnedModel = CreateStageModel();
    if (spawnedModel == 0) {
        RemoveModel(self);
        return;
    }
    spawnedModel->flags = 1;
    spawnedModel->type = 0x17;
    spawnedModel->variant = 4;
    *(int32_t *)&spawnedModel->rotation = self->rotation.pitch;
    *(int32_t *)&spawnedModel->rotation.roll = self->rotation.roll;
    spawnedModel->spawn.spawnSettings = 0;
    spawnedModel->position.coordinates = self->position.coordinates;
    data->flagData.bytes.linkedModel = spawnedModel - g_models;
    ENTITY_START_STATE(self, 1);
    if ((self->variant & 2) == 0) {
        return;
    }
    stageFlag = (signed char)self->spawn.settings.spawnSetting3;
    if (stageFlag != 0 && IsStageFlagSet(stageFlag) != 0) {
        return;
    }
    spawnedActor = CreateActor();
    if (spawnedActor == 0) {
        return;
    }
    spawnedActor->flags = 1;
    spawnedActor->type = 0x22;
    spawnedActor->variant = 1;
    spawnedActor->position.coordinates = self->position.coordinates;
    spawnedActor->position.components.y.parts.units -= 64;
    spawnedActor->spawn.settings.spawnSetting4 = self->spawn.settings.spawnSetting3;
    data->modeData.bytes.rider = (spawnedActor - g_actors) | 0x80;
}
