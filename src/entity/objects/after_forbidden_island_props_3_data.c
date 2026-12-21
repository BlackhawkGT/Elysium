#include "models_props.h"
#include "entity_pool_updates.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "state_tables.h"
#include "after_forbidden_props_states.h"
#include "effect_functions.h"
#include "sulphur_bottom_vent.h"

void AfterForbiddenIslandProps_Remove(struct Model *self);
void AfterForbiddenIslandProps_SpinAndBob(Model *self);
void AfterForbiddenIslandProps_SpinDown(Model *self);
void AfterForbiddenIslandProps_SpinUp(Model *self);
void AfterForbiddenIslandProps_SpinAndHover(Model *self);

/* 0x800F4864 */
ModelFunc g_afterForbiddenIslandPropsBobSteps[] = {
    0,
    0,
    AfterForbiddenIslandProps_SpinAndBob,
};

/* 0x800F4870 */
ModelFunc g_afterForbiddenIslandPropsHoverSteps[] = {
    AfterForbiddenIslandProps_SpinDown,
    AfterForbiddenIslandProps_SpinUp,
    AfterForbiddenIslandProps_SpinAndHover,
};

/* 0x800F4890 */
ModelFunc g_sulphurBottomVentVariant0SceneSteps[] = {
    DoNothing,
};

void AfterForbiddenIslandProps_Init(Model *self);

/* 0x800F4858 */
ModelFunc g_afterForbiddenIslandPropsStates[] = {
    AfterForbiddenIslandProps_Init,
    AfterForbiddenIslandProps_RunVariantSceneStep,
    RemoveModelState,
};

void SulphurBottomVent_Init(Model *self);

/* 0x800F4884 */
ModelFunc g_sulphurBottomVentStates[] = {
    SulphurBottomVent_Init,
    SulphurBottomVent_RunVariantSceneStep,
    AfterForbiddenIslandProps_Remove,
};

extern ModelFunc g_afterForbiddenIslandPropsBobSteps[];
extern ModelFunc g_afterForbiddenIslandPropsHoverSteps[];

/* 0x800F487C */
ModelFunc *g_afterForbiddenIslandPropsVariantSteps[2] = {
    g_afterForbiddenIslandPropsBobSteps,
    g_afterForbiddenIslandPropsHoverSteps,
};

/* 0x800F62D8 */
PropData *g_afterForbiddenIslandPropsData = 0;

/* 0x800F62DC */
uint8_t *g_sulphurBottomVentData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_after_forbidden_island_props_3_data[] = {
    {"DAT/ST1CT.BIN", &g_afterForbiddenIslandPropsData, sizeof(g_afterForbiddenIslandPropsData)},
    {"DAT/ST1CT.BIN", &g_sulphurBottomVentData, sizeof(g_sulphurBottomVentData)},
    {0},
};
