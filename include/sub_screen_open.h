#ifndef MML2_SUB_SCREEN_OPEN_H
#define MML2_SUB_SCREEN_OPEN_H

#include "game_globals.h"
#include "gpu_primitives.h"
#include "main_disc_file_requests.h"
#include "message_functions.h"
#include "player_struct.h"
#include "sub_screen_menu_state.h"
#include "sub_screen_page_data.h"

#define SUB_SCREEN_INITIAL_DATA 5

typedef struct HighlightPalettes {
    uint16_t colors[32];
} HighlightPalettes;

extern HighlightPalettes g_highlightPalettes;
extern ScreenRect g_highlightPaletteRect;
extern ActorFunc *g_subScreenActorTypes[];

#define g_highlightPalette (g_highlightPalettes.colors)
#define g_pulsedHighlightPalette (g_highlightPalettes.colors + 16)

#endif
