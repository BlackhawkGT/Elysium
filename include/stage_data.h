#ifndef MML2_STAGE_DATA_H
#define MML2_STAGE_DATA_H

#include "cell_area.h"
#include "entity.h"
#include "auto_nav.h"
#include "entity_spawn.h"
#include "scalar_types.h"

extern EntitySpawn g_saulKadaRuinsCArea0Spawner[1];
extern EntitySpawn g_saulKadaRuinsCArea0DrillBon[1];
extern EntitySpawn g_saulKadaRuinsDArea0Units[2];
extern EntitySpawn g_saulKadaRuinsDWojigaironFight[5];
extern EntitySpawn g_saulKadaRuinsDFightMessageTrigger[1];
extern EntitySpawn g_saulKadaRuinsDWojigairon[1];
extern EntitySpawn g_saulKadaRuinsDAfterFightMessageTrigger[1];
extern uint16_t g_glydesBaseEnemiesLeft;
extern int16_t g_glydesBaseCountdown;
extern uint16_t g_pitMammooFlags[3];
extern int16_t g_pitMammooSpots[12];
extern EntitySpawn g_flutterELivingRoomFires[13];
extern EntitySpawn g_flutterELivingRoomExtraFire[1];

extern EntitySpawn g_landingPadRollSpawn;
extern EntitySpawn g_landingPadRollAfterScene4DSpawn;
extern FlaggedEntitySpawn g_pokteCavernsAMimic[1];
extern FlaggedEntitySpawn g_pokteCavernsAMimicAmbush[5];

extern EntitySpawn g_calincaRuinsCArea7Entities[1];
extern EntitySpawn g_ninoRoofArea0Entities[3];
extern EntitySpawn g_ninoRoofFloorGrate[1];

typedef struct SpawnSpot {
    short x;
    short y;
    short z;
    short a;
} SpawnSpot;

typedef union CalbaniaTwinSpawn {
    EntitySpawn spawn;
    struct {
        uint8_t settings[12];
        SpawnSpot spot;
    } placement;
} CalbaniaTwinSpawn;

extern CalbaniaTwinSpawn g_calbaniaPlainsAFirstTwin[2];
extern EntitySpawn g_calbaniaPlainsAJuraid;
extern SpawnSpot g_calbaniaPlainsAJuraidSpots[6];

extern EntitySpawn g_ninoRoofArea1Entities[2];
extern FlaggedEntitySpawn g_pokteCavernsABombSchematicChestAmbush[4];
extern FlaggedEntitySpawn g_pokteCavernsAZennyChestAmbush[5];

extern uint32_t g_calbaniaPlainsCEarlyAutoNavTargets[10];
extern uint32_t g_calbaniaPlainsCLateAutoNavTargets[10];
extern AutoNavMarker g_calbaniaPlainsCEarlyAutoNavExits[16];
extern AutoNavMarker g_calbaniaPlainsCLateAutoNavExits[16];

typedef struct KimotomaCArea1Spawns {
    EntitySpawn itemPickup;
    EntitySpawn hostage[2];
    EntitySpawn messageTrigger;
    EntitySpawn spawner;
} KimotomaCArea1Spawns;

extern KimotomaCArea1Spawns g_kimotomaCArea1Spawns;

typedef struct ServbotMoleSpawnerData {
    int16_t timer;
    uint16_t count;
    uint8_t live[3];
    uint8_t retries;
} ServbotMoleSpawnerData;
extern ServbotMoleSpawnerData *g_servbotMoleSpawnerData;
extern CellArea g_kimotomaFMoleArea;

extern EntitySpawn g_mandaRuinsAFirstMessageTrigger[1];
extern EntitySpawn g_mandaRuinsASecondMessageTrigger[1];
extern int32_t g_raceTimeLimits[3];
extern int32_t g_raceFinishRewards[3];
#define g_raceReward (g_messageBoxes[0].number)

extern uint32_t g_kimotomaRuinGateAutoNavTargets[25];
extern AutoNavMarker g_kimotomaRuinGateAutoNavExits[50];
extern EntitySpawn g_kimotomaRuinGateStory12Entities[3];
extern EntitySpawn g_calincaRollSettings;

extern uint32_t g_icefieldAEarlyAutoNavAreas[7];
extern uint32_t g_icefieldALateAutoNavAreas[7];
extern AutoNavMarker g_icefieldAEarlyAutoNavExits[10];
extern AutoNavMarker g_icefieldALateAutoNavExits[10];
extern EntitySpawn g_icefieldBArea0Story1MessageTrigger[2];
extern EntitySpawn g_icefieldBSnowstormOverlay[1];
extern EntitySpawn g_icefieldBSnowlbits[6];
extern EntitySpawn g_icefieldBPohs[4];
extern int16_t g_icefieldBPohLines[36];

typedef struct KimotomaEArea0Spawns {
    EntitySpawn truckEntities[2];
    EntitySpawn messageTrigger;
    EntitySpawn truckMessageTrigger;
    EntitySpawn spawner;
} KimotomaEArea0Spawns;

extern KimotomaEArea0Spawns g_kimotomaEArea0Spawns;

typedef union RoomEntitySpawn {
    EntitySpawn spawn;
    struct {
        uint32_t flagsAndSlot;
        uint32_t type;
        uint32_t settings;
        int16_t x, y, z;
        uint16_t heading;
    } words;
} RoomEntitySpawn;
typedef struct RoomPropSpawn {
    RoomEntitySpawn entity;
    uint32_t listEnd;
} RoomPropSpawn;
typedef struct FlutterRollsRoomSpawns {
    RoomPropSpawn props[8];
    RoomEntitySpawn roll;
} FlutterRollsRoomSpawns;
extern FlutterRollsRoomSpawns g_flutterRollsRoomSpawns;

extern EntitySpawn g_calbaniaBaseFrontStory8Entities[1];

extern int16_t g_waveFightSpawnSpots[8];

typedef union SmallEntityStateWords {
    SmallEntity entity;
    struct {
        uint8_t _00[8];
        uint32_t word;
    } steps;
} SmallEntityStateWords;

extern signed char g_saulKadaRuinsBArea4Spreads[4];
extern int16_t g_saulKadaRuinsBArea4FlameSpots[2][4];
#define g_saulKadaRuinsBArea4UpperFlameSpot (g_saulKadaRuinsBArea4FlameSpots[0])
#define g_saulKadaRuinsBArea4LowerFlameSpot (g_saulKadaRuinsBArea4FlameSpots[1])
extern EntitySpawn g_saulKadaRuinsBArea4Entities[1];

typedef struct FlaggedCell {
    uint8_t x, y;
    uint16_t id;
} FlaggedCell;
extern FlaggedCell g_pokteDamagedSpots[4];
extern FlaggedCell g_pokteWreckedSpots[4];
extern EntitySpawn g_pokteVillageJagdKrabbe;
#define g_pokteRepairPaid (*(int16_t *)&g_saveGameplayState.pokteRepairPaid)
typedef struct DamageFlagPair {
    uint16_t a, b;
} DamageFlagPair;
extern DamageFlagPair g_pokteDamageFlags[4];
extern uint16_t g_pokteSpot1RepairedFlags[5];

extern int16_t g_mandaRuinsBFrongelSpots[][4][2];
extern uint8_t g_mandaRuinsBSpawnDelays[16];

extern EntitySpawn g_flutterEKitchenFires[5];
extern EntitySpawn g_flutterEKitchenData[1];
extern EntitySpawn g_flutterEKitchenDialogueTrigger[1];
extern uint16_t g_kimotomaBArea1DefeatFlags[6][2];

typedef union SpritePosition {
    struct {
        short x, y;
    } components;
    uint32_t word;
} SpritePosition;

extern uint8_t g_glydesBaseArea1Visited;
extern Actor *g_glydesBasePilots[3];
extern int16_t g_glydesBasePilotSpots[10];
extern uint8_t g_glydesBaseScene25Shown;
extern uint8_t g_glydesBaseHintShown;
extern int16_t g_glydesBaseItemX;
extern int16_t g_glydesBaseItemZ;
extern Actor *g_glydesBaseShu;

extern uint8_t g_defensePlatformGlydeDrachePatterns[8][4];
extern int16_t g_defensePlatformGlydeDracheSpots[5][4];
extern int16_t g_defensePlatformGlydeDracheTargets[4][4];

extern uint32_t g_calbaniaBaseFrontAutoNavAreas[10];
extern uint32_t g_calbaniaBaseFrontLateAutoNavAreas[10];
extern AutoNavMarker g_calbaniaBaseFrontAutoNavExits[16];
extern AutoNavMarker g_calbaniaBaseFrontLateAutoNavExits[16];
extern uint16_t g_calbaniaBaseFrontStory9Cells[14];

extern EntitySpawn g_flyingShipDockAirshipEntities[2];
typedef struct NinoShipDockEntityGroup {
    EntitySpawn crowd[5];
    EntitySpawn npc[2];
} NinoShipDockEntityGroup;
extern NinoShipDockEntityGroup g_ninoShipDockEntityGroup;
#define g_ninoShipDockNpc (g_ninoShipDockEntityGroup.npc)
#define g_ninoShipDockCrowdBeforeScene (g_ninoShipDockEntityGroup.crowd)
#define g_ninoShipDockCrowdAfterScene (g_ninoShipDockEntityGroup.crowd + 2)

typedef struct BubblePlacement {
    int16_t x, y, z;
    signed char heading;
    uint8_t speed;
    uint8_t setting;
    signed char delay;
} BubblePlacement;

/* One per variant of the Nino Ruins structures the player protects. */
typedef struct NinoProtectedStructureSetting {
    uint8_t modelVariant;
    uint8_t damagedModelVariant;
    uint8_t hasModel;
    uint8_t hitKinds; /* bits 16-23 of the hits that hurt it */
    uint8_t firstCapsule;
    uint8_t capsuleCount;
    uint16_t destroyedFlag;
    uint16_t damagedFlag;
    int16_t damagedMessage;
} NinoProtectedStructureSetting;
extern NinoProtectedStructureSetting g_ninoProtectedStructureSettings[4];

extern FlaggedEntitySpawn g_defensePlatformBSpawns[3];
extern FlaggedEntitySpawn g_defensePlatformBWaveSpawns[4];
extern uint8_t g_defensePlatformBWaveFlags[12];
extern SpawnSpot g_zimmermanSpawnPlaces[4];
extern SpawnSpot g_zimmermanTargets[10];
#define g_defensePlatformBCrateSpots (&g_zimmermanTargets[4])

typedef struct DefensePlatformBCrateIds {
    uint16_t modelIds[4];
} DefensePlatformBCrateIds;

typedef union DefensePlatformBSpawnerData {
    SmallEntity object;
    struct {
        uint8_t _00[offsetof(SmallEntity, position.x)];
        DefensePlatformBCrateIds crates;
    } models;
} DefensePlatformBSpawnerData;

extern SpawnSpot g_ninoRoofActorSpots[4];
extern SpawnSpot g_ninoRoofGlydeDracheSpots[2];
extern uint8_t g_ninoRoofGlydeDracheVariants[4];

typedef struct GlydeDracheSpawnSpot {
    int16_t x, y, z, heading;
} GlydeDracheSpawnSpot;
extern GlydeDracheSpawnSpot g_glydeDracheRotatingSpots[4];

extern EntitySpawn g_ninoRuinsCArea13WeightSwitch[2];
extern EntitySpawn g_ninoRuinsCArea8Crates[2];
extern EntitySpawn g_ninoRuinsCArea2WeightSwitch[2];

typedef struct ShipDockSpawnGroup {
    uint8_t count, firstStageFlag, spawnBits, spawnSetting;
} ShipDockSpawnGroup;
extern ShipDockSpawnGroup g_ninoShipDockGroups[2];
extern int16_t *g_ninoShipDockGroupSpots[2];

typedef struct ShipDockPoint {
    int16_t x, z;
} ShipDockPoint;
extern ShipDockPoint g_ninoShipDockTargetSpot[10];

#include "message_data.h"
#include "save_state_views.h"
#endif
