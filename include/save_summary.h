#ifndef MML2_SAVE_SUMMARY_H
#define MML2_SAVE_SUMMARY_H

#include "scalar_types.h"

#if MML2_REGION_JP
#define SAVE_LOCATION_NAME_SIZE 24
#else
#define SAVE_LOCATION_NAME_SIZE 32
#endif

typedef struct SaveLocationArea {
    uint8_t stage;
    uint8_t area;
    uint8_t pad[2];
} SaveLocationArea;

/* The memory card title, in Shift-JIS text as the BIOS wants it in both versions. The save header copies the first
   64 bytes. */
typedef union SaveSummaryText {
    struct {
#if MML2_REGION_US
        uint8_t _00[0x22];
        uint8_t timeText[20];
        uint8_t _36[14];
#else
        uint8_t _00[0xC];
        uint8_t timeText[20];
        uint8_t _20[4];
        uint8_t placeText[32];
#endif
    } values;
    uint8_t bytes[68];
} SaveSummaryText;

extern SaveLocationArea g_saveLocationAreas[25];
extern char g_saveLocationNames[25][SAVE_LOCATION_NAME_SIZE];
extern SaveSummaryText g_saveSummaryText;

#endif
