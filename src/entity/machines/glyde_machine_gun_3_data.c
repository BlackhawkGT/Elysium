#include "entity_helpers.h"
#include "state_tables.h"

void GlydeMachineGun_Init(Actor *self);
void GlydeMachineGun_RunStep(Actor *self);
void GlydeMachineGun_ExplodeAndSmoke(Actor *self);

/* 0x80102480 in DAT/ST3001T.BIN */
ActorFunc g_glydeMachineGunStates[] = {
    GlydeMachineGun_Init,
    GlydeMachineGun_RunStep,
    GlydeMachineGun_ExplodeAndSmoke,
    RemoveActorState,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_machine_gun_3_data[] = {
    {"DAT/ST3001T.BIN", (void *)&g_glydeMachineGunStates, sizeof(g_glydeMachineGunStates)},
    {"DAT/ST30T.BIN", (void *)&g_glydeMachineGunStates, sizeof(g_glydeMachineGunStates)},
    {"DAT/ST31T.BIN", (void *)&g_glydeMachineGunStates, sizeof(g_glydeMachineGunStates)},
    {0},
};
