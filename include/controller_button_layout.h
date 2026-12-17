#ifndef MML2_CONTROLLER_BUTTON_LAYOUT_H
#define MML2_CONTROLLER_BUTTON_LAYOUT_H

#include "game_functions.h"
#include "game_globals.h"
#include "controller.h"
#include "draw_env.h"
#include "menu_data.h"
#include "menus.h"
#include "packet_tags.h"

typedef struct ControllerButtonLabels {
    uint8_t labels[9];
    uint8_t _09[3];
} ControllerButtonLabels;

extern WindowFramePiece g_controllerButtonLabelSprites[18];
extern ControllerButtonLabels g_controllerButtonLabels[7];
extern uint32_t g_controllerHelpMessages[];
extern uint32_t g_controllerButtonMessages[];
extern uint8_t g_controllerButtonLayouts[9];
extern signed char g_selectedControllerLayout;
void ChangeButtonAssignment(SubScreenMenu *menu);
void DrawControllerButtonLayout(SubScreenMenu *menu, int layout);

#endif
