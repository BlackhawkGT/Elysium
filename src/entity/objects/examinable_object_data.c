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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_examinable_object_data[] = {
    {"DAT/ST00T.BIN", (void *)&g_examinableObjectStates, sizeof(g_examinableObjectStates)},
    {"DAT/ST09T.BIN", (void *)&g_examinableObjectStates, sizeof(g_examinableObjectStates)},
    {"DAT/ST1902T.BIN", (void *)&g_examinableObjectStates, sizeof(g_examinableObjectStates)},
    {"DAT/ST19T.BIN", (void *)&g_examinableObjectStates, sizeof(g_examinableObjectStates)},
    {"DAT/ST20T.BIN", (void *)&g_examinableObjectStates, sizeof(g_examinableObjectStates)},
    {"DAT/ST2502T.BIN", (void *)&g_examinableObjectStates, sizeof(g_examinableObjectStates)},
    {"DAT/ST25T.BIN", (void *)&g_examinableObjectStates, sizeof(g_examinableObjectStates)},
    {0},
};
