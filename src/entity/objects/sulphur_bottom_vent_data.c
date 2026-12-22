#include "effect_functions.h"
#include "sulphur_bottom_vent.h"

extern ModelFunc g_sulphurBottomVentVariant0SceneSteps[];

/* 0x800F4894 */
ModelFunc *g_sulphurBottomVentSceneSteps[] = {
    g_sulphurBottomVentVariant0SceneSteps,
};

void AfterForbiddenIslandProps_Remove(struct Model *self);
void SulphurBottomVent_Init(Model *self);

/* 0x800F4884 */
ModelFunc g_sulphurBottomVentStates[] = {
    SulphurBottomVent_Init,
    SulphurBottomVent_RunVariantSceneStep,
    AfterForbiddenIslandProps_Remove,
};

/* 0x800F62DC */
uint8_t *g_sulphurBottomVentData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_sulphur_bottom_vent_data[] = {
    {"DAT/ST1CT.BIN", &g_sulphurBottomVentData, sizeof(g_sulphurBottomVentData)},
    {0},
};
