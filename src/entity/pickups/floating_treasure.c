#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player.h"
#include "player_record.h"
#include "scalar_types.h"
#include "small_actors.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "entity_dispatch.h"
#include "entity_animation_functions.h"

/* 0x800F1CEC */
void FloatingTreasure_WaitToBeExamined(Actor *self, FloatingTreasureData *data)
{
    int examined;
    ShortVector position;

    if (data->dialogueStarted == 0) {
        examined = IsPlayerExaminingEntity(self);
        if (examined != 0 && g_dialogueEvent.active == 0) {
            if (self->spawn.settings.spawnSetting != 0) {
                position.x = self->position.components.x.parts.units;
                position.y = self->position.components.y.parts.units;
                position.z = self->position.components.z.parts.units;
                BeginDialogueAtPosition((short *)&position, 0, 0x40002, 0,
                                        (uint16_t)self->spawn.settings.spawnSetting4);
                self->state = 2;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            BeginDialogueWithEntity((EntityBody *)self, 0x12, 0, (uint16_t)self->spawn.settings.spawnSetting4);
            data->dialogueStarted = 1;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800F1A8C */
void UpdateFloatingTreasure(Actor *self)
{
    short scale;
    int bobPhase;
    FloatingTreasureData *data = (FloatingTreasureData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_floatingTreasureStates[self->state](self, data);
    scale = (uint16_t)self->spawn.settings.spawnSetting2 << 5;
    self->scale.z = scale;
    self->scale.y = scale;
    self->scale.x = scale;
    self->rotation.heading = self->rotation.heading + (uint16_t)self->spawn.settings.spawnSetting3 & ANGLE_MASK;
    bobPhase = (data->bobPhase + 1) & 0x3f;
    data->bobPhase = bobPhase;
    self->position.components.y.parts.units = ((short)g_cosTable64[(short)bobPhase] >> 8) + data->baseY - 8;
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        } else {
            StepPrimaryAnimation(self);
        }
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

/* 0x800F1DBC */
void FloatingTreasure_WaitForDialogueEnd(Actor *self, FloatingTreasureData *data)
{
    uint8_t phase;
    phase = self->phase;
    switch (phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (g_dialogueEvent.active == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            data->dialogueStarted = 0;
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            return;
    }
}

/* 0x800F1BC8 */
void FloatingTreasure_Init(Actor *self, FloatingTreasureData *data)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_floatingTreasureCollisionShape;
    self->extraCollisionShapeCount = 1;
    /* Both spawn settings use the same extra collision shape. */
    if (self->spawn.settings.spawnSetting == 0) {
        self->extraCollisionShapes = g_floatingTreasureExtraCollisionShapes;
    } else {
        self->extraCollisionShapes = g_floatingTreasureExtraCollisionShapes;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    *(uint32_t *)&self->pitchAcceleration = 0;
    SetModelPartTransparency(self, 1, 1, 0); /* PS1 wrap */
    data->bobPhase = 0;
    data->baseY = self->position.components.y.parts.units;
    ENTITY_START_STATE(self, 1);
}

extern void (*g_floatingTreasureSteps[])(Actor *self, FloatingTreasureData *data);

/* 0x800F1C90 */
void FloatingTreasure_RunStep(Actor *self, FloatingTreasureData *data)
{
    ENTITY_HANDLER(self, g_floatingTreasureSteps, step)(self, data);
}
