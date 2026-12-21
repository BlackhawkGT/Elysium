#include "effect_functions.h"
#include "examinable_object_states.h"
#include "state_tables.h"

void ExaminableObject_Init(Model *self);
void ExaminableObject_ShowTextAndBounceWhenHit(Model *self);

/* 0x800EF740 in DAT/ST00T.BIN */
ModelFunc g_examinableObjectStates[] = {
    ExaminableObject_Init,
    ExaminableObject_ShowTextAndBounceWhenHit,
};
