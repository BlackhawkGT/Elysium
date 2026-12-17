#include "state_tables.h"

void WojigaironHomingOrb_Init(SceneObject *self);
void WojigaironHomingOrb_HomeInOnPlayer(SceneObject *self);
void WojigaironHomingOrb_FadeOutAndRemove(SceneObject *self);

/* 0x800F68FC in DAT/ST3302T.BIN */
SceneObjectFunc g_wojigaironHomingOrbStates[] = {
    WojigaironHomingOrb_Init,
    WojigaironHomingOrb_HomeInOnPlayer,
    WojigaironHomingOrb_FadeOutAndRemove,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_wojigairon_homing_orb_data[] = {
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironHomingOrbStates, sizeof(g_wojigaironHomingOrbStates)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironHomingOrbStates, sizeof(g_wojigaironHomingOrbStates)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironHomingOrbStates, sizeof(g_wojigaironHomingOrbStates)},
    {0},
};
