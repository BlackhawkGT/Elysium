#include "save_state_views.h"
#include "area_transition.h"
#include "main_video.h"
#include "save_data_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "save_data.h"
#include "scalar_types.h"
#include "game_flag_load.h"
#include "main_tables.h"

/* 0x800481F0 */
void BuildSaveFileHeader(SaveData *header, uint32_t *title)
{
    header->magic = 0x4353;
    header->iconFlag = 0x11;
    header->blockCount = 1;
    Copy32ByteUnits(title, &header->title, 2);
    ZeroWordRange(header->unused, &header->unused[24]);
    Copy32ByteUnits(g_saveIconPalette, &header->iconPalette, 1);
    Copy32ByteUnits(g_saveIconImage, &header->iconImage, 4);
}

/* 0x800B10AC */
void ComputeBlockChecksums(SaveData *save)
{
    SaveDataStorage *storage = (SaveDataStorage *)save;
    int count;
    storage->save.headerChecksum = 0;
    for (count = 0; count < 95; count++) {
        storage->save.headerChecksum += storage->words[count];
    }
    storage->save.progressChecksum = 0;
    for (count = 0x80; count < 0x9f; count++) {
        storage->save.progressChecksum += storage->words[count];
    }
    storage->save.playerChecksum = 0;
    for (count = 0xa0; count < 0xff; count++) {
        storage->save.playerChecksum += storage->words[count];
    }
    storage->save.dataChecksum = 0;
    for (count = 0x100; count < 0x2ff; count++) {
        storage->save.dataChecksum += storage->words[count];
    }
}

/* 0x800E9938 */
int VerifySaveChecksum(SaveData *save, int headerOnly)
{
    SaveDataStorage *storage = (SaveDataStorage *)save;
    uint32_t sum = 0;
    int count;

    for (count = 0; count < 95; count++) {
        sum += storage->words[count];
    }
    if (sum != (uint32_t)storage->save.headerChecksum)
        return 1;
    if (headerOnly != 0)
        return 0;
    sum = 0;
    for (count = 0x80; count < 0x9F; count++) {
        sum += storage->words[count];
    }
    if (sum != (uint32_t)storage->save.progressChecksum)
        return 1;
    sum = 0;
    for (count = 0xA0; count < 0xFF; count++) {
        sum += storage->words[count];
    }
    if (sum != (uint32_t)storage->save.playerChecksum)
        return 1;
    sum = 0;
    for (count = 0x100; count < 0x2FF; count++) {
        sum += storage->words[count];
    }
    return sum != (uint32_t)storage->save.dataChecksum;
}

#if MML2_REGION_JP
#define DEFAULT_INITIALS_WORD 0x00D300C2
#define DEFAULT_INITIALS_TAIL 0xAA
#else
#define DEFAULT_INITIALS_WORD 0x00220020
#define DEFAULT_INITIALS_TAIL 0x26
#endif

/* 0x800AE320 */
void LoadGameProgress(int restore)
{
    int count;
    int fill;
    uintptr_t diaryAddress;
    SaveData *save = &g_saveBuffer;
    SaveGameplayState *state = &g_saveGameplayState;

    if (restore == 0) {
        state->current.playTime = 0;
        state->current.secondPlayTime = 0;
        state->current.zenny = 0;
        state->current.unusedProgressWord = 0;
        state->current.lastDamage = 0;
        state->current.lastDamageCopy = 0;
        state->current.enemyDefeatCount = 0;
        state->current.secondEnemyDefeatCount = 0;
        state->current.reputation = 0;
        state->current.upgradeCostMeter = 0;
        state->current.reputationLevel = 1;
        state->current.upgradeCostLevel = 1;
        state->energyCanteenCharge = 0;
        state->energyCanteenCapacity = 0;
        state->medicineDoses = 0;
        state->medicineCapacity = 0;
        state->unusedProgressByte = 0;
        state->quizCourse1Record = 0;
        state->quizCourse2Record = 0;
        state->quizCourse3Record = 0;
        state->pokteRepairPaid = 0;
        state->founderStatueDonations = 0;
        state->regionChanges.words[0] = 0;
        state->regionChanges.words[1] = 0;
        state->lastCountedRegion = 0;
        fill = 0xFF;
        count = 31;
        diaryAddress = (uintptr_t)state + count;
        do {
            ((uint8_t *)diaryAddress)[state->rollDiaryEntries - (uint8_t *)state] = fill;
            diaryAddress--;
        } while (--count >= 0);
        /* Each default record: the first two initials, the third, then the score. */
        state->highScores[0].initialPairs[0] = DEFAULT_INITIALS_WORD;
        state->highScores[0].initialPairs[1] = DEFAULT_INITIALS_TAIL;
        state->highScores[0].score = 0x6125;
        state->highScores[1].initialPairs[0] = 0x280021;
        state->highScores[1].initialPairs[1] = 0x16;
        state->highScores[1].score = 0x70E4;
        state->highScores[2].initialPairs[0] = 0x18001E;
        state->highScores[2].initialPairs[1] = 0x1C;
        state->highScores[2].score = 0x7D40;
        state->highScores[3].initialPairs[0] = DEFAULT_INITIALS_WORD;
        state->highScores[3].initialPairs[1] = DEFAULT_INITIALS_TAIL;
        state->highScores[3].score = 0x7504;
        state->highScores[4].initialPairs[0] = 0x1C0022;
        state->highScores[4].initialPairs[1] = 0xD;
        state->highScores[4].score = 0x8EE3;
        state->highScores[5].initialPairs[0] = 0x26001C;
        state->highScores[5].initialPairs[1] = 0x1C;
        state->highScores[5].score = 0xA087;
        state->highScores[6].initialPairs[0] = DEFAULT_INITIALS_WORD;
        state->highScores[6].initialPairs[1] = DEFAULT_INITIALS_TAIL;
        state->highScores[6].score = 0x7862;
        state->highScores[7].initialPairs[0] = 0x18001A;
        state->highScores[7].initialPairs[1] = 0x21;
        state->highScores[7].score = 0x9901;
        state->highScores[8].initialPairs[0] = 0x280026;
        state->highScores[8].initialPairs[1] = 0x18;
        state->highScores[8].score = 0xA4A5;
        g_areaTransition.placement = 1;
    } else {
        state->current.location.bytes.stage = save->stage;
        state->current.location.bytes.area = save->area;
        state->current.region = save->region;
        state->current.savedPlayerBodyKind = save->playerBodyKind;
        state->current.storyProgress = save->storyProgress;
        state->current.sceneCommandCounter = save->sceneCommandCounter;
        state->current.difficulty = save->difficulty;
        if (state->current.bestClearTime > save->bestClearTime) {
            state->current.bestClearTime = save->bestClearTime;
        }
        if (state->current.highestDifficultyCleared < save->highestDifficultyCleared) {
            state->current.highestDifficultyCleared = save->highestDifficultyCleared;
        }
        if (state->current.clearCount < save->clearCount) {
            state->current.clearCount = save->clearCount;
        }
        state->current.playTime = save->playTime;
        state->current.secondPlayTime = save->secondPlayTime;
        state->current.zenny = save->zenny;
        state->current.unusedProgressWord = save->unusedProgressWord;
        state->current.lastDamage = save->lastDamage;
        state->current.lastDamageCopy = save->lastDamageCopy;
        state->current.enemyDefeatCount = save->enemyDefeatCount;
        state->current.secondEnemyDefeatCount = save->secondEnemyDefeatCount;
        state->current.reputation = save->reputation;
        state->current.upgradeCostMeter = save->upgradeCostMeter;
        state->current.reputationLevel = save->reputationLevel;
        state->current.upgradeCostLevel = save->upgradeCostLevel;
        state->current.monoSound = save->monoSound;
        state->current.minimapSetting = save->minimapSetting;
        state->current.messageRubyEnabled = save->messageRubyEnabled;
        state->current.buttonSettings.values.buttonLayout = save->buttonLayout;
        state->current.buttonSettings.values.analogButtonLayout = save->analogButtonLayout;
        state->current.buttonSettings.values.invertLook = save->invertLook;
        state->current.buttonSettings.values.vibrationOff = save->vibrationOff;
        state->current.autoLockSettings.values.specialWeaponAutoLockOn = save->specialWeaponAutoLockOn;
        state->current.autoLockSettings.values.mainWeaponAutoLockOn = save->mainWeaponAutoLockOn;
        state->energyCanteenCharge = save->energyCanteenCharge;
        state->energyCanteenCapacity = save->energyCanteenCapacity;
        state->medicineDoses = save->medicineDoses;
        state->medicineCapacity = save->medicineCapacity;
        state->unusedProgressByte = save->unusedProgressByte;
        state->quizCourse1Record = save->quizCourse1Record;
        state->quizCourse2Record = save->quizCourse2Record;
        state->quizCourse3Record = save->quizCourse3Record;
        state->pokteRepairPaid = save->pokteRepairPaid;
        state->founderStatueDonations = save->founderStatueDonations;
        state->regionChanges.words[0] = save->regionChangeCounters[0];
        state->regionChanges.words[1] = save->regionChangeCounters[1];
        state->lastCountedRegion = save->lastCountedRegion;
        Copy32ByteUnits(save->rollDiaryEntries, state->rollDiaryEntries, 1);
        for (count = 0; count < 9; count++) {
            state->highScores[count] = save->highScores[count];
        }
        *(signed char *)&g_areaTransition.placement = -1;
        g_audioState.effectsVolume = save->effectsVolume;
        g_audioState.musicVolume = save->musicVolume;
        UseGameOptions(); /* options */
        g_screenPositionX = save->screenPositionX;
        g_screenPositionY = save->screenPositionY;
    }
    g_areaTransition.state = 0;
    g_areaTransition.fadeOut = 2;
}

#undef DEFAULT_INITIALS_WORD
#undef DEFAULT_INITIALS_TAIL

/* 0x8006B338 */
uint32_t g_saveIconImage[32] = {
    0x11111111, 0xFFFFFFFF, 0x11155212, 0xFFFFFFF1, 0x12444424, 0xFFFFFFF1, 0x24444444, 0xFFFFFF11,
    0x54AFA44F, 0xF1111F11, 0x447FF44F, 0x12552115, 0x44AFA44F, 0x15445115, 0x24444444, 0x14444111,
    0xCC444444, 0x12442115, 0x444F45F5, 0xF1111F15, 0x5445FFBF, 0xFFFFFF11, 0x55444BB5, 0xFFFFFFF1,
    0x15555BB5, 0xFFFFFFF1, 0x11155555, 0xFFFFFFFF, 0x77777777, 0xFFFFF88D, 0x75544777, 0xFFFFF88D,
};

/* 0x8006B3B8 */
uint16_t g_saveIconPalette[16] = {
    0,      0x9D73, 0xAE3B, 0x9DD8, 0xD35F, 0xC2DF, 0xB67F, 0xFBBD,
    0xDA93, 0x9CE9, 0xB9CF, 0x811A, 0xD6BF, 0xEF39, 0xF81E, 0xA929,
};
