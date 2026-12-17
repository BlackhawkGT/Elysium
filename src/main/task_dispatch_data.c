#include "main_task_dispatch.h"
#include "screen_fade_tasks.h"
#include "main_draw_commands.h"
#include "render_functions.h"

void RunScreenWipeStyle1(void);
void RunSpinningScreenWipe(void);
void RunScreenWipeStyle3(void);
void RunScreenWipeStyle4(void);
void RunScreenWipeStyle5(void);
void DrawScreenWipeStyle3(void);
void DrawScreenWipeStyle4(void);

/* 0x80067FE0 */
/* The task of each screen fade or wipe. */
MainTaskFunction g_screenFadeTasks[] = {
    ScreenFadeColorTask, ScreenFadeColorTask, RunScreenWipeStyle1,     RunSpinningScreenWipe, RunScreenWipeStyle3,
    RunScreenWipeStyle4, RunScreenWipeStyle5, RunHorizontalScreenWipe, RunVerticalScreenWipe, RunCenterBoxScreenWipe,
};

/* 0x80068008 */
MainTaskFunction g_screenWipeStyle1Steps[] = {
    PrepareScreenWipe,
    DrawScreenWipeStyle1,
    EndScreenWipe,
};

/* 0x80068014 */
MainTaskFunction g_spinningScreenWipeSteps[] = {
    PrepareScreenWipe,
    DrawSpinningScreenWipe,
    EndScreenWipe,
};

/* 0x80068020 */
MainTaskFunction g_screenWipeStyle3Steps[] = {
    PrepareScreenWipe,
    DrawScreenWipeStyle3,
    EndScreenWipe,
};

/* 0x8006802C */
MainTaskFunction g_screenWipeStyle4Steps[] = {
    PrepareScreenWipe,
    DrawScreenWipeStyle4,
    EndScreenWipe,
};

/* 0x80068038 */
MainTaskFunction g_screenWipeStyle5Steps[] = {
    PrepareScreenWipe,
    DrawScreenWipeStyle5,
    EndScreenWipe,
};

/* JP 0x80068044; US 0x80068248 */
/* The texture position (u, v) of each single-byte character's 12x12 font cell. */
uint8_t g_characterGlyphUvs[256][2] = {
    { 156, 0 },   { 72, 120 },  { 84, 120 },  { 96, 120 },  { 108, 120 }, { 120, 120 }, { 132, 120 }, { 144, 120 },
    { 156, 120 }, { 168, 120 }, { 180, 120 }, { 192, 120 }, { 204, 120 }, { 216, 120 }, { 228, 120 }, { 0, 132 },
    { 12, 132 },  { 24, 132 },  { 36, 132 },  { 48, 132 },  { 60, 132 },  { 72, 132 },  { 84, 132 },  { 96, 132 },
    { 108, 132 }, { 120, 132 }, { 132, 132 }, { 144, 132 }, { 156, 132 }, { 168, 132 }, { 180, 132 }, { 192, 132 },
    { 192, 36 },  { 156, 0 },   { 12, 144 },  { 24, 144 },  { 36, 144 },  { 48, 144 },  { 60, 144 },  { 72, 144 },
    { 204, 0 },   { 216, 0 },   { 84, 144 },  { 96, 144 },  { 108, 144 }, { 228, 36 },  { 132, 144 }, { 180, 36 },
    { 0, 0 },     { 12, 0 },    { 24, 0 },    { 36, 0 },    { 48, 0 },    { 60, 0 },    { 72, 0 },    { 84, 0 },
    { 96, 0 },    { 108, 0 },   { 228, 0 },   { 192, 144 }, { 180, 0 },   { 144, 144 }, { 204, 36 },  { 168, 0 },
    { 120, 0 },   { 0, 12 },    { 12, 12 },   { 24, 12 },   { 36, 12 },   { 48, 12 },   { 60, 12 },   { 72, 12 },
    { 84, 12 },   { 96, 12 },   { 108, 12 },  { 120, 12 },  { 132, 12 },  { 144, 12 },  { 156, 12 },  { 168, 12 },
    { 180, 12 },  { 192, 12 },  { 204, 12 },  { 216, 12 },  { 228, 12 },  { 0, 24 },    { 12, 24 },   { 24, 24 },
    { 36, 24 },   { 48, 24 },   { 60, 24 },   { 48, 120 },  { 60, 120 },  { 156, 0 },   { 156, 0 },   { 156, 0 },
    { 132, 0 },   { 72, 24 },   { 84, 24 },   { 96, 24 },   { 108, 24 },  { 120, 24 },  { 132, 24 },  { 144, 24 },
    { 156, 24 },  { 168, 24 },  { 180, 24 },  { 192, 24 },  { 204, 24 },  { 216, 24 },  { 228, 24 },  { 0, 36 },
    { 12, 36 },   { 24, 36 },   { 36, 36 },   { 48, 36 },   { 60, 36 },   { 72, 36 },   { 84, 36 },   { 96, 36 },
    { 108, 36 },  { 120, 36 },  { 132, 36 },  { 204, 132 }, { 216, 132 }, { 228, 132 }, { 216, 36 },  { 0, 144 },
    { 0, 48 },    { 12, 48 },   { 24, 48 },   { 36, 48 },   { 48, 48 },   { 60, 48 },   { 72, 48 },   { 84, 48 },
    { 96, 48 },   { 108, 48 },  { 120, 48 },  { 132, 48 },  { 144, 48 },  { 156, 48 },  { 168, 48 },  { 180, 48 },
    { 192, 48 },  { 204, 48 },  { 216, 48 },  { 228, 48 },  { 0, 60 },    { 12, 60 },   { 24, 60 },   { 36, 60 },
    { 48, 60 },   { 60, 60 },   { 72, 60 },   { 84, 60 },   { 96, 60 },   { 108, 60 },  { 120, 60 },  { 132, 60 },
    { 144, 60 },  { 156, 60 },  { 168, 60 },  { 180, 60 },  { 192, 60 },  { 204, 60 },  { 216, 60 },  { 228, 60 },
    { 0, 72 },    { 12, 72 },   { 24, 72 },   { 36, 72 },   { 48, 72 },   { 60, 72 },   { 72, 72 },   { 84, 72 },
    { 96, 72 },   { 108, 72 },  { 120, 72 },  { 132, 72 },  { 144, 72 },  { 156, 72 },  { 168, 72 },  { 180, 72 },
    { 192, 72 },  { 204, 72 },  { 216, 72 },  { 228, 72 },  { 0, 84 },    { 12, 84 },   { 24, 84 },   { 36, 84 },
    { 48, 84 },   { 60, 84 },   { 72, 84 },   { 84, 84 },   { 96, 84 },   { 108, 84 },  { 120, 84 },  { 132, 84 },
    { 144, 84 },  { 156, 84 },  { 168, 84 },  { 180, 84 },  { 192, 84 },  { 204, 84 },  { 216, 84 },  { 228, 84 },
    { 0, 96 },    { 12, 96 },   { 24, 96 },   { 36, 96 },   { 48, 96 },   { 60, 96 },   { 72, 96 },   { 84, 96 },
    { 96, 96 },   { 108, 96 },  { 120, 96 },  { 132, 96 },  { 144, 96 },  { 156, 96 },  { 168, 96 },  { 180, 96 },
    { 192, 96 },  { 204, 96 },  { 216, 96 },  { 228, 96 },  { 0, 108 },   { 12, 108 },  { 24, 108 },  { 36, 108 },
    { 48, 108 },  { 60, 108 },  { 72, 108 },  { 84, 108 },  { 96, 108 },  { 108, 108 }, { 120, 108 }, { 132, 108 },
    { 144, 108 }, { 156, 108 }, { 168, 108 }, { 180, 108 }, { 192, 108 }, { 204, 108 }, { 216, 108 }, { 228, 108 },
    { 0, 120 },   { 12, 120 },  { 24, 120 },  { 36, 120 },  { 156, 0 },   { 156, 0 },   { 156, 0 },   { 156, 0 },
};
