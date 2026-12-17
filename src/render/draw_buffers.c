#include "ps1_libgte.h"
#include "ps1_libgpu.h"
#include "game_globals.h"
#include "game_macros.h"
#include "main_video.h"
#include "menu_drawing_data.h"
#include "draw_buffer_setup.h"
#include "main_draw_commands.h"

/* 0x8006C544 */
DrawArea g_screenModeDrawAreas[3][2] = {
    {
        { .rectangle = { 0, 0, 320, 240 } },
        { .rectangle = { 0, 256, 320, 240 } },
    },
    {
        { .rectangle = { 0, 0, 320, 480 } },
        { .rectangle = { 0, 0, 320, 480 } },
    },
    {
        { .rectangle = { 0, 0, 640, 480 } },
        { .rectangle = { 0, 0, 640, 480 } },
    },
};

/* 0x8001136C */
void SetScreenMode(int mode)
{
    DrawArea *areas;
    DrawArea *displayAreas;
    ResetGraph(1);
    g_screenMode = (uint8_t)mode;
    g_displayTransitionCounter = 1;
    areas = &g_screenModeDrawAreas[mode][0];
    displayAreas = &g_screenModeDrawAreas[mode][1];
    SetDefDrawEnv(&g_drawBuffers[0].draw, areas[0].rectangle.x, areas[0].rectangle.y, areas[0].rectangle.w,
                  areas[0].rectangle.h);
    SetDefDispEnv(&g_drawBuffers[1].display, areas[0].rectangle.x, areas[0].rectangle.y, areas[0].rectangle.w,
                  areas[0].rectangle.h);
    if (g_screenWipeActive == 0) {
        SetDefDispEnv(&g_drawBuffers[0].display, displayAreas->rectangle.x, displayAreas->rectangle.y,
                      displayAreas->rectangle.w, displayAreas->rectangle.h);
        SetDefDrawEnv(&g_drawBuffers[1].draw, displayAreas->rectangle.x, displayAreas->rectangle.y,
                      displayAreas->rectangle.w, displayAreas->rectangle.h);
    } else {
        SetDefDispEnv(&g_drawBuffers[0].display, areas[0].rectangle.x, areas[0].rectangle.y, areas[0].rectangle.w,
                      areas[0].rectangle.h);
        SetDefDrawEnv(&g_drawBuffers[1].draw, areas[0].rectangle.x, areas[0].rectangle.y, areas[0].rectangle.w,
                      areas[0].rectangle.h);
    }
    InitializeDrawBuffer(&g_drawBuffers[0]);
    InitializeDrawBuffer(&g_drawBuffers[1]);
    if (mode != 0)
        g_ticksPerFrame = 1;
    else
        g_ticksPerFrame = 2;
    SetGeomOffset(g_screenModeDrawAreas[mode][0].rectangle.w / 2, g_screenModeDrawAreas[mode][0].rectangle.h / 2);
}
