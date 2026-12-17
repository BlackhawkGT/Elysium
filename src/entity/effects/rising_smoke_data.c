#include "effect_functions.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "state_tables.h"
#include "scalar_types.h"

void RisingSmoke_Init(Model *self);
void RisingSmoke_AnimatePuffs(Model *self);

/* 0x800EF7F0 in DAT/ST00T.BIN; 50 other stage files have a copy. */
ModelFunc g_risingSmokeStates[] = {
    RisingSmoke_Init,
    RisingSmoke_AnimatePuffs,
};

void SwingingDoor_Init(Model *self);
void SwingingDoor_Swing(Model *self);
void SwingingDoor_Remove(Model *self);
void DoubleSwingingDoor_Init(Model *self);
void DoubleSwingingDoor_Swing(Model *self);
void DoubleSwingingDoor_Remove(Model *self);
void SlidingDoubleDoor_Init(Model *self);
void SlidingDoubleDoor_Slide(Model *self);
void SlidingDoubleDoor_Remove(Model *self);
void SlidingDoubleDoorFixedWidth_Init(Model *self);
void SlidingDoubleDoorFixedWidth_Slide(Model *self);
void SlidingDoubleDoorFixedWidth_Remove(Model *self);
void FlipUpDoor_Init(Model *self);
void FlipUpDoor_SwingUp(Model *self);
void FlipUpDoor_Remove(Model *self);

/* Each door's last state is its own copy of RemoveModelState. */
/* 0x800DCB7C in COMMON/GAME.BIN */
void (*g_swingingDoorStates[])(Model *) = {
    SwingingDoor_Init,
    SwingingDoor_Swing,
    SwingingDoor_Remove,
};

/* 0x800DCB90 in COMMON/GAME.BIN */
void (*g_doubleSwingingDoorStates[])(Model *) = {
    DoubleSwingingDoor_Init,
    DoubleSwingingDoor_Swing,
    DoubleSwingingDoor_Remove,
};

/* 0x800DCBAC in COMMON/GAME.BIN */
void (*g_slidingDoubleDoorStates[])(Model *) = {
    SlidingDoubleDoor_Init,
    SlidingDoubleDoor_Slide,
    SlidingDoubleDoor_Remove,
};

/* 0x800DCBC0 in COMMON/GAME.BIN */
void (*g_slidingDoubleDoorFixedWidthStates[])(Model *) = {
    SlidingDoubleDoorFixedWidth_Init,
    SlidingDoubleDoorFixedWidth_Slide,
    SlidingDoubleDoorFixedWidth_Remove,
};

/* 0x800DCD58 in COMMON/GAME.BIN */
void (*g_flipUpDoorStates[])(Model *) = {
    FlipUpDoor_Init,
    FlipUpDoor_SwingUp,
    FlipUpDoor_Remove,
};

void HomingTorpedoSmokeTrail_StartEmitting(Model *self);
void RisingSmoke_UpdateTrailPoints(Model *self);
void RisingSmoke_RemoveWhenDone(Model *self);

/* 0x800EF7F8 in DAT/ST00T.BIN */
ModelFunc g_risingSmokeSteps[] = {
    HomingTorpedoSmokeTrail_StartEmitting,
    RisingSmoke_UpdateTrailPoints,
    RisingSmoke_RemoveWhenDone,
};

void RuinsItemPickup_InitCollectible(Model *self);
void RuinsItemPickup_CollectOnTouch(Model *self);

/* 0x800FC660 in DAT/ST37T.BIN */
ModelFunc g_ninoRuinsCKeyPickupStates[] = {
    RuinsItemPickup_InitCollectible,
    RuinsItemPickup_CollectOnTouch,
    RemoveModelState,
};

/* 0x800EF804 in DAT/ST00T.BIN */
uint8_t g_risingSmokeFrames[8] = {
    0, 48, 96, 144, 0, 48, 96, 144,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_rising_smoke_data[] = {
    {"DAT/ST00T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST00T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST00T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST0E01T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST0E01T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST0E01T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST0E02T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST0ET.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST0ET.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST0ET.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST0FT.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST0FT.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST0FT.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST1001T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST1001T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST10T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST10T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST10T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST12T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST12T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST12T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST14T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST14T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST14T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST15T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST15T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST15T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST16T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST16T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST16T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST1703T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST1703T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST1703T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST1704T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST1704T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST1704T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST1706T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST1706T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST1706T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST17T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST17T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST17T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST1802T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST1802T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST1802T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST1804T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST1804T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST1804T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST18T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST18T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST18T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST1F01T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST1F01T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST1F01T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST1F02T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST1F02T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST1FT.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST1FT.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST1FT.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST20T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST20T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST20T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST22T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST22T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST22T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST26T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST26T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST26T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST27T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST27T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST27T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST28T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST28T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST28T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST2901T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST2901T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST2901T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST29T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST29T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST29T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST2AT.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST2AT.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST2AT.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST2BT.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST2BT.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST2BT.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST2DT.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST2DT.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST2DT.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST2ET.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST2ET.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST3001T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST3001T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST3001T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST30T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST30T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST30T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST31T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST31T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST31T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST3501T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST3501T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST3501T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST35T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST35T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST35T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsCKeyPickupStates, sizeof(g_ninoRuinsCKeyPickupStates)},
    {"DAT/ST3BT.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST3BT.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST3BT.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST3C01T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST3C01T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST3CT.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST3CT.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST46T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST46T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST46T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST48T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST48T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST48T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST4BT.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST4BT.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST4BT.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST4DT.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST4DT.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST4DT.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST4FT.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST4FT.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST4FT.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST51T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST51T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST51T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST5301T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST5301T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST5301T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST5302T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST5302T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST5302T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST53T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST53T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST53T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST54T.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST54T.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST54T.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {"DAT/ST5BT.BIN", (void *)&g_risingSmokeFrames, sizeof(g_risingSmokeFrames)},
    {"DAT/ST5BT.BIN", (void *)&g_risingSmokeStates, sizeof(g_risingSmokeStates)},
    {"DAT/ST5BT.BIN", (void *)&g_risingSmokeSteps, sizeof(g_risingSmokeSteps)},
    {0},
};
