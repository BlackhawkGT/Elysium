#include "struct_copies.h"
#include "bonne_drache_kimotoma_states.h"
#include "entity.h"
#include "game_functions.h"

/* 0x800F715C */
void UpdateBonneDrache_Kimotoma(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_bonneDracheKimotomaStates[self->state](self);
}
