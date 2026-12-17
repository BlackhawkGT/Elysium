#include "game_functions.h"
#include "state_tables.h"

void JoeFamilyPhoto_Init(Model *self);
void JoeFamilyPhoto_DoNothing(Model *self);
void JoeFamilyPhoto_DoNothing2(Model *self);

/* 0x800ED3CC */
ModelFunc g_joeFamilyPhotoStates[] = {
    JoeFamilyPhoto_Init,
    JoeFamilyPhoto_RunScene,
    JoeFamilyPhoto_DoNothing,
    JoeFamilyPhoto_DoNothing2,
};
