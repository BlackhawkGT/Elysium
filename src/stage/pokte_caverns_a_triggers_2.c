#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "pokte_caverns.h"
#include "stage_data.h"
#include "stage_functions.h"
#include "main_resource_bits.h"

/* 0x800FCB6C */
void PokteCavernsA_SpawnMirumijeeAmbushByPlayerZ(SmallEntity *trigger)
{
    SmallEntity *ambush;
    if (!trigger->step) {
        SpawnTriggerGroup(2);
        if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_1)) {
            if (g_playerPosZHigh16 < -2816) {
                ambush = CreateSmallEntity();
                if (ambush) {
                    ambush->flags = ENTITY_ACTIVE;
                    ambush->type = 0x12;
                    ambush->variant = 1;
                    ambush->position.x = -1024;
                    ambush->position.y = -512;
                    ambush->position.z = -1536;
                    ambush->spawn.settings.spawnSetting = 0;
                    ambush->spawn.settings.spawnSetting2 = 8;
                    ambush->spawn.settings.spawnSetting3 = 5;
                    ambush->spawn.settings.spawnSetting4 = 5;
                }
            } else {
                ambush = CreateSmallEntity();
                if (ambush) {
                    ambush->flags = ENTITY_ACTIVE;
                    ambush->type = 0x12;
                    ambush->variant = 1;
                    ambush->position.x = -1024;
                    ambush->position.y = -512;
                    ambush->position.z = -1536;
                    *(signed char *)&ambush->spawn.settings.spawnSetting = -0x40;
                    ambush->spawn.settings.spawnSetting2 = 8;
                    ambush->spawn.settings.spawnSetting3 = 5;
                    ambush->spawn.settings.spawnSetting4 = 5;
                }
            }
        }
        trigger->step = 1;
    }
}

/* 0x800FCA3C */
void PokteCavernsA_AmbushAtMimic(SmallEntity *self)
{
    FlaggedEntitySpawn *record;
    signed char count;
    uint8_t signal;
    switch (self->step) {
        case 0:
            if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_2)) {
                if (!IsStageFlagSet(STAGE_FLAG_POKTE_CAVERNS_A_MIMIC_DEFEATED)) {
                    record = g_pokteCavernsAMimic;
                    POKTE_CAVERNS_A_AMBUSH_TRIGGER_DATA(self)->placedActor = SpawnPlacedActor(record, 0);
                    self->step = 1;
                    return;
                }
            } else {
                SpawnTriggerGroup(1);
            }
            self->step = 2;
            break;
        case 1:
            if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_2) && !IsStageFlagSet(STAGE_FLAG_POKTE_CAVERNS_A_MIMIC_DEFEATED)) {
                signal = FindAreaSignalForEntity(POKTE_CAVERNS_A_AMBUSH_TRIGGER_DATA(self)->placedActor,
                                                 POKTE_CAVERNS_A_AMBUSH_TRIGGER_DATA(self)->placedActor->variant);
                if (ReadAreaSignal(signal, 2)) {
                    record = g_pokteCavernsAMimicAmbush;
                    count = 0;
                    do {
                        SpawnPlacedActor(&record[count], 1);
                        count++;
                    } while (count < 5);
                    self->step = 2;
                    return;
                }
            }
            break;
        case 2:
            break;
    }
}
