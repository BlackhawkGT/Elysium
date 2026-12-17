#include "handler_tables.h"
#include "state_tables.h"
#include "effect_functions.h"
#include "game_functions.h"
#include "entity_state_dispatch.h"
#include "collision_shape.h"

void SaulKadaRuinsKey_Remove2(struct Model *self);
void SaulKadaRuinsKey_Variant3_StayUp(Model *self);
void SaulKadaRuinsKey_Variant3_Sink(Model *self);
void SaulKadaRuinsKey_Variant3_Resurface(Model *self);
void SaulKadaRuinsKey_Variant3_WaitAfterSinking(Model *self);
void SaulKadaRuinsKey_Variant3_WaitToBeMoved(Model *self);
void RuinsItemPickup_AttachToParentPart(Model *self);
void RuinsItemPickup_FallAndBounce(Model *self);

/* 0x80106E58 */
ModelFunc g_saulKadaRuinsKeyVariant3Steps[] = {
    SaulKadaRuinsKey_Variant3_StayUp,        SaulKadaRuinsKey_Variant3_Sink,
    SaulKadaRuinsKey_Variant3_Resurface,     SaulKadaRuinsKey_Variant3_WaitAfterSinking,
    SaulKadaRuinsKey_Variant3_WaitToBeMoved,
};

/* 0x80106E84 */
ModelFunc g_saulKadaRuinsKeyVariant2Steps[] = {
    RuinsItemPickup_AttachToParentPart,
    RuinsItemPickup_FallAndBounce,
};

void NinoRuinsDoorKey_Init(Model *self);
void RuinsItemPickup_State0(Model *self);
void NinoRuinsDoorKey_WaitForPickup(Model *self);
void NinoRuinsDoorKey_DrainRuins(Model *self);
void FlyingRuinsItem_Init(Model *self);
void FlyingRuinsItem_FlyOff(Model *self);
void SaulKadaRuinsKey_Variant3_Init(Model *self);
void SaulKadaRuinsKey_Variant3_RunStep(Model *self);

/* 0x800FA2A0 in DAT/ST3501T.BIN */
ModelFunc g_ninoRuinsDoorKeyStates[] = {
    NinoRuinsDoorKey_Init,
    NinoRuinsDoorKey_WaitForPickup,
    NinoRuinsDoorKey_DrainRuins,
};

/* 0x80106C58 */
ModelFunc g_flyingRuinsItemStates[] = {
    FlyingRuinsItem_Init,
    FlyingRuinsItem_FlyOff,
    RemoveModelState,
};

/* 0x80106E4C */
ModelFunc g_saulKadaRuinsKeyVariant3States[] = {
    SaulKadaRuinsKey_Variant3_Init,
    SaulKadaRuinsKey_Variant3_RunStep,
    RemoveModelState,
};

void SaulKadaRuinsKey_Variant1_Init(Model *self);
void SaulKadaRuinsKey_Variant1_DropAndSink(Model *self);
void SaulKadaRuinsKey_Remove();

/* 0x80106E8C */
ModelFunc g_saulKadaRuinsKeyVariant1States[] = {
    SaulKadaRuinsKey_Variant1_Init,
    SaulKadaRuinsKey_Variant1_DropAndSink,
    SaulKadaRuinsKey_Remove,
};

void SaulKadaRuinsKey_Variant2_Init(Model *self);
void SaulKadaRuinsKey_Variant2_RunStep(Model *self);

/* 0x80106E78 */
ModelFunc g_saulKadaRuinsKeyVariant2States[] = {
    SaulKadaRuinsKey_Variant2_Init,
    SaulKadaRuinsKey_Variant2_RunStep,
    SaulKadaRuinsKey_Remove2,
};

/* 0x800ED970 */
CollisionShape g_bobbingRuinsItemCollisionShape = { -16, 16, -16, 16, -16, 16 };

/* 0x800FB400 */
CollisionShape g_motherZoneKeyCollisionShape = { -40, 40, -128, 128, -40, 40 };

/* 0x80106E40 */
CollisionShape g_saulKadaRuinsKeyVariant3CollisionShape = { -32, 32, -96, 96, -32, 32 };

/* 0x80106E6C */
CollisionShape g_saulKadaRuinsKeyCollisionShape = { -32, 32, -96, 96, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_pickups_saul_kada_ruins_key_data[] = {
    {"DAT/ST14T.BIN", (void *)&g_flyingRuinsItemStates, sizeof(g_flyingRuinsItemStates)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsKeyCollisionShape, sizeof(g_saulKadaRuinsKeyCollisionShape)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsKeyVariant1States, sizeof(g_saulKadaRuinsKeyVariant1States)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsKeyVariant2States, sizeof(g_saulKadaRuinsKeyVariant2States)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsKeyVariant2Steps, sizeof(g_saulKadaRuinsKeyVariant2Steps)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsKeyVariant3CollisionShape, sizeof(g_saulKadaRuinsKeyVariant3CollisionShape)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsKeyVariant3States, sizeof(g_saulKadaRuinsKeyVariant3States)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsKeyVariant3Steps, sizeof(g_saulKadaRuinsKeyVariant3Steps)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsDoorKeyStates, sizeof(g_ninoRuinsDoorKeyStates)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsDoorKeyStates, sizeof(g_ninoRuinsDoorKeyStates)},
    {"DAT/ST3ET.BIN", (void *)&g_bobbingRuinsItemCollisionShape, sizeof(g_bobbingRuinsItemCollisionShape)},
    {"DAT/ST4CT.BIN", (void *)&g_motherZoneKeyCollisionShape, sizeof(g_motherZoneKeyCollisionShape)},
    {0},
};
