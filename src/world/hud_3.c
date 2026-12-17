#include "dialogue_event.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gauge_updates.h"
#include "gauges.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "texture_value_animation.h"
#include "units.h"
#include "world_functions.h"
#include "main_video_task.h"

/* 0x800DC19C */
GaugeSlide g_gaugeSlides[5] = {
    /* 0 */ { 0, 8, 6, -46 },
    /* 1 */ { 1, -8, 282, 330 },
    /* 2 */ { 1, -8, 282, 322 },
    /* 3 */ { 1, -16, 304, 464 },
    /* 4 */ { 0, 16, 44, -204 },
};

/* 0x800BD6CC */
void SlideGauge(Gauge *gauge)
{
    GaugeSlide *slide;
    slide = &g_gaugeSlides[gauge->kind];
    switch (gauge->slide) {
        case GAUGE_HIDDEN:
            break;
        case GAUGE_SLIDING_IN:
            if (g_eventSceneFlags != 0 || g_screenFadeDirection != 0 || g_dialogueEvent.active != 0) {
                gauge->slide = GAUGE_SLIDING_OUT;
                break;
            }
            gauge->x += slide->speed;
            if (slide->flag != 0) {
                if (gauge->x > slide->max) {
                    break;
                }
            } else if (gauge->x < slide->max) {
                break;
            }
            gauge->x = slide->max;
            gauge->slide = GAUGE_SHOWN;
            break;
        case GAUGE_SHOWN:
            if (g_eventSceneFlags != 0 || g_screenFadeDirection != 0 || g_dialogueEvent.active != 0) {
                gauge->slide = GAUGE_SLIDING_OUT;
            }
            break;
        case GAUGE_SLIDING_OUT:
            gauge->x -= slide->speed;
            if (slide->flag != 0) {
                if (gauge->x < slide->min) {
                    break;
                }
            } else if (gauge->x > slide->min) {
                break;
            }
            gauge->x = slide->min;
            gauge->slide = GAUGE_HIDDEN;
            break;
    }
}
