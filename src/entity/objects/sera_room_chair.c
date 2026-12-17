#include "entity.h"
#include "game_functions.h"
#include "player.h"
#include "sera_room_chair.h"
#include "after_forbidden_props_states.h"
#include "barrell_scene.h"
#include "struct_copies.h"

/* 0x800ED8C8 */
void SeraRoomChair_Init(Model *self)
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
    ENTITY_START_STATE(self, 1);
    SeraRoomChair_RunState(self);
}

extern ModelFunc *g_seraRoomChairSceneSteps[];

/* 0x800ED950 */
void SeraRoomChair_RunState(Model *self)
{
    g_seraRoomChairSceneSteps[self->variant][g_eventSceneStep](self);
}

extern ModelFunc g_seraRoomChairStates[];
extern uint8_t *g_seraRoomChairData;

/* 0x800ED838 */
void UpdateSeraRoomChair(Model *self)
{
    g_seraRoomChairData = (uint8_t *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_seraRoomChairStates[self->state](self);
}
