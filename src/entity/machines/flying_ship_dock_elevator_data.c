#include "game_globals.h"
#include "effect_functions.h"
#include "flying_ship_dock_elevator.h"
#include "flying_ship_dock_elevator_spawning.h"
#include "state_tables.h"
#include "scalar_types.h"

void FlyingShipDockElevator_Init(Model *self);
void FlyingShipDockElevator_RunStep(Model *self);
void FlyingShipDockElevator_MoveToTargetHeight(Model *self);

/* 0x801077FC in DAT/ST1703T.BIN */
CollisionShape g_flyingShipDockElevatorCollisionShape[2] = {
    { -32, 32, -32, 0, -32, 32 },
    { 0, 0, 0, 48, -160, 160 },
};

/* 0x80107814 in DAT/ST1703T.BIN */
ModelFunc g_flyingShipDockElevatorStates[] = {
    FlyingShipDockElevator_Init,
    FlyingShipDockElevator_RunStep,
};

/* 0x8010781C in DAT/ST1703T.BIN */
ModelFunc g_flyingShipDockElevatorSteps[] = {
    FlyingShipDockElevator_WaitForSwitch,
    FlyingShipDockElevator_MoveToTargetHeight,
    FlyingShipDockElevator_UnloadProps,
};

/* 0x80107828 in DAT/ST1703T.BIN */
uint8_t g_flyingShipDockElevatorChildSettings[2] = {
    0x19,
    0xf,
};

/* 0x8010782A in DAT/ST1703T.BIN - unused bytes */
uint16_t g_flyingShipDockElevatorChildSettingsPadding = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_flying_ship_dock_elevator_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockElevatorChildSettings, sizeof(g_flyingShipDockElevatorChildSettings)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockElevatorChildSettingsPadding, sizeof(g_flyingShipDockElevatorChildSettingsPadding)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockElevatorCollisionShape, sizeof(g_flyingShipDockElevatorCollisionShape)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockElevatorStates, sizeof(g_flyingShipDockElevatorStates)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockElevatorSteps, sizeof(g_flyingShipDockElevatorSteps)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockElevatorChildSettings, sizeof(g_flyingShipDockElevatorChildSettings)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockElevatorChildSettingsPadding, sizeof(g_flyingShipDockElevatorChildSettingsPadding)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockElevatorCollisionShape, sizeof(g_flyingShipDockElevatorCollisionShape)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockElevatorStates, sizeof(g_flyingShipDockElevatorStates)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockElevatorSteps, sizeof(g_flyingShipDockElevatorSteps)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockElevatorChildSettings, sizeof(g_flyingShipDockElevatorChildSettings)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockElevatorChildSettingsPadding, sizeof(g_flyingShipDockElevatorChildSettingsPadding)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockElevatorCollisionShape, sizeof(g_flyingShipDockElevatorCollisionShape)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockElevatorStates, sizeof(g_flyingShipDockElevatorStates)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockElevatorSteps, sizeof(g_flyingShipDockElevatorSteps)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockElevatorChildSettings, sizeof(g_flyingShipDockElevatorChildSettings)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockElevatorChildSettingsPadding, sizeof(g_flyingShipDockElevatorChildSettingsPadding)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockElevatorCollisionShape, sizeof(g_flyingShipDockElevatorCollisionShape)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockElevatorStates, sizeof(g_flyingShipDockElevatorStates)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockElevatorSteps, sizeof(g_flyingShipDockElevatorSteps)},
    {0},
};
