#ifndef MML2_GAMEPLAY_STATE_H
#define MML2_GAMEPLAY_STATE_H

#include "scalar_types.h"
#include "game_records.h"

typedef struct GameplayState {
    union {
        struct {
            signed char state;
            signed char phase;
            uint8_t _02[2];
        } bytes;
        uint16_t stateAndPhase;
        uint32_t word;
    } stateData;
    uint32_t unusedStartupWord;
    union {
        struct {
            uint16_t unusedStartupHalfword;
            int16_t softResetHoldTime;
        } halves;
        uint32_t word;
    } reset;
    uint8_t loadingSavedGame;
    uint8_t startingLoadout;
    uint8_t gameMode;
    uint8_t stageAreaCount;
    union {
        struct {
            uint8_t stage;
            uint8_t area;
        } bytes;
        uint16_t halfword;
    } location;
    uint8_t region;
    uint8_t savedPlayerBodyKind;
    uint8_t storyProgress;
    uint8_t sceneCommandCounter;
    uint8_t difficulty;
    uint8_t saveFilesExist;
    uint32_t bestClearTime;
    uint16_t highestDifficultyCleared;
    uint16_t clearCount;
    int32_t playTime;
    uint32_t secondPlayTime;
    int32_t zenny;
    uint32_t unusedProgressWord;
    uint32_t lastDamage;
    uint32_t lastDamageCopy;
    uint32_t enemyDefeatCount;
    uint32_t secondEnemyDefeatCount;
    int16_t reputation;
    int16_t upgradeCostMeter;
    signed char reputationLevel;
    signed char upgradeCostLevel;
    uint8_t _46[2];
    uint8_t monoSound;
    uint8_t minimapSetting;
    uint8_t messageRubyEnabled;
    /* Set to 1 while an enemy is near but off screen; the HUD then plays a warning sound and turns the life gauge
       red. */
    union {
        uint8_t value;
        signed char signedValue;
    } dangerWarning;
    union {
        struct {
            uint8_t buttonLayout;
            uint8_t analogButtonLayout;
            uint8_t invertLook;
            uint8_t vibrationOff;
        } values;
        uint32_t word;
    } buttonSettings;
    union {
        struct {
            signed char specialWeaponAutoLockOn;
            signed char mainWeaponAutoLockOn;
            uint8_t _52[2];
        } values;
        uint32_t word;
    } autoLockSettings;
    uint16_t startupSentinelA;
    uint16_t startupSentinelB;
    uint16_t loadedBodyFile;
    uint16_t loadedSpecialWeaponFile;
    uint32_t stageFlags[4]; /* 128 flags of the current stage */
    AttackClaimFlags attackClaimFlags;
} GameplayState;

#define g_gameplayState (g_saveGameplayState.current)

#define g_playTime (g_gameplayState.playTime)
#define g_zenny (g_gameplayState.zenny)

#define g_gameplayPhase (g_gameplayState.stateData.bytes.phase)
#define g_lastDamage (g_gameplayState.lastDamage)
#define g_lastDamageCopy (g_gameplayState.lastDamageCopy)

#include "save_state_views.h"
#endif
