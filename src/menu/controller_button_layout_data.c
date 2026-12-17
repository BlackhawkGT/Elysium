#include "controller_button_layout.h"
#include "menu_data.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x801E36C8 */
WindowFramePiece g_controllerButtonLabelSprites[18] = {
    { 0, 160, 0x7F90, 16, 16 },   { 16, 160, 0x7F90, 16, 16 },  { 32, 160, 0x7F90, 16, 16 },
    { 48, 160, 0x7F90, 16, 16 },  { 0, 176, 0x7F90, 16, 16 },   { 16, 176, 0x7F90, 16, 16 },
    { 32, 176, 0x7F90, 16, 16 },  { 48, 176, 0x7F90, 16, 16 },  { 64, 160, 0x7F90, 16, 16 },
    { 120, 160, 0x7F90, 24, 16 }, { 80, 160, 0x7F90, 16, 16 },  { 96, 160, 0x7F90, 24, 16 },
    { 0, 176, 0x7F90, 32, 16 },   { 100, 176, 0x7F90, 36, 16 }, { 64, 176, 0x7F90, 36, 16 },
    { 144, 160, 0x7F90, 16, 16 }, { 160, 160, 0x7F90, 24, 16 }, { 136, 176, 0x7F90, 24, 16 },
};

/* 0x801E3758 */
ControllerButtonLabels g_controllerButtonLabels[7] = {
    { { 8, 1, 10, 2, 12, 3, 7, 0, 14 }, { 0, 0, 0 } }, { { 8, 1, 12, 2, 10, 3, 7, 0, 14 }, { 0, 0, 0 } },
    { { 8, 1, 17, 2, 10, 3, 5, 0, 13 }, { 0, 0, 0 } }, { { 9, 1, 11, 2, 12, 3, 7, 0, 15 }, { 0, 0, 0 } },
    { { 9, 1, 12, 2, 11, 3, 7, 0, 15 }, { 0, 0, 0 } }, { { 9, 1, 17, 2, 11, 3, 5, 0, 15 }, { 0, 0, 0 } },
    { { 9, 4, 11, 5, 16, 6, 7, 0, 15 }, { 0, 0, 0 } },
};

/* JP 0x801E37AC; US 0x801E3B3C */
/* Padding so the next variable starts on an 8-byte boundary; it holds a leftover instruction in each version. */
#if MML2_REGION_JP
uint32_t g_controllerButtonLabelsPadding = 0xA642002A;
#else
uint32_t g_controllerButtonLabelsPadding = 0x8D080050;
#endif
