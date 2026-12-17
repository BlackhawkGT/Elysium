#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_struct.h"
#include "saul_kada_group_triggers.h"

/* 0x800F6A20 */
void SaulKadaRuinsA_StartGroup8Or9ByX(SmallEntity *trigger)
{
    SaulKadaGroupTriggerData *data = SAUL_KADA_GROUP_TRIGGER_DATA(trigger);
    Player *player = &g_player;
    if (data->startFlagSet) {
        trigger->step = 2;
        if (player->position.components.x.parts.units > 8192) {
            data->secondGroup = 0;
            SpawnTriggerGroup(8);
            return;
        }
        data->secondGroup = 1;
        SpawnTriggerGroup(9);
        return;
    }
    trigger->step = 1;
    if (player->position.components.x.parts.units > 8192) {
        data->secondGroup = 0;
        SpawnTriggerGroup(6);
        return;
    }
    data->secondGroup = 1;
    SpawnTriggerGroup(7);
}
