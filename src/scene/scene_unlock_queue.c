#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_update.h"
#include "item_ids.h"
#include "items.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x80051A34 */
void SetGameFlagAndAppendToLog(int flag, uint8_t value)
{
    int i;
    SaveGameplayState *state = &g_saveGameplayState;
    for (i = 0; i < 32; i++) {
        if (state->rollDiaryEntries[i] == 0xff)
            break;
    }
    SetGameFlag(flag + FLAG_ROLL_DIARY_ENTRY_BASE);
    /* When the diary is full, this writes the byte after it. */
    ((uint8_t *)state + i)[offsetof(SaveGameplayState, rollDiaryEntries)] = value | 0x80;
}

/* 0x80051594 */
void SetUnlockFlagsFromProgress(void)
{
    GameplayState *state = &g_gameplayState;
    int i = 1;
    do {
        if (!IsGameFlagSet(i + FLAG_ROLL_DIARY_ENTRY_BASE))
            switch (i - 1) {
                case 0:
                    if (IsGameFlagSet(FLAG_ROLLS_ROOM_PROP_3_SHOWN))
                        SetGameFlagAndAppendToLog(1, 1);
                    break;
                case 1:
                    if (IsGameFlagSet(FLAG_ROLLS_ROOM_PROP_1_SHOWN))
                        SetGameFlagAndAppendToLog(2, 2);
                    break;
                case 2:
                    if (IsGameFlagSet(FLAG_ROLLS_ROOM_PROP_2_SHOWN))
                        SetGameFlagAndAppendToLog(3, 3);
                    break;
                case 3:
                    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_CLASS_A_LICENSE))
                        SetGameFlagAndAppendToLog(4, 4);
                    break;
                case 4:
                    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_CLASS_S_LICENSE))
                        SetGameFlagAndAppendToLog(5, 5);
                    break;
                case 5:
                    if (IsGameFlagSet(FLAG_ROLL_BEHAVIOR_TALK_DONE))
                        SetGameFlagAndAppendToLog(6, 6);
                    break;
                case 6: {
                    int unlocked = 1;
                    if (!state->storyProgress)
                        unlocked = IsGameFlagSet(FLAG_FLUTTER_BRIDGE_SCENE_4C_SEEN) != 0;
                    if (unlocked && !IsGameFlagSet(FLAG_FLUTTER_FIRE_DAMAGE_UNREPAIRED))
                        SetGameFlagAndAppendToLog(7, 7);
                    break;
                }
                case 7:
                    if (IsGameFlagSet(FLAG_FLUTTER_BATHROOM_SCENE_SEEN))
                        SetGameFlagAndAppendToLog(8, 8);
                    break;
                case 8:
                    if (!IsGameFlagSet(FLAG_POKTE_VILLAGE_UNHARMED) && IsGameFlagSet(FLAG_POKTE_VILLAGE_REPAIRS_PAID))
                        SetGameFlagAndAppendToLog(9, 9);
                    break;
#if MML2_REGION_JP
                /* Only the Japanese version checks the tenth diary entry. */
                case 9:
                    if (IsGameFlagSet(FLAG_POKTE_MAYORS_PRIZE_RECEIVED))
                        SetGameFlagAndAppendToLog(10, 10);
                    break;
#endif
                case 10:
                    if (IsGameFlagSet(FLAG_KIMOTOMA_FOUNDER_STATUE_FUNDED))
                        SetGameFlagAndAppendToLog(11, 11);
                    break;
                case 11:
                    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_TWINS_LETTER_1))
                        SetGameFlagAndAppendToLog(12, 12);
                    break;
            }
    } while (++i <= 12);
    switch (state->storyProgress) {
        case 0:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 13) && IsGameFlagSet(FLAG_FLUTTER_BRIDGE_SCENE_4C_SEEN)) {
                if (IsGameFlagSet(FLAG_FLUTTER_KITCHEN_FIRE_PUT_OUT))
                    SetGameFlagAndAppendToLog(13, 19);
                else
                    SetGameFlagAndAppendToLog(13, 20);
            }
            break;
        case 1:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE)) {
                if (IsGameFlagSet(FLAG_ROLL_KNOCKED_OUT_IN_CALINCA_TUNDRA))
                    SetGameFlagAndAppendToLog(0, 18);
                else if (IsGameFlagSet(FLAG_ROLL_HIT_IN_CALINCA_TUNDRA))
                    SetGameFlagAndAppendToLog(0, 17);
                else
                    SetGameFlagAndAppendToLog(0, 16);
            }
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 14) && IsGameFlagSet(FLAG_ICEFIELD_A_HINT_1E_SHOWN))
                SetGameFlagAndAppendToLog(14, 21);
            break;
        case 2:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 15) && IsGameFlagSet(FLAG_SULPHUR_BOTTOM_SCENE_64_SEEN))
                SetGameFlagAndAppendToLog(15, 22);
            break;
        case 4:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 16))
                SetGameFlagAndAppendToLog(16, 23);
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 17) && IsGameFlagSet(FLAG_GALGALFUMMI_DEFEATED))
                SetGameFlagAndAppendToLog(17, 24);
            break;
        case 5:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 18))
                SetGameFlagAndAppendToLog(18, 25);
            break;
        case 7:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 19) && IsGameFlagSet(0x582))
                SetGameFlagAndAppendToLog(19, 26);
            break;
        case 9:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 20))
                SetGameFlagAndAppendToLog(20, 27);
            break;
        case 10:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 21))
                SetGameFlagAndAppendToLog(21, 28);
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 22) && IsGameFlagSet(ITEM_FLAG_BASE + ITEM_SECOND_KEY))
                SetGameFlagAndAppendToLog(22, 29);
            break;
        case 11:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 23))
                SetGameFlagAndAppendToLog(23, 30);
            break;
        case 13:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 24))
                SetGameFlagAndAppendToLog(24, 31);
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 25) && IsGameFlagSet(ITEM_FLAG_BASE + ITEM_THIRD_KEY))
                SetGameFlagAndAppendToLog(25, 32);
            break;
        case 14:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 26))
                SetGameFlagAndAppendToLog(26, 33);
            break;
        case 16:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 27))
                SetGameFlagAndAppendToLog(27, 34);
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 28) && IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FOURTH_KEY))
                SetGameFlagAndAppendToLog(28, 35);
            break;
        case 18:
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 29))
                SetGameFlagAndAppendToLog(29, 36);
            if (!IsGameFlagSet(FLAG_ROLL_DIARY_ENTRY_BASE + 30))
                SetGameFlagAndAppendToLog(30, 37);
            break;
    }
}
