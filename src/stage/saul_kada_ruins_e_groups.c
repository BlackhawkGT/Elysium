#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_struct.h"
#include "saul_kada_group_triggers.h"

/* 0x800F77F8 */
void SaulKadaRuinsE_StartGroup0Or1ByX(SmallEntity *trigger)
{
    Player *player = &g_player;
    if (!trigger->step) {
        if (player->position.components.x.parts.units > 2048) {
            SpawnTriggerGroup(0);
            trigger->step = 1;
            return;
        }
        SpawnTriggerGroup(1);
        trigger->step = 1;
    }
}
