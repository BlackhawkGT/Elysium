#ifndef MML2_SAVE_STATE_VIEWS_H
#define MML2_SAVE_STATE_VIEWS_H

#include "audio_state.h"
#include "auto_nav.h"
#include "gameplay_state.h"
#include "player_struct.h"
#include "save_data.h"

struct MapRenderSettings;

typedef struct SaveGameplayState {
    GameplayState current;
    uint8_t energyCanteenCharge;
    uint8_t energyCanteenCapacity;
    uint8_t medicineDoses;
    uint8_t medicineCapacity;
    uint8_t unusedProgressByte;
    uint8_t quizCourse1Record;
    uint8_t quizCourse2Record;
    uint8_t quizCourse3Record;
    uint16_t pokteRepairPaid;
    uint16_t founderStatueDonations;
    union {
        uint32_t words[2];
        uint8_t counters[8];
    } regionChanges;
    uint8_t lastCountedRegion;
    uint8_t _85[3];
    struct MapRenderSettings *stageRenderSettings;
    uint8_t rollDiaryEntries[32];
    SavedHighScore highScores[9];
} SaveGameplayState;

typedef struct SavePositionWords {
    int32_t x, y, z;
} SavePositionWords;

typedef union PlayerSaveData {
    Player record;
    struct {
        uint8_t _00[offsetof(Player, position)];
        SavePositionWords position;
    } spatial;
    struct {
        uint8_t _00[offsetof(Player, busterParts)];
        uint32_t equippedBusterParts;
        uint8_t ownedBusterParts[36];
    } equipment;
    struct {
        uint8_t _00[offsetof(Player, weaponLevels)];
        SavedWeaponLevels weaponLevels[20];
    } levels;
} PlayerSaveData;

typedef union SaveTransferData {
    SaveData record;
    struct {
        uint8_t _00[0x280];
        SavePositionWords position;
    } player;
    struct {
        uint8_t _00[0xB20];
        AutoNav state;
    } navigation;
} SaveTransferData;

#define g_saveFlagBytes (*(uint8_t(*)[0x120])g_gameFlags)
extern uint8_t g_collisionWorkspace[0x600];
#include "game_bin_flags.h"
#include "gameplay_runtime_state.h"
#endif
