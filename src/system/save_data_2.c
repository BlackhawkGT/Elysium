#include "ps1_libc.h"
#include "game_functions.h"
#include "gameplay_state.h"
#include "main_video.h"
#include "save_data_functions.h"
#include "save_state_views.h"
#include "save_summary.h"
#include "main_tables.h"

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
