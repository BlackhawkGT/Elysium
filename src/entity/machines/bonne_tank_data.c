#include "state_tables.h"
#include "townsperson_kimotoma_states.h"
#include "bonne_tank_scene_steps.h"
#include "game_functions.h"
#include "scalar_types.h"

void BonneTank_Init(Actor *self);
void BonneTank_RunVariant(Actor *self);

/* 0x80100B70 in DAT/ST3CT.BIN and DAT/ST3C01T.BIN */
ActorFunc g_bonneTankStates[] = {
    BonneTank_Init,
    BonneTank_RunVariant,
};

void BonneTank_RunSceneStep(Actor *self);
void BonneTank_RunVariant3Scene(Actor *self);
void BonneTank_RunVariant4Scene(Actor *self);
void BonneTank_RunStateAndSpawnRisingSmoke(Actor *self);
void Teisel_Kimotoma_WaitForCue1(Actor *self, EventScene *scene);
void BonneTank_WaitForCue4(Actor *self, EventScene *scene);
void BonneTank_PlayCueFaces(Actor *self, EventScene *scene);
void BonneTank_PlayVariant4Cues(Actor *self, EventScene *scene);

/* 0x80100B80 in DAT/ST3C01T.BIN */
ActorFunc g_bonneTankSceneVariants[] = {
    BonneTank_RunSceneStep,     BonneTank_RunSceneStep,     BonneTank_RunSceneStep,
    BonneTank_RunVariant3Scene, BonneTank_RunVariant4Scene, BonneTank_RunStateAndSpawnRisingSmoke,
};

/* 0x80100B98 in DAT/ST3C01T.BIN */
ActorSceneFunc g_bonneTankSceneSteps[] = {
    Teisel_Kimotoma_WaitForCue1,
    BonneTank_WaitForCue4,
    BonneTank_PlayCueFaces,
};

/* 0x80100BA8 in DAT/ST3C01T.BIN */
ActorSceneFunc g_bonneTankVariant4SceneSteps[] = {
    BonneTank_PlayVariant4Cues,
};

void BonneTank_PlayVariant3Cues(Actor *self, EventScene *scene);

/* 0x80100BA4 in DAT/ST3C01T.BIN */
ActorSceneFunc g_bonneTankVariant3SceneSteps[] = {
    BonneTank_PlayVariant3Cues,
};

/* 0x80100BAC in DAT/ST3C01T.BIN */
ActorSceneFunc g_bonneTankVariant5SceneSteps[] = {
    DoNothing,
};

/* 0x800F9424 in DAT/ST2901T.BIN */
uint8_t g_bonneTankTurnDelays[16] = {
    60, 45, 60, 75, 60, 45, 60, 75, 45, 60, 30, 60, 75, 60, 30, 60,
};

/* 0x800F9444 in DAT/ST2901T.BIN */
uint8_t g_leopordoSightDelays[24] = {
    90, 120, 90, 60, 90, 120, 90, 60, 90, 60, 90, 120, 90, 30, 90, 120, 241, 22, 241, 21, 239, 22, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_bonne_tank_data[] = {
    {"DAT/ST2901T.BIN", (void *)&g_bonneTankTurnDelays, sizeof(g_bonneTankTurnDelays)},
    {"DAT/ST2901T.BIN", (void *)&g_leopordoSightDelays, sizeof(g_leopordoSightDelays)},
    {"DAT/ST29T.BIN", (void *)&g_bonneTankTurnDelays, sizeof(g_bonneTankTurnDelays)},
    {"DAT/ST29T.BIN", (void *)&g_leopordoSightDelays, sizeof(g_leopordoSightDelays)},
    {"DAT/ST3BT.BIN", (void *)&g_bonneTankTurnDelays, sizeof(g_bonneTankTurnDelays)},
    {"DAT/ST3BT.BIN", (void *)&g_leopordoSightDelays, sizeof(g_leopordoSightDelays)},
    {"DAT/ST3C01T.BIN", (void *)&g_bonneTankSceneSteps, sizeof(g_bonneTankSceneSteps)},
    {"DAT/ST3C01T.BIN", (void *)&g_bonneTankSceneVariants, sizeof(g_bonneTankSceneVariants)},
    {"DAT/ST3C01T.BIN", (void *)&g_bonneTankStates, sizeof(g_bonneTankStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_bonneTankVariant3SceneSteps, sizeof(g_bonneTankVariant3SceneSteps)},
    {"DAT/ST3C01T.BIN", (void *)&g_bonneTankVariant4SceneSteps, sizeof(g_bonneTankVariant4SceneSteps)},
    {"DAT/ST3C01T.BIN", (void *)&g_bonneTankVariant5SceneSteps, sizeof(g_bonneTankVariant5SceneSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_bonneTankSceneSteps, sizeof(g_bonneTankSceneSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_bonneTankSceneVariants, sizeof(g_bonneTankSceneVariants)},
    {"DAT/ST3CT.BIN", (void *)&g_bonneTankStates, sizeof(g_bonneTankStates)},
    {"DAT/ST3CT.BIN", (void *)&g_bonneTankVariant3SceneSteps, sizeof(g_bonneTankVariant3SceneSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_bonneTankVariant4SceneSteps, sizeof(g_bonneTankVariant4SceneSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_bonneTankVariant5SceneSteps, sizeof(g_bonneTankVariant5SceneSteps)},
    {0},
};
