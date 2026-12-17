#include "calinca_tundra_stage.h"
#include "encounters.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "stage_functions.h"
#include "main_resource_slots.h"

/* 0x800EECD0 */
void SwitchEncountersByPlayerX(SmallEntity *spawner)
{
    Actor *actor;
    int i;
    switch (spawner->phase) {
        case 0:
            if (g_playerEntity.position.components.x.parts.units > -3584) {
                g_stageEncounters->picks = g_calincaTundraAEncounterPicks;
                SetGameFlag(0x680);
            } else {
                g_stageEncounters->picks = g_calincaTundraAEncounterPicks;
                ClearGameFlag(0x680);
            }
            if (g_playerEntity.position.components.x.parts.units < -4608) {
                ClearGameFlag(0x683);
                spawner->phase = 1;
            } else if (g_playerEntity.position.components.x.parts.units > -2048) {
                SetSpawnerKindsEnabled(2, 1);
                ClearGameFlag(0x683);
                spawner->phase = 1;
            }
            break;
        case 1:
            if (g_playerEntity.position.components.x.parts.units < -2048 &&
                g_playerEntity.position.components.x.parts.units > -4608) {
                SetSpawnerKindsEnabled(2, 0);
                SetGameFlag(0x683);
                spawner->phase = 0;
            }
            break;
    }
    ClearGameFlag(FLAG_CALINCA_TUNDRA_A_ENEMIES_PRESENT);
    i = 0;
    while (i < 32) {
        i++;
        actor = &g_actors[i];
        /* Roll (0x60) and the snow rabbits (0x7e) don't count as enemies. */
        if ((actor->flags & (ENTITY_ACTIVE | ENTITY_VISIBLE)) != 0 && actor->type != 0x60 && actor->type != 0x7e &&
            actor->type != 0) {
            SetGameFlag(FLAG_CALINCA_TUNDRA_A_ENEMIES_PRESENT);
            if (IsGameFlagSet(0x680) != 0) {
                SetGameFlag(FLAG_CALINCA_TUNDRA_A_ROLL_SCARED);
            }
            return;
        }
    }
}
