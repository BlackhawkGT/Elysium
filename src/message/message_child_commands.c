#include "controller.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "life_and_energy.h"
#include "message_functions.h"
#include "message_window.h"
#include "render_data.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "message_flags.h"

/* 0x8004E174 */
uint32_t ChangePlayerLife(MessageWindow *window)
{
    AdjustEntityLife(&g_player, (int16_t)((window->script[2] << 8) | window->script[3]));
    window->script += 4;
    return MSG_STEP_NEXT;
}

/* 0x8004E138 */
uint32_t SetTalkAnimation(MessageWindow *window)
{
    window->script += 2;
    window->talkAnimation = *window->script++;
    ApplyMessageTalkAnimation(window);
    return MSG_STEP_NEXT;
}

/* 0x8004E1D0 */
uint32_t ChangeSpecialWeaponEnergy(MessageWindow *window)
{
    AdjustSpecialWeaponReserve(&g_player, (int16_t)((window->script[2] << 8) | window->script[3]));
    window->script += 4;
    return MSG_STEP_NEXT;
}

/* 0x8004E058 */
uint32_t WaitForButtonOrChildBox(MessageWindow *window)
{
    if (!(window->flags & MSGWIN_WAIT_BUTTON)) {
        window->flags |= MSGWIN_WAIT_BUTTON;
    } else if (!(window->flags & MSGWIN_BUSY)) {
        if ((g_controller0.pressed & CONFIRM_BUTTON) || (g_controller0.held & CANCEL_BUTTON)) {
            window->flags &= ~MSGWIN_WAIT_BUTTON;
            window->script += 3;
        } else if (g_controller0.pressed & PAD_TRIANGLE) {
            uint8_t entry;
            window->flags |= MSGWIN_BUSY;
            entry = window->script[2];
            if (window->textTable)
                window->childWindow = OpenMessageBox(MESSAGE_BOX_ANY_FREE, window->textTable, entry);
        }
    } else if (!GetMessageBoxStatus(window->childWindow)) {
        window->flags &= ~MSGWIN_WAIT_BUTTON;
        window->flags &= ~MSGWIN_BUSY;
        window->script += 3;
    }
    return MSG_STEP_WAIT;
}
