#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "scene_dat_tables.h"

/* File IDs are indexes into the disc's file table. */

/* 0x800BA758 */
void ChooseCalincaTundraBFiles(void)
{
    if (g_storyProgress == 15) {
        if (IsGameFlagSet(FLAG_STAGE53_SCENE_61_SEEN)) {
            g_stageFiles[0x0E] = 0x62;
            g_stageSecondFiles[0x0E] = 0x63;
            return;
        }
        if (IsGameFlagSet(FLAG_STAGE53_SCENE_60_SEEN)) {
            g_stageFiles[0x0E] = 0x60;
            g_stageSecondFiles[0x0E] = 0x61;
            return;
        }
    }
    g_stageFiles[0x0E] = 0x5f;
    g_stageSecondFiles[0x0E] = 0x64;
}

/* 0x800BA88C */
void ChooseNinoShipDockFiles(void)
{
    uint8_t progress = g_storyProgress;
    if (progress <= 6) {
        if (IsGameFlagSet(FLAG_NINO_SHIP_DOCK_SCENE_3E_SEEN)) {
            g_stageFiles[0x17] = 0x81;
            g_stageSecondFiles[0x17] = 0x8b;
        } else {
            g_stageFiles[0x17] = 0x87;
            g_stageSecondFiles[0x17] = 0x88;
        }
        return;
    }
    g_stageFiles[0x17] = 0x85;
    if (progress == 9) {
        if (IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED)) {
            g_stageSecondFiles[0x17] = 0x8a;
            return;
        }
    }
    g_stageSecondFiles[0x17] = 0x86;
}

/* 0x800BAAB4 */
void ChooseRuminoaAFiles(void)
{
    GameplayState *gameplay = &g_gameplayState;
    if ((gameplay->storyProgress == 6 && IsGameFlagSet(FLAG_NINO_BATTLE_STARTED)) ||
        (gameplay->storyProgress == 9 && IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED))) {
        g_stageFiles[0x1A] = 0x9b;
        g_stageSecondFiles[0x1A] = 0x9c;
    } else {
        g_stageFiles[0x1A] = 0x9a;
        g_stageSecondFiles[0x1A] = 0x9d;
    }
}

/* 0x800BAB40 */
void ChooseRuminoaBFiles(void)
{
    GameplayState *gameplay = &g_gameplayState;
    if ((gameplay->storyProgress == 6 && IsGameFlagSet(FLAG_NINO_BATTLE_STARTED)) ||
        (gameplay->storyProgress == 9 && IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED))) {
        g_stageFiles[0x1B] = 0x9f;
        g_stageSecondFiles[0x1B] = 0xa0;
    } else {
        g_stageFiles[0x1B] = 0x9e;
        g_stageSecondFiles[0x1B] = 0xa1;
    }
}

/* 0x800BAE88 */
void ChooseNinoRuinsAFiles(void)
{
    if (g_currentArea == 7) {
        g_stageFiles[0x35] = 0xef;
    } else if (IsGameFlagSet(FLAG_FIRST_KLAYMOOR_DEFEATED) && !IsGameFlagSet(FLAG_SECOND_KLAYMOOR_DEFEATED)) {
        g_stageFiles[0x35] = 0xed;
    } else {
        g_stageFiles[0x35] = 0xec;
    }
    if (g_currentArea == 7)
        g_stageSecondFiles[0x35] = 0xee;
    else
        g_stageSecondFiles[0x35] = 0xf0;
}

/* 0x800BAFA0 */
void ChooseFilesByStoryFlags(void)
{
    if (g_storyProgress == 15) {
        if (IsGameFlagSet(FLAG_STAGE53_SCENE_61_SEEN)) {
            g_stageFiles[0x53] = 0x139;
            g_stageSecondFiles[0x53] = 0x13a;
            return;
        }
        if (IsGameFlagSet(FLAG_STAGE53_SCENE_60_SEEN)) {
            g_stageFiles[0x53] = 0x137;
            g_stageSecondFiles[0x53] = 0x138;
            return;
        }
    }
    g_stageFiles[0x53] = 0x136;
    g_stageSecondFiles[0x53] = 0x13c;
}

/* 0x800BAD00 */
void ChooseSaulKadaRuinsAFiles(void)
{
    if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_KEY_FOUND) && IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_FLOOR_KEY))
        g_stageFiles[0x26] = 0xc3;
    else
        g_stageFiles[0x26] = 0xc2;
}

/* 0x800BAD48 */
void ChooseSaulKadaRuinsBFiles(void)
{
    if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_KEY_FOUND) && IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_B_RELEASED) &&
        IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_C_RELEASED))
        g_stageFiles[0x27] = 0xc6;
    else
        g_stageFiles[0x27] = 0xc5;
}

/* 0x800BADE8 */
void ChooseGlydesBaseAFiles(void)
{
    if (IsGameFlagSet(FLAG_GLYDES_BASE_PILOTS_DEFEATED)) {
        g_stageFiles[0x30] = 0xdf;
        g_stageSecondFiles[0x30] = 0xe0;
    } else {
        g_stageFiles[0x30] = 0xde;
        g_stageSecondFiles[0x30] = 0xe1;
    }
}

/* 0x800BAE38 */
void ChooseSaulKadaRuinsDFiles(void)
{
    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_FLOOR_KEY)) {
        g_stageFiles[0x33] = 0xe6;
        g_stageSecondFiles[0x33] = 0xe8;
    } else {
        g_stageFiles[0x33] = 0xe6;
        g_stageSecondFiles[0x33] = 0xe9;
    }
}

/* 0x800BA9D8 */
void ChooseDefensePlatformCFiles(void)
{
    uint8_t progress;
    g_stageFiles[0x19] = 0x94;
    g_stageSecondFiles[0x19] = 0x99;
    progress = g_storyProgress;
    switch (progress) {
        case 6:
            if (!IsGameFlagSet(FLAG_NINO_BATTLE_OVER) &&
                (IsGameFlagSet(FLAG_NINO_BATTLE_STARTED) || (IsGameFlagSet(0x580) && IsGameFlagSet(0x581)))) {
                g_stageFiles[0x19] = 0x97;
                g_stageSecondFiles[0x19] = 0x98;
            }
            break;
        case 9:
            if (IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED) && !IsGameFlagSet(FLAG_NINO_ROOF_COUNTER_FULL)) {
                g_stageFiles[0x19] = 0x97;
                g_stageSecondFiles[0x19] = 0x98;
            }
            break;
    }
}

/* 0x800BA840 */
void ChooseMandaRuinsBFiles(void)
{
    if (IsGameFlagSet(FLAG_MANDA_RUINS_B_BOLA_DEFEATED) || g_gameplayState.storyProgress > 4) {
        g_stageFiles[0x13] = 0x74;
    } else {
        g_stageFiles[0x13] = 0x76;
    }
}

/* 0x800BA728 */
void ChooseCalincaTundraAFiles(void)
{
    if (g_gameplayState.storyProgress < 15) {
        g_stageFiles[0x0D] = 0x5C;
        return;
    }
    g_stageFiles[0x0D] = 0x5D;
}

/* 0x800BA7E0 */
void ChooseIcefieldAFiles(void)
{
    if (g_gameplayState.storyProgress < 2) {
        g_stageSecondFiles[0x10] = 0x6B;
        return;
    }
    g_stageSecondFiles[0x10] = 0x6A;
}

/* 0x800BA810 */
void ChooseIcefieldBFiles(void)
{
    if (g_gameplayState.storyProgress < 2) {
        g_stageSecondFiles[0x11] = 0x6F;
        return;
    }
    g_stageSecondFiles[0x11] = 0x6D;
}

/* 0x800BABCC */
void ChooseIcefieldCFiles(void)
{
    if (g_gameplayState.storyProgress < 2) {
        g_stageSecondFiles[0x1D] = 0xA9;
        return;
    }
    g_stageSecondFiles[0x1D] = 0xA7;
}

/* 0x800BACB8 */
void ChoosePokteVillageFiles(void)
{
    if (g_gameplayState.storyProgress < 4) {
        g_stageFiles[0x25] = 0xBC;
        g_stageSecondFiles[0x25] = 0xC1;
        return;
    }
    g_stageFiles[0x25] = 0xBE;
    g_stageSecondFiles[0x25] = 0xBF;
}

/* 0x800BADA0 */
void ChooseKimotomaAFiles(void)
{
    if (g_gameplayState.storyProgress < 13) {
        g_stageFiles[0x29] = 0xCC;
        g_stageSecondFiles[0x29] = 0xCF;
        return;
    }
    g_stageFiles[0x29] = 0xCD;
    g_stageSecondFiles[0x29] = 0xCE;
}

/* 0x800BAF10 */
void ChooseStage39Files(void)
{
    if (g_gameplayState.storyProgress < 17) {
        g_stageFiles[0x39] = 0xF7;
        g_stageSecondFiles[0x39] = 0xFA;
        return;
    }
    g_stageFiles[0x39] = 0xF8;
    g_stageSecondFiles[0x39] = 0xF9;
}

/* 0x800BAF58 */
void ChooseKimotomaFFiles(void)
{
    if (g_gameplayState.storyProgress < 13) {
        g_stageFiles[0x3C] = 0x101;
        g_stageSecondFiles[0x3C] = 0x106;
        return;
    }
    g_stageFiles[0x3C] = 0x103;
    g_stageSecondFiles[0x3C] = 0x104;
}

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
