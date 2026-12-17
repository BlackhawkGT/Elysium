#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "scene_dat_tables.h"

/* 0x800BA924 */
void ChooseNinoRoofFiles(void)
{
    GameplayState *gameplay = &g_gameplayState;
    if (gameplay->storyProgress < 9 || IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED) == 0) {
        g_stageFiles[0x18] = 0x8c;
        if (gameplay->storyProgress == 6) {
            if (IsGameFlagSet(FLAG_NINO_BATTLE_STARTED))
                g_stageSecondFiles[0x18] = 0x93;
            else
                g_stageSecondFiles[0x18] = 0x92;
        } else {
            if (IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED))
                g_stageSecondFiles[0x18] = 0x93;
            else
                g_stageSecondFiles[0x18] = 0x92;
        }
    } else {
        g_stageFiles[0x18] = 0x8f;
        g_stageSecondFiles[0x18] = 0x90;
    }
}

/* 0x800BABFC */
void ChooseCalbaniaBaseFrontFiles(void)
{
    if (g_storyProgress < 8) {
        g_stageFiles[0x1F] = 0xac;
        g_stageSecondFiles[0x1F] = 0xb1;
        return;
    }
    if (g_storyProgress == 8) {
        if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_SCENE_20_REQUESTED) == 0) {
            g_stageFiles[0x1F] = 0xac;
            g_stageSecondFiles[0x1F] = 0xb1;
            return;
        }
        g_stageFiles[0x1F] = 0xad;
        g_stageSecondFiles[0x1F] = 0xae;
        return;
    }
    if (g_storyProgress <= 16) {
        g_stageFiles[0x1F] = 0xad;
        g_stageSecondFiles[0x1F] = 0xae;
        return;
    }
    g_stageFiles[0x1F] = 0xaf;
    g_stageSecondFiles[0x1F] = 0xb0;
}
