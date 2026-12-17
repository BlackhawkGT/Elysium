#include "player_struct.h"
#include "player_views.h"
#include "controller.h"
#include "gameplay_state.h"
#include "input_buttons_functions.h"

/* 0x80046F6C */
void CopyDefaultButtonLayout(Player *object, int layout)
{
    unsigned index = 0;
    do {
        PLAYER_DATA(object)->buttonMap.buttons[index] = g_defaultButtons[layout][index];
        ++index;
    } while (index < 16);
    UsePlayerControls(PLAYER_DATA(object)->buttonMap.buttons); /* native UI */
}

/* 0x80046FA4 */
void LoadControllerButtonConfig(void *object)
{
    ControllerState *pad = &g_controller0;
    if ((signed char)pad->type >= 0) {
        if (pad->type == CONTROLLER_TYPE_ANALOG) {
            CopyDefaultButtonLayout(object, (signed char)g_gameplayState.buttonSettings.values.analogButtonLayout + 3);
            return;
        }
        CopyDefaultButtonLayout(object, (signed char)g_gameplayState.buttonSettings.values.buttonLayout);
    }
}

/* 0x8006B250 */
/* clang-format off */
uint16_t g_defaultButtons[7][16] = {
    {
        PAD_UP, PAD_DOWN, PAD_L1, PAD_R1, PAD_LEFT, PAD_RIGHT, PAD_L3, PAD_CIRCLE,
        PAD_CROSS, PAD_SQUARE, PAD_TRIANGLE, PAD_L2, 0, PAD_R2, PAD_SELECT, 0,
    },
    {
        PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT, PAD_L1, PAD_R1, PAD_L3, PAD_CIRCLE,
        PAD_CROSS, PAD_SQUARE, PAD_TRIANGLE, PAD_L2, 0, PAD_R2, PAD_SELECT, 0,
    },
    {
        PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT, PAD_L2, PAD_R2, PAD_L3, PAD_CIRCLE,
        PAD_CROSS, PAD_SQUARE, PAD_TRIANGLE, PAD_L1, 0, PAD_R1, PAD_SELECT, 0,
    },
    {
        PAD_UP, PAD_DOWN, PAD_L1, PAD_R1, PAD_LEFT, PAD_RIGHT, PAD_L3, PAD_CIRCLE,
        PAD_CROSS, PAD_SQUARE, PAD_TRIANGLE, PAD_L2, PAD_R3, PAD_R2, PAD_SELECT, 0,
    },
    {
        PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT, PAD_L1, PAD_R1, PAD_L3, PAD_CIRCLE,
        PAD_CROSS, PAD_SQUARE, PAD_TRIANGLE, PAD_L2, PAD_R3, PAD_R2, PAD_SELECT, 0,
    },
    {
        PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT, PAD_L2, PAD_R2, PAD_L3, PAD_CIRCLE,
        PAD_CROSS, PAD_SQUARE, PAD_TRIANGLE, PAD_L1, PAD_R3, PAD_R1, PAD_SELECT, 0,
    },
    {
        PAD_UP, PAD_DOWN, 0, 0, PAD_LEFT, PAD_RIGHT, PAD_L3, PAD_CIRCLE,
        PAD_CROSS | PAD_L2, PAD_SQUARE | PAD_L1, PAD_TRIANGLE | PAD_R1, 0, PAD_R3, PAD_R2, PAD_SELECT, 0,
    },
};
/* clang-format on */
