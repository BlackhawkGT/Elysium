#ifndef MML2_MAP_PAGE_MENU_H
#define MML2_MAP_PAGE_MENU_H

#include "game_functions.h"
#include "game_globals.h"
#include "controller.h"
#include "gameplay_state.h"
#include "map_screen.h"
#include "minimap_runtime_state.h"
#include "message_data.h"
#include "message_flags.h"
#include "menus.h"

typedef union MapMenuData {
    MapScreenRuntimeState runtime;
    MapScreen screen;
} MapMenuData;

extern void (*g_mapPageSteps[6])(SubScreenMenu *menu);
extern signed char g_minimapChoice;
extern uint32_t g_mapPageMessages[];

void ShowMapPage(SubScreenMenu *menu);
void SetMiniMapDisplay(SubScreenMenu *menu);
void ViewCurrentLocation(SubScreenMenu *menu);
void DrawSubScreenMapWindow(SubScreenMenu *menu);
uint32_t ClampMapScroll(void);
void DrawMapScrollArrows(uint32_t color, uint32_t scrollEdges);
void DrawStageLocationName(void);

#endif
