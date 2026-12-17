#include "menu_data.h"
#include "menu_drawing.h"
#include "scalar_types.h"
#include "state_tables.h"

/* JP 0x801E2748 */
MenuChoice g_sortOrderChoicesJapanese[6] = {
    { .data = { .header = { 5, 3, 1, 0, 0, 0, 1 } } },
    { .data = { .icon = { 104, 47, 0x80C0, 0x7F12, ((uint32_t)16 << 16) | 40 } } },
    { .data = { .icon = { 144, 47, 0x8000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 192, 47, 0x8030, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 224, 47, 0x8050, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 272, 47, 0x8080, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
};
/* 0x801E2748 */
MenuChoice g_sortOrderChoices[6] = {
    { .data = { .header = { 5, 3, 1, 0, 0, 0, 1 } } },
    { .data = { .icon = { 128, 47, 0x80C0, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 164, 47, 0x8000, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 200, 47, 0x8030, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 236, 47, 0x8050, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 272, 47, 0x8080, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
};

/* 0x801E289C */
uint8_t g_sortMenuSteps[6] = { 3, 4, 5, 6, 7, 2 };

/* 0x801E28A4 - a 3 by 3 frame of 16 by 16 tiles */
RatingBarLabelSprite g_ratingBarLabelSprites[9] = {
    { 0, 0, 0x7F1120D0, 0x00100010 },  { 16, 0, 0x7F1120D8, 0x00100010 },  { 32, 0, 0x7F1120E0, 0x00100010 },
    { 0, 16, 0x7F1120D8, 0x00100010 }, { 16, 16, 0x7F1120D8, 0x00100010 }, { 32, 16, 0x7F1120D8, 0x00100010 },
    { 0, 32, 0x7F1130D0, 0x00100010 }, { 16, 32, 0x7F1130D8, 0x00100010 }, { 32, 32, 0x7F1130E0, 0x00100010 },
};

/* 0x801E2910 */
IconPlacement g_currentEquipmentIconSpots[16] = {
    { 8, 4, 0 },  { 8, 20, 0 }, { 8, 4, 2 }, { 8, 20, 3 },  { 8, 36, 4 }, { 8, 10, 1 },  { 8, 30, 1 }, { 8, 4, 1 },
    { 8, 20, 1 }, { 8, 36, 1 }, { 8, 4, 1 }, { 144, 4, 1 }, { 8, 4, 1 },  { 144, 4, 1 }, { 8, 20, 1 }, { 144, 20, 12 },
};

/* JP 0x801E2950 */
IconPlacement g_currentEquipmentTitleSpritesJapanese[5] = {
    { 192, 80, 56 }, { 192, 64, 64 }, { 192, 88, 48 }, { 192, 72, 56 }, { 168, 104, 88 },
};
/* 0x801E2950 */
IconPlacement g_currentEquipmentTitleSprites[5] = {
    { 192, 80, 64 }, { 192, 64, 64 }, { 184, 88, 72 }, { 192, 72, 64 }, { 168, 104, 88 },
};
