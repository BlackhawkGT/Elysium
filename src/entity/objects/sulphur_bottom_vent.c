#include "barrell_scene.h"
#include "effect_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "player.h"
#include "sulphur_bottom_vent.h"

/* 0x800ED738 */
void SulphurBottomVent_Init(Model *self)
{
    if (AttachEntityModelDefault(self) == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    self->acceleration.z = 0;
    self->acceleration.y = 0;
    self->acceleration.x = 0;
    self->turnSpeed = 0;
    self->pitchSpeed = 0;
    self->turnAcceleration = 0;
    self->pitchAcceleration = 0;
    SulphurBottomVent_RunVariantSceneStep(self);
    ENTITY_START_STATE(self, 1);
}

extern ModelFunc *g_sulphurBottomVentSceneSteps[];

/* 0x800ED7C0 */
void SulphurBottomVent_RunVariantSceneStep(Model *self)
{
    g_sulphurBottomVentSceneSteps[self->variant][g_eventSceneStep](self);
}

extern ModelFunc g_sulphurBottomVentStates[];
extern uint8_t *g_sulphurBottomVentData;

/* 0x800ED6A8 */
void UpdateSulphurBottomVent(Model *self)
{
    g_sulphurBottomVentData = (uint8_t *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_sulphurBottomVentStates[self->state](self);
}
