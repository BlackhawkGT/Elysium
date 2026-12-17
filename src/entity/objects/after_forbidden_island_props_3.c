#include "after_forbidden_props_states.h"
#include "barrell_scene.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "models_props.h"
#include "player.h"
#include "struct_copies.h"

/* 0x800ED158 */
void UpdateAfterForbiddenIslandProps(Model *self)
{
    g_afterForbiddenIslandPropsData = PROP_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_afterForbiddenIslandPropsStates[self->state](self);
}

/* 0x800ED1E8 */
void AfterForbiddenIslandProps_Init(Model *self)
{
    uint16_t homeHeight;
    PropData *data;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    ZeroWordRange(&self->data, &self->data.words[3]);
    data = g_afterForbiddenIslandPropsData;
    homeHeight = self->position.components.y.parts.units;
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
    data->hit.x = homeHeight;
    AfterForbiddenIslandProps_RunVariantSceneStep(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800ED280 */
void AfterForbiddenIslandProps_RunVariantSceneStep(Model *self)
{
    g_afterForbiddenIslandPropsVariantSteps[self->variant][g_eventSceneStep](self);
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
