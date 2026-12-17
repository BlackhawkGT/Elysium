#include "entity.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "puurian_harin_miroc.h"
#include "reaverbot_functions.h"

/* 0x800F4828 */
void Miroc_Init(Actor *self)
{
    MirocData *data = MIROC_DATA(self);
    int variant;
    int life;

    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveActor(self);
        return;
    }
    variant = self->variant;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    life = g_entityStats[self->type][variant].life;
    self->collisionShape = &g_mirocCollisionShapes[self->variant];
    self->airborne = 0;
    self->onEntity = 0;
    self->headTurnData.wavePhase = 0;
    self->extraCollisionShapes = &g_mirocExtraCollisionShapes[self->variant];
    self->extraCollisionShapeCount = 2;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->wanderTimer = 300;
    data->attackCooldown = -106;
    data->route = g_mirocRoutes[(signed char)self->spawn.settings.spawnSetting2];
    ENTITY_START_STATE(self, 1);
}
