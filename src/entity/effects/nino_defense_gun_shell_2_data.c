#include "nino_defense_gun_shell.h"
#include "state_tables.h"

uint32_t NinoDefenseGunShell_LaunchMissile(SceneObject *missile, HitRecord *hit);
uint32_t NinoDefenseGunShell_FlyMissile(SceneObject *self, HitRecord *hit);

/* 0x80104D7C in DAT/ST15T.BIN */
NinoDefenseGunShellStateFunc g_ninoDefenseGunShellStates[] = {
    NinoDefenseGunShell_LaunchMissile,
    NinoDefenseGunShell_FlyMissile,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_nino_defense_gun_shell_2_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_ninoDefenseGunShellStates, sizeof(g_ninoDefenseGunShellStates)},
    {"DAT/ST16T.BIN", (void *)&g_ninoDefenseGunShellStates, sizeof(g_ninoDefenseGunShellStates)},
    {"DAT/ST46T.BIN", (void *)&g_ninoDefenseGunShellStates, sizeof(g_ninoDefenseGunShellStates)},
    {0},
};
