#ifndef MML2_MENUS_H
#define MML2_MENUS_H

#include "scalar_types.h"

typedef struct SubScreenMenu {
    union {
        signed char levels[5];
        struct {
            signed char screen;
            signed char page;
            signed char step;
            signed char subStep;
            signed char innerStep;
        } menu;
    } navigation;
    signed char _05;
    signed char transition;
    uint8_t savedTicksPerFrame;
    uint8_t savedRapidLevel;
    uint8_t savedSpecialWeapon;
    uint8_t choicesSliding;
    uint8_t choicesSlideStep;
    signed char swapping;
    uint8_t _0D[3];
    uint8_t savedRenderBuffer;
    uint8_t pageDataState;
    uint8_t mapLoaded;
    uint8_t _13;
    signed char cursor;
    signed char savedCursor;
    uint8_t listFocused;
    uint8_t _17;
    uint8_t listCursor;
    uint8_t listTop;
    uint8_t listCount;
    uint8_t visibleRows;
    signed char cursorSlide;
    signed char listCursorSlide;
    signed char listScrollSlide;
    signed char confirmed;
    signed char nextPage[4];
    signed char savedBusterStats[5];
    uint8_t shownWeapon;
    signed char controllerKind;
    signed char unusedVibrationState;
    signed char barLengths[5];
    signed char oldBarLengths[5];
    uint16_t barGrowth;
    int16_t selectedItem;
    uint8_t itemCount;
    signed char listKind;
    uint8_t openingChoice;
    uint8_t resultMessage;
    uint8_t _3E[2];
    struct Actor *shownActor;
} SubScreenMenu;

typedef struct LoadGameMenu {
    union {
        struct {
            uint8_t step;
            uint8_t phase;
            uint8_t subPhase;
            uint8_t unusedErrorByte;
        } bytes;
        uint32_t steps;
        uint16_t stepAndPhase;
    } progress;
    union {
        int16_t slot;
        uint8_t slotByte;
        struct {
            signed char cardSlot;
            signed char slot;
        } cardAndSave;
    } selection;
    signed char readRetry;
    signed char cardRetry;
    int16_t retryTimer;
    union {
        uint16_t flags;
        uint8_t flagsLow;
        struct {
            uint8_t flagsLow;
            signed char cardStatusFrames;
        } flagBytes;
    } flagData;
    uint32_t cardStatus;
} LoadGameMenu;

struct MainMemoryCardState;
typedef union LoadGameMenuStep {
    void (*menu)(LoadGameMenu *menu);
    void (*withCard)(LoadGameMenu *menu, struct MainMemoryCardState *card);
} LoadGameMenuStep;

extern LoadGameMenu g_saveMenu;
extern LoadGameMenu g_stage54SaveMenu;
extern LoadGameMenuStep g_loadGameMenuSteps[];
extern LoadGameMenuStep g_saveGameMenuSteps[];
extern LoadGameMenuStep g_flutterASaveGameMenuSteps[];

typedef struct WeaponDevelopmentMenu {
    union {
        struct {
            uint8_t page;
            uint8_t pageStep;
            union {
                struct {
                    uint8_t phase;
                    uint8_t subPhase;
                } bytes;
                int16_t phases;
            } phases;
        } menu;
        uint32_t steps;
    } progress;
    union {
        struct {
            uint8_t cursorRow;
            uint8_t topRow;
        } bytes;
        uint16_t cursorAndTop;
    } rows;
    union {
        struct {
            uint8_t itemCount;
            uint8_t visibleRows;
        } bytes;
        uint16_t countAndRows;
    } counts;
    union {
        struct {
            signed char cursorSlide;
            signed char scrollSlide;
            uint8_t _0A;
            uint8_t _0B;
        } bytes;
        uint32_t slides;
    } movement;
    signed char statBars[5];
    signed char previousStatBars[5];
    uint16_t barGrowth;
    int32_t upgradePrice;
    int16_t weaponItem;
    int16_t combineItem;
    signed char savedSpecialWeapon;
    signed char previewModel;
    uint8_t upgradeStat;
    uint8_t combinationKind;
    int16_t partnerItem;
    int16_t resultItem;
    int16_t combineMessage;
    int16_t offerMessage;
    int16_t savedPlayerPosition[3];
    int16_t savedPlayerHeading;
    struct Actor *preview;
} WeaponDevelopmentMenu;

typedef struct DiaryMenu {
    uint8_t step;
    uint8_t phase;
    uint8_t active;
    uint8_t _03;
    uint8_t cursorRow;
    uint8_t topRow;
    uint8_t itemCount;
    uint8_t visibleRows;
    uint8_t cursorSlide;
    uint8_t scrollSlide;
    uint8_t _0A[2];
    uint16_t chosenEntry;
    uint8_t _0E[2];
} DiaryMenu;

#endif
