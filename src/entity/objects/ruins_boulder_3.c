#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_misc.h"
#include "player_record.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "entity_animation_functions.h"

/* 0x800F89D8 */
void RuinsBoulder_InitAndSpawnHorokko(Model *self)
{
    Actor *actor;
    ModelHitData *modelData = MODEL_HIT_DATA(self);
    if (IsGameFlagSet((uint16_t)self->spawn.values.spawnValue2)) {
        RemoveModel(self);
        return;
    }
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    ENTITY_START_STATE(self, 1);
    self->collisionShape = &g_ruinsBoulderCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    SetSecondaryMotionModeBits(self, 1, 0);
    ZeroWordRange(modelData, &self->data.words[3]);
    modelData->hit.x = self->position.components.x.parts.units;
    modelData->hit.z = self->position.components.z.parts.units;
    modelData->hit.flags = 0;
    actor = CreateActor();
    if (actor) {
        actor->spawnFlags |= 2;
        actor->flags = 1;
        actor->type = 5;
        actor->subtype = 1;
        actor->variant = 0x85;
        actor->statsRow = 4;
        actor->position.coordinates = self->position.coordinates;
        *(ResidualVector *)&actor->rotation = *(ResidualVector *)&self->rotation;
        actor->spawn.settings.spawnSetting = 2;
        actor->spawn.settings.spawnSetting2 = 0;
        actor->spawn.values.spawnValue2 = self->spawn.values.spawnValue2;
    }
}
