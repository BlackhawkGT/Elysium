#include "angles.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "townsperson.h"
#include "townsperson_collision.h"
#include "townsperson_functions.h"
#include "townsperson_yosyonke_a_update.h"
#include "units.h"
#include "world_units.h"

/* 0x800EC45C */
void Townsperson_YosyonkeAVariant2_Init(Actor *self)
{
    TownspersonYosyonkeAData *data = TOWNSPERSON_YOSYONKE_A_DATA(self);
    EntityStats *stats;
    uint32_t life;
    self->flags |= ENTITY_VISIBLE;
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveActor(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    *(uint32_t *)&self->acceleration.x = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    ResetScale(self);
    self->animation = 1;
    self->previousAnimation = 0xff;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(self->type);
    /* Assumes this type has stats. */
    life = stats->life;
    self->maxLife = (uint16_t)life;
    self->life = (uint16_t)(life << 4);
    self->collisionShape = &g_townspersonYosyonkeAVariant2CollisionShape;
    self->extraCollisionShapes = &g_townspersonYosyonkeAVariant2ExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.coordinates.x.parts.units;
    data->hit.z = self->position.coordinates.z.parts.units;
    data->hit.flags = 0;
    self->headPitchData.headPitch = 0;
    self->headTurnData.headTurn = 0;
    ((ActorAllocationData *)self)->initialization.stateWord = 1;
    self->position.coordinates.y.parts.units = (short)GetEntityFloorHeight((EntityBody *)self);
}

/* 0x800EC578 */
void Townsperson_YosyonkeAVariant2_RunStepsAndTalk(Actor *self)
{
    uint32_t fell;
    TownspersonYosyonkeAData *data = TOWNSPERSON_YOSYONKE_A_DATA(self);
    const EntityPosition *soundPosition;
    Townsperson_YosyonkeA_SetWallAndFloorHitFlags(self);
    self->previousAnimation = self->animation;
    soundPosition = &self->position.coordinates;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_townspersonYosyonkeAVariant2Steps[self->step](self);
    if (((signed char)self->animationEvents & 0x80) != 0) {
        PlaySoundAt(SOUND_HOROKKO_STEP, soundPosition);
    }
    fell = Townsperson_YosyonkeA_MoveWithCollision(self);
    if (fell != 0) {
        self->airborne = 1;
        if ((data->behavior & 8) == 0) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->behavior & 4) == 0) {
        if ((IsPlayerExaminingEntity(self) != 0) && (g_dialogueEvent.active == 0)) {
            BeginDialogueWithEntity((EntityBody *)self, 0, 0, (signed char)self->spawn.settings.spawnSetting4);
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
}
