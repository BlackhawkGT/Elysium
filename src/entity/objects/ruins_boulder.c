#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_misc.h"
#include "player_record.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800F8B1C */
void RuinsBoulder_WaitForFlag(Model *self)
{
    if (IsGameFlagSet((uint16_t)self->spawn.values.spawnValue2)) {
        ENTITY_START_STATE(self, 2);
        PlaySoundAt(SOUND_RUINS_BOULDER_REMOVE, &self->position.coordinates);
    }
    QueueCollisionProbe(self, 1, 0, 0);
}

/* 0x800F8B74 */
void RuinsBoulder_Remove(Model *self)
{
    ClearCollisionLinksForOwner(self);
    RemoveModel(self);
}

extern void (*g_ruinsBoulderStates[])(Model *self);

/* 0x800F8954 */
void UpdateRuinsBoulder(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_ruinsBoulderStates[self->state](self);
}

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
