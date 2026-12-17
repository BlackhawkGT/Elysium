#include "audio_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_data.h"
#include "message_ids.h"
#include "player.h"
#include "race_state.h"
#include "flag_names.h"
#include "sound_names.h"
#include "game_bin_functions.h"
#include "game_player_status.h"

/* 0x800E7B48 */
void RaceCourse_StartRace(SmallEntity *race)
{
    switch (race->phase) {
        case 0:
            g_currentRace->startDelay = 30;
            ++race->phase;
            ResetMessageBox(1, 1);
            OpenMessageBox(1, g_loadedMessages, MESSAGE_RACE_TIMER);
            g_messageValue = g_currentRace->time;
            /* fall through */
        case 1:
            --g_currentRace->startDelay;
            if (!g_currentRace->startDelay)
                ++race->phase;
            break;
        case 2:
            g_currentRace->countdown = CreateSmallEntity();
            if (g_currentRace->countdown) {
                g_currentRace->countdown->flags = 1;
                g_currentRace->countdown->type = 0x29;
                g_currentRace->countdown->subtype = 2;
                g_currentRace->countdown->variant = 0;
                g_currentRace->countdown->statsRow = 0;
                g_currentRace->countdown->spawnFlags |= 4;
            }
            g_currentRace->specialCellCheck = CreateSmallEntity();
            if (g_currentRace->specialCellCheck) {
                g_currentRace->specialCellCheck->flags = 1;
                g_currentRace->specialCellCheck->type = 0x29;
                g_currentRace->specialCellCheck->subtype = 3;
                g_currentRace->specialCellCheck->variant = 0;
                g_currentRace->specialCellCheck->statsRow = 0;
                /* The original ORs in zero here. */
                g_currentRace->specialCellCheck->spawnFlags |= 0;
            }
            ++race->phase;
            break;
        case 3:
            if (*(signed char *)&g_currentRace->countdown->spawn.settings.spawnSetting) {
                uint8_t flags;
                Player *player;
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player = &g_player;
                flags = player->flags;
                player->airborne = 0;
                player->flags = flags | ENTITY_ACTIVE | ENTITY_VISIBLE;
                PlaySoundAlways(MUSIC_CALBANIA_PLAINS_A);
                ClearGameFlag(FLAG_SELECT_MENU_DISABLED);
                race->step = 2;
                ENTITY_RESET_PHASE(race);
            }
            break;
    }
}
