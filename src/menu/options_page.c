#include "area_signal.h"
#include "audio_data.h"
#include "audio_voice_parameters.h"
#include "colors.h"
#include "controller.h"
#include "controller_button_layout.h"
#include "draw_env.h"
#include "effects_small.h"
#include "entity.h"
#include "equipment_page.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "input_buttons_functions.h"
#include "libgpu.h"
#include "main_video_task.h"
#include "menu_drawing.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_flags.h"
#include "message_ids.h"
#include "options_menu.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "texture_pages.h"
#include "zimmerman_variant1_steps.h"

extern void (*g_optionsPageSteps[])(SubScreenMenu *menu);

extern uint32_t g_buttonAssignmentMessages[];

/* 0x801DE974 */
void ShowOptionsPage(SubScreenMenu *menu)
{
    int native = RunOptionsPage(menu); /* native UI */
    if (!native) { /* native UI */
    g_optionsPageSteps[menu->navigation.menu.page](menu);
    } /* end of native UI */
    switch (g_controller0Type & 0xFF) {
        case 4:
        case 7:
            menu->controllerKind = 2;
            break;
        case 0:
            menu->controllerKind = 1;
            break;
        default:
            menu->controllerKind = 0;
            break;
        case 0xfe:
            break;
    }
    if (!native) { /* native UI */
    DrawOptionSettings(menu);
    DrawPageFrame(menu, 3);
    } /* end of native UI */
    menu->cursor = menu->savedCursor;
}

/* 0x801DEAFC */
void RunOptionsMenu(SubScreenMenu *menu)
{
    MoveMenuCursor(menu, 1);
    if (g_controller0.pressed & CONFIRM_BUTTON) {
        menu->navigation.menu.page = g_optionsMenuPages[menu->cursor];
    }
}

/* 0x801DF43C */
void RunLockOnMenu(SubScreenMenu *menu)
{
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            break;
        case 1:
            MoveMenuCursor(menu, 2);
            if (g_controller0.pressed & CONFIRM_BUTTON) {
                menu->navigation.menu.step = g_lockOnMenuNextSteps[menu->cursor];
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 2);
            break;
    }
}

/* 0x801DFA70 */
void RunSoundVolumeMenu(SubScreenMenu *menu)
{
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            break;
        case 1:
            MoveMenuCursor(menu, 2);
            if (g_controller0.pressed & CONFIRM_BUTTON) {
                menu->navigation.menu.step = g_soundVolumeMenuNextSteps[menu->cursor];
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 2);
            break;
    }
}

/* 0x801DF66C */
void SetVibration(SubScreenMenu *menu)
{
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            menu->savedCursor = g_vibrationOff;
            menu->cursor = menu->savedCursor;
            break;
        case 1:
            MoveMenuCursor(menu, 2);
            switch (g_vibrationChoiceValues[menu->cursor]) {
                case 3: {
                    GameplayState *state = &g_gameplayState;
                    if ((signed char)state->buttonSettings.values.vibrationOff == 1) {
                        state->buttonSettings.values.vibrationOff = 0;
                        StartVibration(0xa01, 0x41efa);
                        if ((uint8_t)menu->controllerKind == 2) {
                            menu->unusedVibrationState = 1;
                        }
                    }
                    break;
                }
                case 4:
                    g_vibrationOff = 1;
                    break;
            }
            if (g_controller0.pressed & CONFIRM_BUTTON) {
                menu->navigation.menu.step = 2;
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 2);
            break;
    }
    DrawMenuChoices(menu, g_vibrationChoices, -1);
    menu->cursor = menu->savedCursor;
}

/* 0x801DF2B4 */
void SetPointOfView(SubScreenMenu *menu)
{
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            menu->savedCursor = g_gameplayState.buttonSettings.values.invertLook;
            menu->cursor = menu->savedCursor;
            break;
        case 1:
            MoveMenuCursor(menu, 2);
            switch (g_pointOfViewChoiceValues[menu->cursor]) {
                case 3:
                    g_gameplayState.buttonSettings.values.invertLook = 0;
                    break;
                case 4:
                    g_gameplayState.buttonSettings.values.invertLook = 1;
                    break;
            }
            if (g_controller0.pressed & CONFIRM_BUTTON) {
                menu->navigation.menu.step = 2;
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 2);
            break;
    }
    DrawMenuChoices(menu, g_pointOfViewChoices, -1);
    menu->cursor = menu->savedCursor;
}

/* 0x801DF3D8 */
void SetLockOnOptions(SubScreenMenu *menu)
{
    g_lockOnOptionSteps[menu->navigation.menu.step](menu);
    DrawMenuChoices(menu, g_lockOnChoices, -1);
    menu->cursor = menu->savedCursor;
}

/* 0x801DF7C8 */
void SetRubyText(SubScreenMenu *menu)
{
    signed char rubyOff;
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            rubyOff = (signed char)g_gameplayState.messageRubyEnabled == 0;
            menu->savedCursor = rubyOff;
            menu->cursor = rubyOff;
            break;
        case 1:
            MoveMenuCursor(menu, 2);
            switch (g_rubyTextChoiceValues[menu->cursor]) {
                case 4:
                    g_gameplayState.messageRubyEnabled = 0;
                    break;
                case 3:
                    g_gameplayState.messageRubyEnabled = 1;
                    break;
            }
            if (g_controller0.pressed & CONFIRM_BUTTON) {
                menu->navigation.menu.step = 2;
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 2);
            break;
    }
    DrawMenuChoices(menu, g_rubyTextChoices, -1);
    menu->cursor = menu->savedCursor;
}

/* 0x801DF8E8 */
void SetSoundOutput(SubScreenMenu *menu)
{
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            menu->savedCursor = g_gameplayState.monoSound;
            menu->cursor = menu->savedCursor;
            break;
        case 1:
            MoveMenuCursor(menu, 2);
            switch (g_soundOutputChoiceValues[menu->cursor]) {
                case 3:
                    g_gameplayState.monoSound = 0;
                    break;
                case 4:
                    g_gameplayState.monoSound = 1;
                    break;
            }
            if (g_controller0.pressed & CONFIRM_BUTTON) {
                menu->navigation.menu.step = 2;
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 2);
            break;
    }
    DrawMenuChoices(menu, g_soundOutputChoices, -1);
    menu->cursor = menu->savedCursor;
}

/* 0x801DFA0C */
void SetSoundVolume(SubScreenMenu *menu)
{
    g_soundVolumeSteps[menu->navigation.menu.step](menu);
    DrawMenuChoices(menu, g_soundVolumeChoices, -1);
    menu->cursor = menu->savedCursor;
}

/* 0x801DEA2C */
void OpenOptionsPage(SubScreenMenu *menu)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            menu->unusedVibrationState = 0;
            if (g_gameMode == 1) {
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                menu->navigation.menu.step = 1;
                break;
            }
            menu->navigation.menu.step = 2;
        case 2:
            menu->transition = 0;
            menu->navigation.menu.page = 1;
            menu->navigation.menu.step = 0;
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                menu->navigation.menu.step = 2;
            }
            break;
    }
}

/* 0x801E366C */
uint8_t g_optionsMenuPages[12] = {
#if MML2_REGION_JP
    3, 4, 5, 6, 7, 8, 9, 10, 11, 2, 0, 0,
#else
    3, 4, 5, 6, 7, 8, 9, 10, 2, 0, 0, 0,
#endif
};

/* 0x801E3518 */
MenuChoice g_pointOfViewChoices[3] = {
    { .data = { .header = { 2, 2, 0, 0, 0, 0, 0 } } },
#if MML2_REGION_JP
    { .data = { .icon = { 136, 54, 0x6090, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 232, 54, 0x60C0, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
#else
    { .data = { .icon = { 136, 56, 0x6090, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 232, 56, 0x60C0, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
#endif
};

/* 0x801E3684 */
uint8_t g_pointOfViewChoiceValues[4] = { 3, 4, 0, 0 };

/* 0x801E369C */
uint8_t g_lockOnMenuNextSteps[4] = { 3, 4, 0, 0 };

/* 0x801E35A8 */
MenuChoice g_vibrationChoices[3] = {
    { .data = { .header = { 2, 2, 0, 0, 0, 0, 0 } } },
#if MML2_REGION_JP
    { .data = { .icon = { 136, 86, 0x7090, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 232, 86, 0x70C0, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
#else
    { .data = { .icon = { 136, 92, 0x7090, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 232, 92, 0x70C0, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
#endif
};

/* 0x801E36A4 */
uint8_t g_vibrationChoiceValues[4] = { 3, 4, 0, 0 };

/* 0x801E35CC */
MenuChoice g_rubyTextChoices[3] = {
    { .data = { .header = { 2, 2, 0, 0, 0, 0, 0 } } },
    { .data = { .icon = { 136, 102, 0x8030, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 232, 102, 0x8000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
};

/* 0x801E36A8 */
uint8_t g_rubyTextChoiceValues[4] = { 3, 4, 0, 0 };

/* 0x801E35F0 */
MenuChoice g_soundOutputChoices[3] = {
    { .data = { .header = { 2, 2, 0, 0, 0, 0, 0 } } },
#if MML2_REGION_JP
    { .data = { .icon = { 136, 118, 0x8060, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 232, 118, 0x8090, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
#else
    { .data = { .icon = { 136, 110, 0x8060, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 232, 110, 0x8090, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
#endif
};

/* 0x801E36AC */
uint8_t g_soundOutputChoiceValues[4] = { 3, 4, 0, 0 };

/* 0x801E36C4 */
uint8_t g_soundVolumeMenuNextSteps[4] = { 3, 4, 0, 0 };

/* 0x801E353C */
MenuChoice g_lockOnChoices[3] = {
    { .data = { .header = { 2, 2, 0, 0, 0, 0, 0 } } },
#if MML2_REGION_JP
    { .data = { .icon = { 88, 70, 0x7000, 0x7F90, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 184, 70, 0x7030, 0x7F90, ((uint32_t)16 << 16) | 48 } } },
#else
    { .data = { .icon = { 88, 74, 0x7000, 0x7F90, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 184, 74, 0x7030, 0x7F90, ((uint32_t)16 << 16) | 48 } } },
#endif
};

/* JP 0x801E36B0; US 0x801E3A40 */
void (*g_soundVolumeSteps[5])(SubScreenMenu *menu) = {
    RunSoundVolumeMenu, RunSoundVolumeMenu, RunSoundVolumeMenu, AdjustVolume, AdjustVolume,
};

/* 0x801E3614 */
MenuChoice g_soundVolumeChoices[3] = {
    { .data = { .header = { 2, 2, 0, 0, 0, 0, 0 } } },
#if MML2_REGION_JP
    { .data = { .icon = { 88, 134, 0x80C0, 0x7F90, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 184, 134, 0x80E0, 0x7F90, ((uint32_t)16 << 16) | 32 } } },
#else
    { .data = { .icon = { 88, 128, 0x80C0, 0x7F90, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 184, 128, 0x80E0, 0x7F90, ((uint32_t)16 << 16) | 32 } } },
#endif
};

/* JP 0x801DEB54; US 0x801DEB3C */
void CloseOptionsPage(SubScreenMenu *menu)
{
    if (g_gameplayState.gameMode != 1) {
        menu->navigation.menu.step = 2;
    }
    switch (menu->navigation.menu.step) {
        case 0:
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            menu->navigation.menu.step++;
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                menu->navigation.menu.step++;
            }
            break;
        case 2: {
            uint8_t screen = menu->navigation.menu.screen;
            menu->navigation.menu.screen = 1;
            menu->navigation.menu.page = 0;
            menu->navigation.menu.step = 0;
            menu->savedCursor = screen - 3;
            if (g_gameplayState.gameMode == 1) {
                menu->transition = 1;
                menu->nextPage[2] = 4;
                menu->nextPage[0] = 2;
                menu->nextPage[1] = 0;
                /* The Japanese transition closes all five menu boxes. */
#if MML2_REGION_US
                menu->nextPage[3] = 2;
#else
                menu->nextPage[3] = 5;
#endif
            }
            break;
        }
    }
}

/* 0x801DEC48 */
void SetControllerButtons(SubScreenMenu *menu)
{
    uint8_t analog;
    uint8_t layout;
    analog = 0;
    if (g_controller0.type == CONTROLLER_TYPE_ANALOG) {
        analog = 1;
    }
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.step++;
            if (analog) {
                menu->savedCursor = g_gameplayState.buttonSettings.values.analogButtonLayout + 4;
            } else {
                menu->savedCursor = g_gameplayState.buttonSettings.values.buttonLayout;
            }
            menu->openingChoice = g_selectedControllerLayout = menu->cursor = menu->savedCursor;
            break;
        case 1:
            MoveMenuCursor(menu, 2);
            if (analog) {
                if (menu->cursor == 3) {
                    menu->cursor = 8;
                }
                if (menu->cursor < 4) {
                    menu->cursor += 4;
                }
            } else {
                if (menu->cursor == 8) {
                    menu->cursor = 3;
                }
                if (menu->cursor >= 4) {
                    menu->cursor -= 4;
                }
            }
            menu->savedCursor = menu->cursor;
            layout = g_controllerButtonLayouts[menu->cursor];
            if (layout != 7) {
                g_selectedControllerLayout = layout - 3;
            }
            if (g_controller0Pressed & CONFIRM_BUTTON) {
                if (layout == 7) {
                    menu->navigation.menu.step = 7;
                } else {
                    menu->navigation.menu.step = 2;
                }
            }
            break;
        case 2:
            if (g_controllerButtonLayouts[menu->cursor] == 7) {
                g_selectedControllerLayout = g_controllerButtonLayouts[menu->openingChoice] - 3;
            }
            if (analog) {
                g_gameplayState.buttonSettings.values.analogButtonLayout = g_selectedControllerLayout;
                CopyDefaultButtonLayout(&g_player, g_selectedControllerLayout + 3);
            } else {
                g_gameplayState.buttonSettings.values.buttonLayout = g_selectedControllerLayout;
                CopyDefaultButtonLayout(&g_player, g_selectedControllerLayout);
            }
            ReturnToPreviousMenu(menu, 2);
            break;
        case 7:
            if (analog) {
                menu->cursor -= 4;
                DrawMenuChoices(menu, g_controllerButtonChoices, -1);
                menu->cursor += 4;
            } else {
                DrawMenuChoices(menu, g_digitalControllerButtonChoices, -1);
            }
            ChangeButtonAssignment(menu);
            return;
    }
    if (analog) {
        menu->cursor -= 4;
        DrawMenuChoices(menu, g_controllerButtonChoices, -1);
        menu->cursor += 4;
    } else {
        DrawMenuChoices(menu, g_digitalControllerButtonChoices, -1);
    }
    OpenMessageBox(0, g_controllerButtonMessages, menu->cursor);
    DrawControllerButtonLayout(menu, g_controllerButtonLayouts[menu->cursor]);
    menu->cursor = menu->savedCursor;
}

/* 0x801E09B4 */
void DrawVolumeBar(SubScreenMenu *menu, uint32_t screenX, short screenY)
{
    uint32_t *packet;
    uint32_t *ot;
    uint32_t *next;
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[4];
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += 2;
    ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    PRIM_RGBC((SPRT *)packet) = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
    PRIM_XY((SPRT *)packet, 0) = ((uint32_t)screenY << 16) | (screenX & 0xffff);
    PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 144, 0x7f90);
    PRIM_WH((SPRT *)packet) = GPU_WH(64, 16);
    packet += GPU_PACKET_WORDS(SPRT);
    next = packet + GPU_PACKET_WORDS(SPRT);
    ((SPRT *)packet)->tag = PACKET_TAG(next, 4);
    PRIM_RGBC((SPRT *)packet) = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
    PRIM_XY((SPRT *)packet, 0) = ((uint32_t)screenY << 16) | (screenX & 0xffff);
    PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(64, 144, 0x7f90);
    PRIM_WH((SPRT *)packet) = GPU_WH(menu->cursor * 3 + 8, 16);
    *(next - GPU_PACKET_WORDS(SPRT)) = *ot | 0x4000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = next;
}

/* 0x801DFB28 */
void AdjustVolume(SubScreenMenu *menu)
{
    short volume;
    /* The US volume bar sits six pixels higher. */
#if MML2_REGION_US
    enum { volumeBarY = 128 };
#else
    enum { volumeBarY = 134 };
#endif
    switch (menu->navigation.menu.subStep) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.subStep = 1;
            if (menu->navigation.menu.step == 3) {
                volume = g_musicVolume;
            } else {
                volume = g_effectsVolume;
            }
            menu->cursor = menu->savedCursor = (signed char)((volume + 7) >> 3);
            break;
        case 1:
            MoveMenuCursor(menu, 3);
            OpenMessageBox(0, g_volumeMessages, MESSAGE_VOLUME_HELP);
            volume = (short)((uint32_t)menu->cursor << 3);
            if (volume > AUDIO_MAX_VOLUME) {
                volume = AUDIO_MAX_VOLUME;
            }
            if (volume < 0) {
                volume = 0;
            }
            if (menu->navigation.menu.step == 3) {
                g_musicVolume = (signed char)volume;
            } else {
                g_effectsVolume = (signed char)volume;
            }
            if ((g_controller0Pressed & CONFIRM_BUTTON) != 0) {
                menu->navigation.menu.step = 2;
                menu->navigation.menu.subStep = 0;
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 3);
            break;
    }
    if (menu->navigation.menu.step == 3) {
        DrawVolumeBar(menu, 120, volumeBarY);
        menu->cursor = menu->savedCursor;
    } else {
        DrawVolumeBar(menu, 216, volumeBarY);
        menu->cursor = menu->savedCursor;
    }
}

/* 0x801DEF84 */
void ChangeButtonAssignment(SubScreenMenu *menu)
{
    /* Picks one of the preset button layouts through messages. */
    signed char nextMessage = 0;
    signed char layoutBase = 0;
    if (g_controller0.type == CONTROLLER_TYPE_ANALOG) {
        layoutBase = 3;
    }
    switch (menu->navigation.menu.subStep) {
        case 0:
            menu->navigation.menu.subStep++;
            break;
        case 1:
            OpenMessageBox(2, g_buttonAssignmentMessages, MESSAGE_BUTTON_ASSIGNMENT_OFFER_HELP);
            menu->navigation.menu.subStep = 3;
            break;
        case 2:
            ReturnToPreviousMenu(menu, 3);
            if (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) {
                menu->savedCursor = menu->openingChoice;
            } else {
                ReturnToPreviousMenu(menu, 2);
                menu->cursor = menu->savedCursor;
            }
            break;
        case 3:
            if (GetMessageBoxStatus(2) == 0) {
                OpenMessageBox(2, g_buttonAssignmentMessages, MESSAGE_BUTTON_ASSIGNMENT_PLAYED_LEGENDS_ASK);
                menu->navigation.menu.subStep = 10;
            }
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            if (GetMessageBoxStatus(2) == 0) {
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) == 0) {
                    nextMessage = menu->navigation.menu.subStep - 6;
                    if (layoutBase != 0) {
                        g_gameplayState.buttonSettings.values.analogButtonLayout = nextMessage;
                    } else {
                        if (nextMessage == 3) {
                            nextMessage = 0;
                        }
                        g_gameplayState.buttonSettings.values.buttonLayout = nextMessage;
                    }
                    CopyDefaultButtonLayout(&g_player, nextMessage + layoutBase);
                }
                menu->navigation.menu.subStep = 2;
            }
            break;
        case 10:
            if (GetMessageBoxStatus(2) == 0) {
                nextMessage = MESSAGE_BUTTON_ASSIGNMENT_PLAYED_RESIDENT_EVIL_ASK;
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) == 0) {
                    nextMessage = MESSAGE_BUTTON_ASSIGNMENT_MOVED_WELL_ASK;
                }
            }
            break;
        case 11:
            if (GetMessageBoxStatus(2) == 0) {
                nextMessage = MESSAGE_BUTTON_ASSIGNMENT_SUGGEST_TYPE_C;
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) == 0) {
                    nextMessage = MESSAGE_BUTTON_ASSIGNMENT_PREFER_DPAD_ASK;
                }
            }
            break;
        case 12:
            if (GetMessageBoxStatus(2) == 0) {
                nextMessage = MESSAGE_BUTTON_ASSIGNMENT_SUGGEST_TYPE_B;
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) == 0) {
                    nextMessage = MESSAGE_BUTTON_ASSIGNMENT_SUGGEST_TYPE_A;
                }
            }
            break;
        case 13:
            if (GetMessageBoxStatus(2) == 0) {
                nextMessage = MESSAGE_BUTTON_ASSIGNMENT_MOTION_SICKNESS_ASK;
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) == 0) {
                    nextMessage = MESSAGE_BUTTON_ASSIGNMENT_SUGGEST_TYPE_C;
                }
            }
            break;
        case 14:
            if (GetMessageBoxStatus(2) == 0) {
                nextMessage = MESSAGE_BUTTON_ASSIGNMENT_LIKE_CHALLENGES_ASK;
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) == 0) {
                    nextMessage = MESSAGE_BUTTON_ASSIGNMENT_SUGGEST_TYPE_A;
                }
            }
            break;
        case 15:
            if (GetMessageBoxStatus(2) == 0) {
                if (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) {
                    nextMessage = MESSAGE_BUTTON_ASSIGNMENT_SUGGEST_TYPE_C;
                } else if (layoutBase != 0) {
                    nextMessage = MESSAGE_BUTTON_ASSIGNMENT_LIKE_ME_ASK;
                } else {
                    nextMessage = MESSAGE_BUTTON_ASSIGNMENT_SUGGEST_TYPE_B;
                }
            }
            break;
        case 16:
            if (GetMessageBoxStatus(2) == 0) {
                nextMessage = MESSAGE_BUTTON_ASSIGNMENT_SUGGEST_TYPE_B;
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(3)) && layoutBase != 0) {
                    nextMessage = MESSAGE_BUTTON_ASSIGNMENT_SUGGEST_TYPE_D;
                }
            }
            break;
    }
    if ((uint8_t)(nextMessage - 6) < 11) {
        OpenMessageBox(2, g_buttonAssignmentMessages, nextMessage);
        menu->navigation.menu.subStep = nextMessage;
    }
    menu->cursor = menu->savedCursor;
}

/* 0x801DF4F4 */
void ChangeAutoLockOn(SubScreenMenu *menu)
{
    signed char special;
    signed char setting;

    special = menu->navigation.menu.step - 3;
    if (special != 0) {
        setting = g_gameplayState.autoLockSettings.values.specialWeaponAutoLockOn;
    } else {
        setting = g_gameplayState.autoLockSettings.values.mainWeaponAutoLockOn;
    }
    switch (menu->navigation.menu.subStep) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.subStep = 1;
            /* Both arms are the same in the original. */
            if (special != 0) {
                menu->savedCursor = setting;
            } else {
                menu->savedCursor = setting;
            }
            menu->cursor = menu->savedCursor;
            break;
        case 1:
            MoveMenuCursor(menu, 3);
            setting = g_weaponAimChoiceValues[menu->cursor];
            if (setting < 5) {
                if (setting >= 3) {
                    setting -= 3;
                    if (special != 0) {
                        g_gameplayState.autoLockSettings.values.specialWeaponAutoLockOn = setting;
                    } else {
                        g_gameplayState.autoLockSettings.values.mainWeaponAutoLockOn = setting;
                    }
                }
            }
            if ((g_controller0Pressed & CONFIRM_BUTTON) != 0) {
                menu->navigation.menu.step = 2;
                menu->navigation.menu.subStep = 0;
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 3);
            break;
    }
    if (special != 0) {
        DrawMenuChoices(menu, g_specialWeaponAimChoices, -1);
    } else {
        DrawMenuChoices(menu, g_mainWeaponAimChoices, -1);
    }
    menu->cursor = menu->savedCursor;
}
