#include "blitzkrieg.h"
#include "blitzkrieg_states.h"
#include "game_functions.h"
#include "state_tables.h"

void Blitzkrieg_Variant1_Init(Actor *self);
void Blitzkrieg_Variant1_RunSceneSteps(Actor *self);
void Teisel_Kimotoma_WaitForCue1(Actor *self, EventScene *scene);
void Blitzkrieg_Variant1_TurnAroundOnCue5(Actor *self, EventScene *scene);
void Blitzkrieg_Variant1_FreezeAnimationOnCue6(Actor *self, EventScene *scene);
void Blitzkrieg_Variant1_ResumeAnimationOnCue7(Actor *self, EventScene *scene);
void Blitzkrieg_Variant1_WaitForCue8(Actor *self, EventScene *scene);

/* 0x80101204 in DAT/ST3C01T.BIN */
ActorFunc g_blitzkriegVariant1States[] = {
    Blitzkrieg_Variant1_Init,
    Blitzkrieg_Variant1_RunSceneSteps,
};

/* 0x8010120C in DAT/ST3C01T.BIN */
ActorSceneFunc g_blitzkriegSceneSteps[] = {
    Teisel_Kimotoma_WaitForCue1,
    Blitzkrieg_Variant1_TurnAroundOnCue5,
    Blitzkrieg_Variant1_FreezeAnimationOnCue6,
    Blitzkrieg_Variant1_ResumeAnimationOnCue7,
    Blitzkrieg_Variant1_WaitForCue8,
    DoNothing,
};

void Blitzkrieg_Init(Actor *self);
void Blitzkrieg_RunSurfaceSteps(Actor *self);
void Blitzkrieg_RunBurrowSteps(Actor *self);
void Blitzkrieg_MarkDefeated(Actor *self);

/* 0x80100CD0 */
ActorFunc g_blitzkriegStates[] = {
    Blitzkrieg_Init,
    Blitzkrieg_RunSurfaceSteps,
    Blitzkrieg_RunBurrowSteps,
    Blitzkrieg_MarkDefeated,
};

/* 0x801017FC */
BlitzkriegData *g_blitzkriegData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_blitzkrieg_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegData, sizeof(g_blitzkriegData)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegSceneSteps, sizeof(g_blitzkriegSceneSteps)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegStates, sizeof(g_blitzkriegStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegVariant1States, sizeof(g_blitzkriegVariant1States)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegData, sizeof(g_blitzkriegData)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegSceneSteps, sizeof(g_blitzkriegSceneSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegStates, sizeof(g_blitzkriegStates)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegVariant1States, sizeof(g_blitzkriegVariant1States)},
    {0},
};
