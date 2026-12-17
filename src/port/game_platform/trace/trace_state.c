/* The game's state for the trace (Elysium --trace), from named values only, so that both builds write the same */

#include <stdio.h>

#include "game_globals.h"
#include "game_functions.h"
#include "draw_env.h"
#include "area_door.h"
#include "callbacks_entity.h"
#include "flag_names.h"
#include "message_window.h"
#include "area_transition.h"
#include "audio_state.h"
#include "camera.h"
#include "collision_test.h"
#include "dialogue_event.h"
#include "event_scene.h"
#include "gameplay_state.h"
#include "map_drawing.h"
#include "player_record.h"
#include "player_struct.h"
#include "stage_tables.h"


void DescribeTraceState(char *text, int size)
{
    const EventStep *step = g_eventScene.timeline;
    const uint8_t *camera = (const uint8_t *)&g_cameraState;
    unsigned i;
    int n = snprintf(text, size,
                     " st=%02X/%u ev=%u,%u,%u,%u,%u,%u,%u,%u,%d,%d,%d,%d tl=%d,%u,%d buf=%u,%u cs=",
                     g_gameplayState.location.bytes.stage, g_gameplayState.location.bytes.area, g_eventScene.flags, g_eventScene.event, g_eventScene.part,
                     g_eventScene.cue, g_eventScene.step, g_eventScene.phase, g_eventScene.cuePhase,
                     g_eventScene.cueSubPhase, g_eventScene.counter, g_eventScene.time, g_eventScene.partTime,
                     g_eventScene.cueTime, step ? step->part : -2, step ? step->cue : 0u, step ? step->frames : 0,
                     g_modelBufferIndex, g_mapBufferIndex);
    /* The camera's struct up to the person it faces in a talk, the only member that grows in 64-bit */
    for (i = 0; i < 0xE0 && n + 3 < size; ++i) {
        n += snprintf(text + n, size - n, "%02x", camera[i]);
    }
}
