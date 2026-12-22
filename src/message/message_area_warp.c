#include "area_transition.h"
#include "dialogue_event.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_script_encoding.h"
#include "message_window.h"
#include "player.h"
#include "player_struct.h"
#include "scene_event_control.h"

/* clang-format off */
uint8_t g_warpScript[20] = {
    0x02, 0x00, 0x00, 0x00,
    MESSAGE_COMMAND, MSGCMD_WARP_TO_AREA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xff, 0xff
};
/* clang-format on */

/* 0x8004E4A8 */
uint32_t WarpToArea(MessageWindow *window)
{
    uint8_t target = window->script[2];
    short i;
    uint8_t area;
    uint8_t fadeOut;
    uint16_t x, y, z, angle;
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;

    if ((window->flags & MSGWIN_BUSY) == 0) {
        if (g_drawBufferIndex != 0) {
            return MSG_STEP_WAIT;
        }
        for (i = 0; i < 12; i++) {
            g_warpScript[i + 6] = window->script[i + 2];
        }
        area = window->script[3];
        x = (window->script[4] << 8) | window->script[5];
        y = (window->script[6] << 8) | window->script[7];
        z = (window->script[8] << 8) | window->script[9];
        angle = (window->script[10] << 8) | window->script[11];
        fadeOut = window->script[13];
        StartScreenFade(window->script[12], 0);
        transition->state = 2;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = target;
        transition->area = area;
        transition->posX = x;
        transition->posY = y;
        transition->posZ = z;
        transition->angle = angle;
        transition->fadeOut = fadeOut;
        transition->fadeIn = 0xff;
        if (g_gameplayState.location.bytes.stage != target) {
            ResetMessageBox(window->index, 1);
            OpenMessageBox(window->index, g_warpScript, 0);
        }
        StopMessageVoices();
        window->unusedWarpByte = 0;
        window->flags |= MSGWIN_BUSY;
    } else if (g_areaTransition.state == 0) {
        player->flags |= ENTITY_VISIBLE;
        window->script += 14;
        window->flags &= ~MSGWIN_BUSY;
        ResetAllMessageBoxes(1);
        if (g_dialogueEvent.active != 0) {
            EndDialogueEvent();
        }
    }
    return MSG_STEP_WAIT;
}
