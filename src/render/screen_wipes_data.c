#include "main_draw_commands.h"
#include "render_functions.h"
#include "screen_fade_tasks.h"

void DrawScreenWipeStyle3(void);
void DrawScreenWipeStyle4(void);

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
