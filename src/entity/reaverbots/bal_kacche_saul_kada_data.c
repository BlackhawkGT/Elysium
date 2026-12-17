#include "bal_kacche_saul_kada_states.h"
#include "entity_helpers.h"
#include "state_tables.h"
#include "scalar_types.h"

void BalKacche_SaulKada_Init(Actor *self);
void BalKacche_SaulKada_RunStep(Actor *self);

/* 0x80100B08 in DAT/ST27T.BIN */
ActorFunc g_balKaccheSaulKadaStates[] = {
    BalKacche_SaulKada_Init,
    BalKacche_SaulKada_RunStep,
    RemoveActorState,
};

/* 0x80100AFC in DAT/ST27T.BIN */
CollisionCylinder g_balKaccheSaulKadaExtraCollisionShapes[1] = {
    { 0, 0, 0, 80, -80, 80 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_bal_kacche_saul_kada_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_balKaccheSaulKadaExtraCollisionShapes, sizeof(g_balKaccheSaulKadaExtraCollisionShapes)},
    {"DAT/ST27T.BIN", (void *)&g_balKaccheSaulKadaStates, sizeof(g_balKaccheSaulKadaStates)},
    {"DAT/ST34T.BIN", (void *)&g_balKaccheSaulKadaExtraCollisionShapes, sizeof(g_balKaccheSaulKadaExtraCollisionShapes)},
    {"DAT/ST34T.BIN", (void *)&g_balKaccheSaulKadaStates, sizeof(g_balKaccheSaulKadaStates)},
    {0},
};
