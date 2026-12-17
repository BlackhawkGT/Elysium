#include "demo_cpu.h"
#include "draw_env.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_task_loop.h"
#include "gameplay_render_list.h"
#include "main_flow_functions.h"
#include "map_piece.h"
#include "packet_tags.h"
#include "race_state.h"
#include "scalar_types.h"
#include "world_functions.h"

/* 0x800AD168 */
void TitleTaskLoop(void)
{
    TitleScreen *title = (TitleScreen *)&g_titleState;
    for (;;) {
        g_titleStates[title->stateData.bytes.state](title);
        FreeRemovedEntities();
        WaitTaskFrames(1);
    }
}
