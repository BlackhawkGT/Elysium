#include "area_transition.h"
#include "card_menu_status.h"
#include "clear_time_save.h"
#include "game_flag_load.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "load_game_card_scan.h"
#include "main_memory_card_io.h"
#include "main_tables.h"
#include "main_video.h"
#include "message_data.h"
#include "message_ids.h"
#include "save_data.h"
#include "save_data_functions.h"
#include "save_game_menu_status.h"
#include "save_state_views.h"
#include "save_summary.h"
#include "scalar_types.h"
#include "ps1_libc.h"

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

/* 0x800F03CC */
SaveLocationArea g_saveLocationAreas[25] = {
    { 4, 0, { 0, 0 } },  { 63, 0, { 0, 0 } }, { 8, 0, { 0, 0 } },  { 11, 1, { 0, 0 } }, { 16, 0, { 0, 0 } },
    { 36, 0, { 0, 0 } }, { 36, 2, { 0, 0 } }, { 23, 0, { 0, 0 } }, { 25, 0, { 0, 0 } }, { 25, 1, { 0, 0 } },
    { 31, 0, { 0, 0 } }, { 35, 0, { 0, 0 } }, { 41, 0, { 0, 0 } }, { 60, 3, { 0, 0 } }, { 60, 2, { 0, 0 } },
    { 72, 0, { 0, 0 } }, { 20, 3, { 0, 0 } }, { 53, 3, { 0, 0 } }, { 38, 6, { 0, 0 } }, { 47, 5, { 0, 0 } },
    { 64, 1, { 0, 0 } }, { 76, 3, { 0, 0 } }, { 86, 0, { 0, 0 } }, { 29, 1, { 0, 0 } }, { 60, 1, { 0, 0 } },
};

#define g_saveSlotTimeText (g_saveSummaryText.values.timeText)
#define g_saveSlotPlaceText (g_saveSummaryText.values.placeText)
#undef g_currentArea
#define g_currentArea (state->location.bytes.area)
#undef g_currentStage
#define g_currentStage (state->location.bytes.stage)

#if MML2_REGION_JP
static inline void CopySaveLocationNameByte(SaveSummaryText *summary, char *names, int row, int column)
{
    int offset = column;
    offset += row * 24;
    summary->values.placeText[column] = names[offset];
}
#endif

/* 0x800E9A50 */
void FillSaveSlotSummary(uint8_t slot, SaveData *save, uint32_t time, int fromSave)
{
    GameplayState *state = &g_gameplayState;
    uint16_t i;
    uint8_t stage;
    uint8_t area;
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
    uint16_t nameLength;
    uint32_t playTime;
    SaveLocationArea *location;

    if (fromSave != 0) {
        area = save->area;
        stage = save->stage;
        playTime = time;
    } else {
        playTime = state->playTime;
        area = g_currentArea;
        stage = g_currentStage;
    }
    for (i = 0; i < 25; i++) {
        location = &g_saveLocationAreas[i];
        if (location->stage == stage && location->area == area) {
            save->location = (uint8_t)(i + 1);
            break;
        }
    }
    /* Full-width Shift-JIS digits: 0x824F is 0. */
    g_saveSlotTimeText[0] = (slot + 0x8250) >> 8;
    g_saveSlotTimeText[1] = slot + 0x50;
    hours = (uint8_t)(playTime / 216000);
    minutes = (uint8_t)(playTime % 216000 / 3600);
    seconds = (uint8_t)(playTime % 3600 / 60);
    g_saveSlotTimeText[4] = (hours / 10 + 0x824f) >> 8;
    g_saveSlotTimeText[5] = hours / 10 + 0x4f;
    g_saveSlotTimeText[6] = (hours % 10 + 0x824f) >> 8;
    g_saveSlotTimeText[7] = hours % 10 + 0x4f;
    g_saveSlotTimeText[10] = (minutes / 10 + 0x824f) >> 8;
    g_saveSlotTimeText[11] = minutes / 10 + 0x4f;
    g_saveSlotTimeText[12] = (minutes % 10 + 0x824f) >> 8;
    g_saveSlotTimeText[13] = minutes % 10 + 0x4f;
    g_saveSlotTimeText[16] = (seconds / 10 + 0x824f) >> 8;
    g_saveSlotTimeText[17] = seconds / 10 + 0x4f;
    g_saveSlotTimeText[18] = (seconds % 10 + 0x824f) >> 8;
    g_saveSlotTimeText[19] = seconds % 10 + 0x4f;
#if MML2_REGION_JP
    nameLength = (uint16_t)strlen(g_saveLocationNames[save->location - 1]);
    for (i = 0; i < nameLength; i++) {
        CopySaveLocationNameByte(&g_saveSummaryText, (char *)g_saveLocationNames, save->location - 1, i);
    }
    g_saveSummaryText.bytes[(nameLength / 2 + 18) * 2] = 0x81;
    g_saveSummaryText.bytes[(nameLength / 2 + 18) * 2 + 1] = 0x60;
    for (i = nameLength / 2 + 1; i < 12; i++) {
        g_saveSummaryText.bytes[(i + 18) * 2] = 0x81;
        g_saveSummaryText.bytes[(i + 18) * 2 + 1] = 0x40;
    }
#endif
}

/* 0x800B0BCC */
void PackSaveData(SaveData *save)
{
    SaveGameplayState *state = &g_saveGameplayState;
    PlayerSaveData *player = (PlayerSaveData *)&g_player;
    int i;
    save->stage = state->current.location.bytes.stage;
    save->area = state->current.location.bytes.area;
    save->region = state->current.region;
    save->playerBodyKind = state->current.savedPlayerBodyKind;
    save->storyProgress = state->current.storyProgress;
    save->sceneCommandCounter = state->current.sceneCommandCounter;
    save->difficulty = state->current.difficulty;
    save->bestClearTime = state->current.bestClearTime;
    save->highestDifficultyCleared = state->current.highestDifficultyCleared;
    save->clearCount = state->current.clearCount;
    save->playTime = state->current.playTime;
    save->secondPlayTime = state->current.secondPlayTime;
    save->zenny = state->current.zenny;
    save->unusedProgressWord = state->current.unusedProgressWord;
    save->lastDamage = state->current.lastDamage;
    save->lastDamageCopy = state->current.lastDamageCopy;
    save->enemyDefeatCount = state->current.enemyDefeatCount;
    save->secondEnemyDefeatCount = state->current.secondEnemyDefeatCount;
    save->reputation = state->current.reputation;
    save->upgradeCostMeter = state->current.upgradeCostMeter;
    save->reputationLevel = state->current.reputationLevel;
    save->upgradeCostLevel = state->current.upgradeCostLevel;
    save->monoSound = state->current.monoSound;
    save->minimapSetting = state->current.minimapSetting;
    save->messageRubyEnabled = state->current.messageRubyEnabled;
    save->buttonLayout = state->current.buttonSettings.values.buttonLayout;
    save->analogButtonLayout = state->current.buttonSettings.values.analogButtonLayout;
    save->invertLook = state->current.buttonSettings.values.invertLook;
    save->vibrationOff = state->current.buttonSettings.values.vibrationOff;
    save->specialWeaponAutoLockOn = state->current.autoLockSettings.values.specialWeaponAutoLockOn;
    save->mainWeaponAutoLockOn = state->current.autoLockSettings.values.mainWeaponAutoLockOn;
    save->energyCanteenCharge = state->energyCanteenCharge;
    save->energyCanteenCapacity = state->energyCanteenCapacity;
    save->medicineDoses = state->medicineDoses;
    save->medicineCapacity = state->medicineCapacity;
    save->unusedProgressByte = state->unusedProgressByte;
    save->quizCourse1Record = state->quizCourse1Record;
    save->quizCourse2Record = state->quizCourse2Record;
    save->quizCourse3Record = state->quizCourse3Record;
    save->pokteRepairPaid = state->pokteRepairPaid;
    {
        uint32_t regionCounters = state->regionChanges.words[0];
        uint16_t donations = state->founderStatueDonations;
        uint32_t moreRegionCounters;
        save->regionChangeCounters[0] = regionCounters;
        moreRegionCounters = state->regionChanges.words[1];
        save->founderStatueDonations = donations;
        save->regionChangeCounters[1] = moreRegionCounters;
    }
    save->lastCountedRegion = state->lastCountedRegion;
    save->effectsVolume = g_audioState.effectsVolume;
    save->musicVolume = g_audioState.musicVolume;
    save->screenPositionX = g_screenPositionX;
    save->screenPositionY = g_screenPositionY;
    Copy32ByteUnits(state->rollDiaryEntries, save->rollDiaryEntries, 1);
    ((SaveTransferData *)save)->player.position = player->spatial.position;
    save->playerHeading = player->record.rotation.heading;
    save->playerLife = player->record.life;
    save->playerMaxLife = player->record.maxLife;
    save->playerStateBits = player->record.status;
    save->beingPulled = player->record.beingPulled;
    save->maxSinkDepth = player->record.maxSinkDepth;
    save->slowdown = player->record.slowdown;
    save->slipping = player->record.slipping;
    save->underwater = player->record.underwater;
    save->drag = player->record.drag;
    save->statusTimers[0] = player->record.statusTimers[0];
    save->statusTimers[1] = player->record.statusTimers[1];
    save->statusTimers[2] = player->record.statusTimers[2];
    save->statusTimers[3] = player->record.statusTimers[3];
    save->equippedSpecialWeapon = player->record.equippedSpecialWeapon;
    save->selectedMainWeapon = player->record.selectedMainWeapon;
    save->specialWeaponAllowed = player->record.specialWeaponAllowed;
    save->specialWeaponMaxReserve = player->record.specialWeaponMaxReserve;
    save->specialWeaponReserve = player->record.specialWeaponReserve;
    save->specialWeaponMaxEnergy = player->record.specialWeaponMaxEnergy;
    save->specialWeaponRecharge = player->record.specialWeaponRecharge;
    save->specialWeaponShotCost = player->record.specialWeaponShotCost;
    save->specialWeaponEnergy = player->record.specialWeaponEnergy;
    save->equippedHelmet = player->record.helmet;
    save->equippedShoes = player->record.shoes;
    save->equippedArmor = player->record.armor;
    save->equippedBusterParts = player->equipment.equippedBusterParts;
    for (i = 0; i < 36; i++)
        save->ownedBusterParts[i] = player->equipment.ownedBusterParts[i];
    for (i = 0; i < 20; i++) {
        save->weaponLevels[i].levels[0] = player->levels.weaponLevels[i].levels[0];
        save->weaponLevels[i].levels[1] = player->levels.weaponLevels[i].levels[1];
        save->weaponLevels[i].levels[2] = player->levels.weaponLevels[i].levels[2];
        save->weaponLevels[i].levels[3] = player->levels.weaponLevels[i].levels[3];
        save->weaponLevels[i].levels[4] = player->levels.weaponLevels[i].levels[4];
    }
    Copy32ByteUnits(g_saveFlagBytes, save->gameFlags, 9);
    Copy32ByteUnits(g_collisionWorkspace, save->collisionWorkspace, 48);
    ((SaveTransferData *)save)->navigation.state = g_autoNav;
    for (i = 0; i < 9; i++)
        save->highScores[i] = state->highScores[i];
    ComputeBlockChecksums(save);
}

/* 0x800E949C */
void WriteSaveGame(SaveGameMenu *menu, MainMemoryCardState *card)
{
    SaveData *save = &g_saveBuffer;
    SaveSlotSummary *summary;
    int result;
    switch (menu->progress.bytes.phase) {
        case 0:
            ResetMessageBox(2, 0);
            menu->progress.bytes.phase = 2; break; /* save list */
            menu->progress.bytes.phase++;
        case 1:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_SAVING);
            if (result == -1)
                break;
            menu->progress.bytes.phase++;
        case 2:
            FillSaveSlotSummary((uint8_t)menu->selection.cardAndSave.slot, save, g_playTime, 0);
            BuildSaveFileHeader(save, (uint32_t *)&g_saveSummaryText);
            PackSaveData(&g_saveBuffer);
            menu->progress.bytes.phase++;
        case 3:
            if (g_memoryCardStatus != 0) {
                menu->flagData.flagsLow |= 2;
                menu->progress.bytes.phase++;
            }
            break;
        case 4:
            result = BeginSaveFileWrite(card, menu->selection.cardAndSave.slot, save, 3072);
            if (result != -1)
                menu->progress.bytes.phase++;
            break;
        case 5:
            if (FinishMemoryCardTransfer(card) == 0)
                break;
            ResetMessageBox(2, 0);
            summary = SaveListSummary(menu->selection.cardAndSave.slot); /* save list */
            summary->info.fields.stage = save->stage;
            summary->info.fields.area = save->area;
            summary->info.fields.difficulty = save->difficulty;
            summary->info.fields.location = save->location;
            summary->playTime = save->playTime;
            menu->progress.bytes.phase++;
        case 6:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_SAVE_DONE);
            if (result != -1)
                menu->progress.bytes.phase++;
            break;
        case 7:
            if (GetMessageBoxStatus(2) == 0) {
                menu->progress.steps = 1;
                menu->flagData.flagsLow &= ~2;
            }
            break;
    }
    UpdateCardMenuStatus(menu, card);
}
