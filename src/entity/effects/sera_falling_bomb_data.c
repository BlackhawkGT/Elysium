#include "effect_functions.h"
#include "small_actors.h"
#include "state_tables.h"

void SeraFallingBomb_Init(Actor *self, SeraFallingBombData *data);
void SeraFallingBomb_Fall(Actor *self, SeraFallingBombData *data);
void SeraFallingBomb_Explode(Actor *self, SeraFallingBombData *data);

/* 0x8010122C */
void (*g_seraFallingBombStates[])(Actor *self, SeraFallingBombData *data) = {
    SeraFallingBomb_Init,
    SeraFallingBomb_Fall,
    SeraFallingBomb_Explode,
};
