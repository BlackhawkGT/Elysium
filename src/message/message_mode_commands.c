#include "callbacks_entity.h"
#include "controller.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "message_button_names.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_window.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "camera.h"

/* 0x8004DEF8 */
uint32_t ShowOrHideMegaMan(MessageWindow *window)
{
    uint8_t mode;
    window->script += 2;
    mode = *window->script++;
    if (mode)
        g_playerFlags |= ENTITY_VISIBLE;
    else
        g_playerFlags &= ~ENTITY_VISIBLE;
    return MSG_STEP_NEXT;
}

/* When drawing, command FB 2E n moves the pen by n pixels horizontally. */
/* 0x8004DF8C */
void MoveTextX(MessageWindow *window)
{
    window->render += 2;
    window->penX += (signed char)*window->render++;
}

/* Message command FB 30 n draws the window into ordering-table layer n. */
/* 0x8004E01C */
uint32_t SetBoxDrawLayer(MessageWindow *window)
{
    window->script += 2;
    window->layer = *window->script++;
    return MSG_STEP_NEXT;
}

/* 0x8004DF48 */
uint32_t SetPlayerInEventFromText(MessageWindow *window)
{
    uint8_t mode;
    window->script += 2;
    mode = *window->script++;
    if (mode)
        g_playerInvincibleSigned = -1;
    else
        g_playerInvincibleSigned = 0;
    return MSG_STEP_NEXT;
}

/* When drawing, command FB 2F n moves the pen by n pixels vertically (one pixel less without furigana). */
/* 0x8004DFC0 */
void MoveTextY(MessageWindow *window)
{
    window->render += 2;
    window->penY += (signed char)*window->render++;
    if ((signed char)g_gameplayState.messageRubyEnabled == 0)
        window->penY--;
}

/* 0x8004CE90 */
uint32_t SetTalkCameraFromText(MessageWindow *window)
{
    uint8_t mode;
    uint16_t yaw, pitch, roll, distance, height;
    window->script += 2;
    mode = window->script[0];
    yaw = (window->script[1] << 8) | window->script[2];
    pitch = (window->script[3] << 8) | window->script[4];
    roll = (window->script[5] << 8) | window->script[6];
    distance = (window->script[7] << 8) | window->script[8];
    height = (window->script[9] << 8) | window->script[10];
    window->script += 11;
    g_cameraState.blendMode = mode;
    /* The three angles are signed 12-bit values. */
    g_cameraState.blendToView.yaw = (int16_t)(yaw << 4) >> 4;
    g_cameraState.blendToView.pitch = (int16_t)(pitch << 4) >> 4;
    g_cameraState.blendToView.roll = (int16_t)(roll << 4) >> 4;
    g_cameraState.blendToView.distance = distance;
    g_cameraState.blendToView.height = height;
    return MSG_STEP_NEXT;
}
