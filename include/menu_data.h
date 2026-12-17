#ifndef MML2_MENU_DATA_H
#define MML2_MENU_DATA_H

#include "scalar_types.h"
#include "menus.h"
#include "state_tables.h"

typedef struct SpecialWeaponModelSpot {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t _06;
} SpecialWeaponModelSpot;

extern SpecialWeaponModelSpot g_specialWeaponModelSpots[];

typedef union DiaryMenuStateWord {
    DiaryMenu menu;
    uint32_t stateWord;
} DiaryMenuStateWord;

#define DIARY_MENU_DATA(menu) ((DiaryMenuStateWord *)(menu))

extern uint8_t g_armorStrengthLevels[12];

extern signed char g_stageLocationNameIds[96];
extern uint32_t g_locationNames[];

typedef struct AreaName {
    uint16_t key;
    uint16_t nameIds;
} AreaName;

extern AreaName g_areaNames[394];

extern uint8_t g_busterPartRatings[36][8];
extern uint8_t g_sortMenuSteps[6];
extern uint8_t *g_shopStockByProgress[19];
extern uint8_t *g_shopExtraStockByProgress[19];

typedef struct MenuTreeNode {
    uint8_t flags, horizontal, first, end;
    void *ptr;
} MenuTreeNode;
extern MenuTreeNode g_subScreenMenuTree[];
extern uint32_t g_volumeMessages[];

typedef struct MenuChoiceHeader {
    int16_t count;
    int16_t level;
    uint8_t deeperLevels;
    uint8_t _05;
    int16_t _06;
    int16_t _08;
    uint16_t slideIn;
} MenuChoiceHeader;

typedef struct MenuChoice {
    union {
        MenuChoiceHeader header;
        struct {
            int16_t x, y;
            uint16_t uv, clut;
            uint32_t w;
        } icon;
    } data;
} MenuChoice;

extern MenuChoice g_sortOrderChoices[];
extern MenuChoice g_sortOrderChoicesJapanese[];

typedef struct PageFrameRect {
    short x, y, w, h;
} PageFrameRect;
extern MenuChoice *g_pageTitleChoices[4];
extern uint16_t g_pageTitleHeights[4];
extern PageFrameRect g_pageFrameWindows[4];
extern uint8_t g_busterPartsMenuSteps[4];
extern IntHandler g_itemUseActions[];

typedef struct ArrowTriangle {
    uint32_t a, b, c;
} ArrowTriangle;
extern ArrowTriangle g_mapScrollArrows[4];

typedef struct WindowFramePiece {
    uint8_t u, v;
    uint16_t clut;
    uint16_t w, h;
} WindowFramePiece;
extern WindowFramePiece g_menuWindowFrames[];

extern int16_t g_equipmentKindCounts[6];
extern int16_t g_equipmentKindFirstItems[6];

extern PaddedShortVector g_weaponPreviewPositions[];

#endif
