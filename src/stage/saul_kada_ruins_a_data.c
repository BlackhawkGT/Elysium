#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "miitan_callbacks.h"
#include "stage_event_state.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "scalar_types.h"
#include "stage_palette_fades.h"

#include "player.h"
#include "collision_shape.h"
#include "map_render_settings.h"
#include "scene_script.h"
#include "main_disc.h"
#include "saul_kada_ruins_map.h"
void UpdateDrillBon_SaulKadaRuinsB_Variant2(Actor *self);
void UpdateShoebafunSparkle(Unit *self);
void UpdateAttachedGlow(Unit *state);
void UpdateTownsperson_FixedMessageNpc(Actor *self);
void UpdateGolbesh(Actor *self);
void UpdatePoh_Variant1(Actor *self);
void UpdateWolfon_SaulKada(Actor *self);
void UpdateWojigairon_SaulKadaWindows_Variant2(Actor *self);
void UpdateShoebafun(Actor *self);
void UpdateKoni(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateBouncingDebris(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateFlameSpray(SceneObject *self);
void UpdateAnimatedSpriteUnit(Unit *state);
void UpdateAnimatedSpriteUnit_Stage00(Unit *state);
void UpdateAnimatedSpriteUnit_KitoVillage(Unit *state);
void UpdateColorBurstUnit(Unit *unit);
void UpdateSightCheck(SmallEntity *self);
void UpdateSaulKadaRuinsAGroupTrigger(SmallEntity *self);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);
void SaulKadaRuins_CheckEventSceneRequest(StageEventState *state);
void SaulKadaRuins_CheckEventSceneRequest2(StageEventState *state);
void SaulKadaRuins_CheckEventSceneRequest3(StageEventState *state);
void SaulKadaRuinsE_CheckEventSceneRequest(StageEventState *state);
void SaulKadaRuinsE_CheckEventSceneRequest2(StageEventState *state);
void UpdateSaulKadaRuins_MessageTriggerArea(StageEventState *state);
void UpdateSaulKadaRuinsE_Area5(StageEventState *state);
void SaulKadaRuins_DoNothing(StageEventState *state);
void SaulKadaRuins_DoNothing2(StageEventState *state);
void SaulKadaRuins_DoNothing3(StageEventState *state);
void SaulKadaRuins_DoNothing4(StageEventState *state);
void SaulKadaRuins_DoNothing5(StageEventState *state);
void SaulKadaRuinsE_DoNothing(StageEventState *state);
void UpdateSaulKadaRuinsA_Area0(StageEventState *state);
void UpdateSaulKadaRuinsA_Area1(StageEventState *state);
void UpdateSaulKadaRuinsA_Area3_Story13(StageEventState *state);
void UpdateSaulKadaRuinsA_Area6(StageEventState *state);
void UnlockDoor1(StageEventState *state);
void UpdateSaulKadaRuinsA_Area2(StageEventState *state);
void UpdateSaulKadaRuinsA_Area3_Story14To20(StageEventState *state);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateNakel(Actor *self);
void UpdateDrillBon_SaulKadaRuinsB_Variant1(Actor *self);
void UpdateDrillBon_Variant1(Actor *self);
void UpdateSharukurusu(Actor *self);
void UpdateSharukurusu_Variant1(Actor *self);
void UpdateBalKacche_SaulKada(Actor *self);
void UpdateBalKacche_Sleeper(Actor *self);
void UpdateEnemyRespawner(Model *self);
void UpdateSaulKadaRuinsB_Area0_Story13(StageEventState *state);
void UpdateSaulKadaRuinsB_Area1(StageEventState *state);
void UpdateSaulKadaRuinsB_Area2_Story13(StageEventState *state);
void UpdateSaulKadaRuinsB_Area4(StageEventState *state);
void UpdateSaulKadaRuinsB_Area7(StageEventState *state);
void UpdateSaulKadaRuinsB_Area8_Story13(StageEventState *state);
void UpdateSaulKadaRuinsB_Area0_Story14To20(StageEventState *state);
void UpdateSaulKadaRuinsB_Area2_Story14To20(StageEventState *state);
void UpdateSaulKadaRuinsB_Area8_Story14To20(StageEventState *state);
void UpdateSaulKadaRuinsC_Area0_Story13(StageEventState *state);
void CheckEventSceneRequest(StageEventState *state);
void UpdateSaulKadaRuinsC_Area3(StageEventState *state);
void UpdateSaulKadaRuinsC_Area4(StageEventState *state);
void UpdateSaulKadaRuinsC_Area5(StageEventState *state);
void UpdateSaulKadaRuinsC_Area0_Story14To20(StageEventState *state);

/* 0x800F65A8 in DAT/ST3302T.BIN */
StageAreaUpdate g_saulKadaRuinsDAreaUpdatesStory0To12[] = {
    DoNothing,
};

/* 0x800F94A4 */
ActorFunc g_saulKadaRuinsATownspersonSubtypes[] = {
    UpdateTownsperson_FixedMessageNpc,
};

/* 0x800F94A8 */
ActorFunc g_saulKadaRuinsAGolbeshSubtypes[] = {
    UpdateGolbesh,
};

/* 0x800F94AC */
ActorFunc g_saulKadaRuinsAPohSubtypes[] = {
    0,
    UpdatePoh_Variant1,
};

/* 0x800F94B4 */
ActorFunc g_saulKadaRuinsAWolfonSubtypes[] = {
    0,
    UpdateWolfon_SaulKada,
};

/* 0x800F94BC */
ActorFunc g_saulKadaRuinsAWojigaironSubtypes[] = {
    0,
    0,
    UpdateWojigairon_SaulKadaWindows_Variant2,
};

/* 0x800F94C8 in DAT/ST26T.BIN */
ActorFunc g_saulKadaRuinsAShoebafunSubtypes[] = {
    UpdateShoebafun,
};

/* 0x800F94CC in DAT/ST26T.BIN */
ActorFunc g_saulKadaRuinsAKoniSubtypes[] = {
    UpdateKoni,
};

/* 0x800F9664 in DAT/ST26T.BIN */
ModelFunc g_saulKadaRuinsARisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800F9668 */
ModelFunc g_saulKadaRuinsAMiitanSubtypes[] = {
    UpdateMiitan,
};

/* 0x800F9670 */
ModelFunc g_saulKadaRuinsARuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800F9780 */
SceneObjectFunc g_saulKadaRuinsAObjectTypes[] = {
    0, 0, 0, 0, 0, UpdateFlameSpray,
};

/* 0x800F9798 */
UnitFunc g_saulKadaRuinsAUnitTypes[] = {
    0, 0, 0, 0, 0, 0, UpdateAttachedGlow, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateShoebafunSparkle,
};

/* 0x800F97EC */
SmallEntityFunc g_saulKadaRuinsASmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateSightCheck,
    0,
    0,
    UpdateSaulKadaRuinsAGroupTrigger,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateLockedDoorPaletteFades,
    0,
    0,
    0,
    0,
    0,
    UpdateMessageTrigger,
    0,
    0,
    0,
    0,
};

/* 0x800FA3D4 in DAT/ST26T.BIN */
EventSceneStepFunc g_saulKadaRuinsAEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

/* 0x800FAAE4 */
StageAreaUpdate g_saulKadaRuinsEAreaUpdatesStory13[] = {
    SaulKadaRuins_CheckEventSceneRequest,   SaulKadaRuins_CheckEventSceneRequest2,
    SaulKadaRuins_CheckEventSceneRequest3,  SaulKadaRuinsE_CheckEventSceneRequest,
    SaulKadaRuinsE_CheckEventSceneRequest2, UpdateSaulKadaRuinsE_Area5,
};

/* 0x800FAAF8 */
StageAreaUpdate g_saulKadaRuinsAIdleAreaUpdates[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x800FAAFC */
StageAreaUpdate g_saulKadaRuinsEAreaUpdatesStory14To20[] = {
    SaulKadaRuins_DoNothing,  SaulKadaRuins_DoNothing2, SaulKadaRuins_DoNothing3,
    SaulKadaRuins_DoNothing4, SaulKadaRuins_DoNothing5, SaulKadaRuinsE_DoNothing,
};

/* 0x800FAB14 */
StageAreaUpdate g_saulKadaRuinsAAreaUpdatesStory13[] = {
    UpdateSaulKadaRuinsA_Area0,
    UpdateSaulKadaRuinsA_Area1,
    SaulKadaRuins_CheckEventSceneRequest,
    UpdateSaulKadaRuinsA_Area3_Story13,
    SaulKadaRuins_CheckEventSceneRequest2,
    SaulKadaRuins_CheckEventSceneRequest3,
    UpdateSaulKadaRuinsA_Area6,
};

/* 0x800FAB30 */
StageAreaUpdate g_saulKadaRuinsAAreaUpdatesStory14To20[] = {
    UnlockDoor1,
    SaulKadaRuins_DoNothing,
    UpdateSaulKadaRuinsA_Area2,
    UpdateSaulKadaRuinsA_Area3_Story14To20,
    SaulKadaRuins_DoNothing2,
    SaulKadaRuins_DoNothing3,
    SaulKadaRuins_DoNothing4,
};

/* 0x800FED04 */
ActorFunc g_saulKadaRuinsBTreasureChestSubtypes[] = {
    UpdateTreasureChest,
};

/* 0x800FED08 */
ActorFunc g_saulKadaRuinsBNakelSubtypes[] = {
    UpdateNakel,
};

/* 0x800FED0C */
ActorFunc g_saulKadaRuinsBDrillBonSubtypes[] = {
    0,
    UpdateDrillBon_SaulKadaRuinsB_Variant1,
    UpdateDrillBon_SaulKadaRuinsB_Variant2,
};

/* 0x800FED24 */
ActorFunc g_saulKadaRuinsBSharukurusuSubtypes[] = {
    UpdateSharukurusu,
    UpdateSharukurusu_Variant1,
};

/* 0x800FEEE0 */
ModelFunc g_saulKadaRuinsBModelType27Subtypes[] = {
    UpdateEnemyRespawner,
};

/* 0x801001C0 */
StageAreaUpdate g_saulKadaRuinsBAreaUpdatesStory0To12[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x801001E4 */
StageAreaUpdate g_saulKadaRuinsBAreaUpdatesStory13[] = {
    UpdateSaulKadaRuinsB_Area0_Story13,    UpdateSaulKadaRuinsB_Area1, UpdateSaulKadaRuinsB_Area2_Story13,
    SaulKadaRuins_CheckEventSceneRequest,  UpdateSaulKadaRuinsB_Area4, SaulKadaRuins_CheckEventSceneRequest2,
    SaulKadaRuins_CheckEventSceneRequest3, UpdateSaulKadaRuinsB_Area7, UpdateSaulKadaRuinsB_Area8_Story13,
};

/* 0x80100208 */
StageAreaUpdate g_saulKadaRuinsBAreaUpdatesStory14To20[] = {
    UpdateSaulKadaRuinsB_Area0_Story14To20,
    SaulKadaRuins_DoNothing,
    UpdateSaulKadaRuinsB_Area2_Story14To20,
    SaulKadaRuins_DoNothing2,
    UpdateSaulKadaRuinsB_Area4,
    SaulKadaRuins_DoNothing3,
    SaulKadaRuins_DoNothing4,
    SaulKadaRuins_DoNothing5,
    UpdateSaulKadaRuinsB_Area8_Story14To20,
};

/* 0x800FAACC in DAT/ST34T.BIN */
/* 0x80106504 in DAT/ST28T.BIN */
StageAreaUpdate g_saulKadaRuinsEarlyStoryAreaUpdates[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x8010651C */
StageAreaUpdate g_saulKadaRuinsCAreaUpdatesStory13[] = {
    UpdateSaulKadaRuinsC_Area0_Story13, CheckEventSceneRequest,     UpdateSaulKadaRuins_MessageTriggerArea,
    UpdateSaulKadaRuinsC_Area3,         UpdateSaulKadaRuinsC_Area4, UpdateSaulKadaRuinsC_Area5,
};

/* 0x80106534 */
StageAreaUpdate g_saulKadaRuinsCAreaUpdatesStory14To20[] = {
    UpdateSaulKadaRuinsC_Area0_Story14To20,
    SaulKadaRuins_DoNothing,
    SaulKadaRuins_DoNothing2,
    SaulKadaRuins_DoNothing3,
    SaulKadaRuins_DoNothing4,
    SaulKadaRuins_DoNothing5,
};

extern ActorFunc g_saulKadaRuinsAGolbeshSubtypes[];
extern ActorFunc g_saulKadaRuinsAPohSubtypes[];
extern ActorFunc g_saulKadaRuinsAWolfonSubtypes[];
extern ActorFunc g_saulKadaRuinsAWojigaironSubtypes[];
extern ActorFunc g_saulKadaRuinsAShoebafunSubtypes[];
extern ActorFunc g_saulKadaRuinsAKoniSubtypes[];
extern ModelFunc g_saulKadaRuinsARisingSmokeSubtypes[];
extern ModelFunc g_saulKadaRuinsAMiitanSubtypes[];
extern ModelFunc g_saulKadaRuinsABouncingDebrisSubtypes[];
extern ModelFunc g_saulKadaRuinsARuinsElevatorSubtypes[];

/* 0x800F94D0 */
ActorFunc *g_saulKadaRuinsAActorTypes[101] = {
    0,                                   /* 0x00 */
    g_saulKadaRuinsATownspersonSubtypes, /* 0x01 */
    0,
    0,                               /* 0x02..0x03 */
    g_saulKadaRuinsAGolbeshSubtypes, /* 0x04 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                           /* 0x05..0x28 */
    g_saulKadaRuinsAPohSubtypes, /* 0x29 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                              /* 0x2A..0x3A */
    g_saulKadaRuinsAWolfonSubtypes, /* 0x3B */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                  /* 0x3C..0x44 */
    g_saulKadaRuinsAWojigaironSubtypes, /* 0x45 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                 /* 0x46..0x60 */
    g_saulKadaRuinsAShoebafunSubtypes, /* 0x61 */
    0,
    0,                           /* 0x62..0x63 */
    g_saulKadaRuinsAKoniSubtypes /* 0x64 */
};

/* 0x800F9674 */
ModelFunc *g_saulKadaRuinsAModelTypes[67] = {
    0,
    0,
    0,                                      /* 0x00..0x02 */
    g_saulKadaRuinsARisingSmokeSubtypes,    /* 0x03 */
    g_saulKadaRuinsAMiitanSubtypes,         /* 0x04 */
    g_saulKadaRuinsABouncingDebrisSubtypes, /* 0x05 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                     /* 0x06..0x18 */
    g_saulKadaRuinsARuinsElevatorSubtypes, /* 0x19 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0, /* 0x1A..0x42 */
};

/* 0x800FA184 */
SpawnTrigger g_saulKadaRuinsANoSpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800FA18C */
SpawnTrigger *g_saulKadaRuinsASpawnTriggers[7] = { g_saulKadaRuinsANoSpawnTriggers, g_saulKadaRuinsANoSpawnTriggers,
                                                   g_saulKadaRuinsANoSpawnTriggers, g_saulKadaRuinsANoSpawnTriggers,
                                                   g_saulKadaRuinsANoSpawnTriggers, g_saulKadaRuinsANoSpawnTriggers,
                                                   g_saulKadaRuinsANoSpawnTriggers };

void UpdateSaulKadaRuinsD_Area0(StageEventState *state);

/* 0x800F966C */
ModelFunc g_saulKadaRuinsABouncingDebrisSubtypes[] = {
    UpdateBouncingDebris,
};

/* 0x800F65AC in DAT/ST3302T.BIN */
StageAreaUpdate g_saulKadaRuinsDAreaUpdatesStory13To20[] = {
    UpdateSaulKadaRuinsD_Area0,
    SaulKadaRuins_DoNothing,
};

extern GroupSpawn g_saulKadaRuinsASpawnGroup0[];
extern GroupSpawn g_saulKadaRuinsASpawnGroup1[];
extern GroupSpawn g_saulKadaRuinsASpawnGroup2[];
extern GroupSpawn g_saulKadaRuinsASpawnGroup3[];
extern GroupSpawn g_saulKadaRuinsASpawnGroup4[];
extern GroupSpawn g_saulKadaRuinsASpawnGroup5[];
extern GroupSpawn g_saulKadaRuinsASpawnGroup6[];
extern GroupSpawn g_saulKadaRuinsASpawnGroup7[];
extern GroupSpawn g_saulKadaRuinsASpawnGroup8[];
extern GroupSpawn g_saulKadaRuinsASpawnGroup9[];
extern GroupSpawn g_saulKadaRuinsASpawnGroup10[];

/* clang-format off */
/* 0x800FA158 */
GroupSpawn *g_saulKadaRuinsASpawnGroups[11] = {
    g_saulKadaRuinsASpawnGroup0,
    g_saulKadaRuinsASpawnGroup1,
    g_saulKadaRuinsASpawnGroup2,
    g_saulKadaRuinsASpawnGroup3,
    g_saulKadaRuinsASpawnGroup4,
    g_saulKadaRuinsASpawnGroup5,
    g_saulKadaRuinsASpawnGroup6,
    g_saulKadaRuinsASpawnGroup7,
    g_saulKadaRuinsASpawnGroup8,
    g_saulKadaRuinsASpawnGroup9,
    g_saulKadaRuinsASpawnGroup10,
};
/* clang-format on */

extern PaletteFadeKey g_saulKadaRuinsAPaletteFade14Keys[];
extern PaletteFadeKey g_saulKadaRuinsAPaletteFade15Keys[];
extern PaletteFadeKey g_saulKadaRuinsAPaletteFade16Keys[];
extern PaletteFadeKey g_saulKadaRuinsAPaletteFade17Keys[];
extern PaletteFadeKey g_saulKadaRuinsAPaletteFade18Keys[];

/* 0x800FA6E0 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade0Keys[2] = {
    { 0x98, 0x02, 30, 0 },
    { 0x88, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA6E8 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade1Keys[2] = {
    { 0xA8, 0x02, 30, 0 },
    { 0xB8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA6F0 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade2Keys[2] = {
    { 0xF0, 0x00, 30, 0 },
    { 0xF1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA6F8 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade3Keys[2] = {
    { 0xF2, 0x00, 30, 0 },
    { 0xF3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA700 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade4Keys[2] = {
    { 0xF4, 0x00, 30, 0 },
    { 0xF5, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA708 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade5Keys[2] = {
    { 0xC8, 0x02, 30, 0 },
    { 0xD8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA710 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade6Keys[2] = {
    { 0xF6, 0x00, 30, 0 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA718 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade7Keys[2] = {
    { 0xA0, 0x00, 15, 0 },
    { 0xA1, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA720 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade8Keys[2] = {
    { 0xB4, 0x00, 15, 0 },
    { 0xB5, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA728 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade9Keys[2] = {
    { 0xB0, 0x00, 15, 0 },
    { 0xB1, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA730 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade10Keys[2] = {
    { 0xD4, 0x00, 15, 0 },
    { 0xE4, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA738 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade11Keys[2] = {
    { 0x90, 0x02, 30, 0 },
    { 0xC0, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA740 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade12Keys[2] = {
    { 0xA2, 0x00, 30, 0 },
    { 0xB2, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA748 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade13Keys[2] = {
    { 0xD0, 0x00, 30, 0 },
    { 0xE0, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA788 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade19Keys[2] = {
    { 0xE8, 0x02, 30, 0 },
    { 0xF8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* clang-format off */
/* 0x800FA790 */
StagePaletteFade g_saulKadaRuinsAPaletteFades[20] = {
    { g_saulKadaRuinsAPaletteFade0Keys, 0 },
    { g_saulKadaRuinsAPaletteFade1Keys, 0 },
    { g_saulKadaRuinsAPaletteFade2Keys, 0 },
    { g_saulKadaRuinsAPaletteFade3Keys, 0 },
    { g_saulKadaRuinsAPaletteFade4Keys, 0 },
    { g_saulKadaRuinsAPaletteFade5Keys, 0 },
    { g_saulKadaRuinsAPaletteFade6Keys, 0 },
    { g_saulKadaRuinsAPaletteFade7Keys, 0 },
    { g_saulKadaRuinsAPaletteFade8Keys, 0 },
    { g_saulKadaRuinsAPaletteFade9Keys, 0 },
    { g_saulKadaRuinsAPaletteFade10Keys, 0 },
    { g_saulKadaRuinsAPaletteFade11Keys, 0 },
    { g_saulKadaRuinsAPaletteFade12Keys, 0 },
    { g_saulKadaRuinsAPaletteFade13Keys, 0 },
    { g_saulKadaRuinsAPaletteFade14Keys, 0 },
    { g_saulKadaRuinsAPaletteFade15Keys, 0 },
    { g_saulKadaRuinsAPaletteFade16Keys, 0 },
    { g_saulKadaRuinsAPaletteFade17Keys, 0 },
    { g_saulKadaRuinsAPaletteFade18Keys, 0 },
    { g_saulKadaRuinsAPaletteFade19Keys, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F98A4 */
EntitySpawn g_saulKadaRuinsAArea0Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -4096, 2048 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0,  0,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0,     0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,    0x00, 0x19, 0, 0, 0, { 1, 0, 0, 0 }, 0,  0, -4096, 2048 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0,     0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F991C */
EntitySpawn g_saulKadaRuinsAArea1Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -6144, -1, 1024, 3072 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 },     0,  0,    0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,    0x00, 0x19, 0, 0, 0, { 7, 1, 2, 14 }, 7680,  0, 3072, 1024 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x0A, 0, 1, 0, { 0, 0, 0, 0 },     0,  0,    0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9980 */
EntitySpawn g_saulKadaRuinsAArea2Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -1, 1024, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 },     0,  0,    0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F99BC */
EntitySpawn g_saulKadaRuinsAArea3Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 1536, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0,  0,    0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x0A, 0, 2, 0, { 0, 0, 0, 0 }, 0,  0,    0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0,    0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9A20 */
EntitySpawn g_saulKadaRuinsAArea4Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0,  0, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9A5C */
EntitySpawn g_saulKadaRuinsAArea5Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },  8704, -1,  3072, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,    0x00, 0x19, 0, 0, 0, { 8, 1, 0, 0 }, -8704,  0, -3072, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,    0x00, 0x19, 0, 0, 0, { 6, 0, 0, 0 },  8704,  0,  3072, 1024 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 },     0,  0,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x0A, 0, 3, 0, { 0, 0, 0, 0 },     0,  0,     0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9AD4 */
EntitySpawn g_saulKadaRuinsAArea6Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -1, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,    0x00, 0x19, 0, 0, 0, { 7, 0, 0, 0 }, -2048,  0, 0, 3072 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 },     0,  0, 0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9B24 */
EntitySpawn *g_saulKadaRuinsAAreaEntities[7] = {
    g_saulKadaRuinsAArea0Entities,
    g_saulKadaRuinsAArea1Entities,
    g_saulKadaRuinsAArea2Entities,
    g_saulKadaRuinsAArea3Entities,
    g_saulKadaRuinsAArea4Entities,
    g_saulKadaRuinsAArea5Entities,
    g_saulKadaRuinsAArea6Entities,
};
/* clang-format on */

/* clang-format off */
/* 0x800FA1A8 */
AreaDoor g_saulKadaRuinsAArea0Doors[4] = {
    { 0x00, 0, 0x00, 0,  MESSAGE_DOOR_LOCKED, 0x26, 1, { 488, 0, 0, 3072 },   { -7144, 0, 1024, 3072 } },
    { 0x01, 1, 0x00, 0, MESSAGE_SAUL_KADA_RUINS_A_DOOR_NEEDS_KEY, 0x28, 0, { 0, 0, 3560, 2048 },  { 1024, -576, -8168, 2048 } },
    { 0x00, 0, 0x00, 0,  MESSAGE_DOOR_LOCKED, 0x3C, 2, { 0, 0, -4096, 2048 }, { 0, -192, 0, 0 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA208 */
AreaDoor g_saulKadaRuinsAArea1Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 0, { -7144, 0, 1024, 1024 }, { 488, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 2, { 5632, 0, 2584, 0 },  { -1024, 0, 1512, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 5, { 7680, 0, 3072, 1024 },  { 8704, 0, 3072, 1024 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800FA268 */
AreaDoor g_saulKadaRuinsAArea2Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 1, { -1024, 0, 1512, 2048 }, { 5632, 0, 2584, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 3, { 1024, 0, -1512, 0 }, { 0, 0, 2024, 0 } },
    { LIST_END },
};

/* clang-format off */
/* 0x800FA2B0 */
AreaDoor g_saulKadaRuinsAArea3Doors[3] = {
    { 0x09, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 2, { 0, 0, 2024, 2048 },  { 1024, 0, -1512, 2048 } },
    { 0x09, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 4, { 0, 0, -2024, 0 }, { 0, 0, 488, 0 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800FA2F8 */
AreaDoor g_saulKadaRuinsAArea4Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 3, { 0, 0, 488, 2048 }, { 0, 0, -2024, 2048 } },
    { LIST_END },
};

/* clang-format off */
/* 0x800FA328 */
AreaDoor g_saulKadaRuinsAArea5Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 1, { 8704, 0, 3072, 3072 },   { 7680, 0, 3072, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 6, { -8704, 0, -3072, 1024 }, { -2048, 0, 0, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA370 */
AreaDoor g_saulKadaRuinsAArea6Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x33, 0, { 1512, 0, 0, 3072 },  { -4584, 0, 512, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 5, { -2048, 0, 0, 1024 }, { -8704, 0, -3072, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800FA3B8 */
AreaDoor *g_saulKadaRuinsAAreaDoors[7] = { g_saulKadaRuinsAArea0Doors, g_saulKadaRuinsAArea1Doors,
                                           g_saulKadaRuinsAArea2Doors, g_saulKadaRuinsAArea3Doors,
                                           g_saulKadaRuinsAArea4Doors, g_saulKadaRuinsAArea5Doors,
                                           g_saulKadaRuinsAArea6Doors };

/* 0x800FAB4C */
StageAreaUpdate *g_saulKadaRuinsAStageAreaUpdates[] = {
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAIdleAreaUpdates,
    g_saulKadaRuinsAAreaUpdatesStory13,
    g_saulKadaRuinsAAreaUpdatesStory14To20,
    g_saulKadaRuinsAAreaUpdatesStory14To20,
    g_saulKadaRuinsAAreaUpdatesStory14To20,
    g_saulKadaRuinsAAreaUpdatesStory14To20,
    g_saulKadaRuinsAAreaUpdatesStory14To20,
    g_saulKadaRuinsAAreaUpdatesStory14To20,
    g_saulKadaRuinsAAreaUpdatesStory14To20,
};

extern MapItemMarker g_saulKadaRuinsNoMapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom11MapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom17MapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom26MapMarkers[];

/* 0x800FBA0C */
MapItemMarker *g_saulKadaRuinsMapMarkers[] = {
    g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers,
    g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers,
    g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers,
    g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsRoom11MapMarkers,
    g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers,
    g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsRoom17MapMarkers,
    g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers,
    g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers,
    g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsRoom26MapMarkers,
    g_saulKadaRuinsNoMapMarkers, g_saulKadaRuinsNoMapMarkers,
};

/* 0x800F986C */
BackgroundLayerSettings **g_saulKadaRuinsABackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F9888 */
uint32_t *g_saulKadaRuinsABackdrops[] = {
    0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F9B40 */
GroupSpawn g_saulKadaRuinsASpawnGroup0[3] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x64, 0, 1, 0, { 0, 128, 160, 0 }, 128, 0, -512, 0, 1 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x64, 0, 1, 0, { 0, 128, 160, 0 }, -128, 0, 0, 0, 2 },
    { LIST_END },
};

/* 0x800F9B88 */
GroupSpawn g_saulKadaRuinsASpawnGroup1[3] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x3B, 1, 1, 1, { 0, 0, 0, 0 }, -128, 128, 3200, 0, 3 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x3B, 1, 1, 1, { 0, 0, 0, 0 }, 128, 128, 3200, 0, 4 },
    { LIST_END },
};

/* 0x800F9BD0 */
GroupSpawn g_saulKadaRuinsASpawnGroup2[3] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x3B, 1, 1, 1, { 0, 0, 0, 0 }, -128, 128, -1280, 2048, 3 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x3B, 1, 1, 1, { 0, 0, 0, 0 }, 128, 128, -1280, 2048, 4 },
    { LIST_END },
};

/* 0x800F9C18 */
GroupSpawn g_saulKadaRuinsASpawnGroup3[5] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 0, 1, { 0, 0, 0, 0 }, -2560, 128, 1152, 1024, 5 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 0, 1, { 0, 0, 0, 0 }, -2560, 128, 896, 3072, 6 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 0, 1, { 0, 0, 0, 0 }, 0, 128, 1152, 3072, 7 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 0, 1, { 0, 0, 0, 0 }, 2048, 128, 896, 1024, 8 },
    { LIST_END },
};

/* 0x800F9C90 */
GroupSpawn g_saulKadaRuinsASpawnGroup4[9] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 0, 1, { 0, 0, 0, 0 }, -2560, 128, 1152, 1024, 9 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 0, 1, { 0, 0, 0, 0 }, -2560, 128, 896, 3072, 10 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 0, 1, { 0, 0, 0, 0 }, 0, 128, 1152, 3072, 11 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 0, 1, { 0, 0, 0, 0 }, 2048, 128, 896, 1024, 12 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -4096, 128, 896, 1024, 13 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -768, 128, 1024, 1024, 14 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, 1536, 128, 1152, 1024, 15 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, 512, 128, 896, 1024, 16 },
    { LIST_END },
};

/* clang-format off */
/* 0x800F9D68 */
GroupSpawn g_saulKadaRuinsASpawnGroup5[7] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 2, 1, { 0, 0, 0, 0 }, 64, 0, 1856, 0, STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_1_DEFEATED },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 2, 1, { 0, 0, 0, 0 }, -64, 0, 1856, 0, STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_2_DEFEATED },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 1, 1, { 0, 0, 0, 0 }, 1280, -64, 768, 1024, STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_3_DEFEATED },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 1, 1, { 0, 0, 0, 0 }, 1280, -64, -768, 1024, STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_4_DEFEATED },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 1, 1, { 0, 0, 0, 0 }, -1280, -64, 768, 3072, STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_5_DEFEATED },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 1, 1, 1, { 0, 0, 0, 0 }, -1280, -64, 256, 3072, STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_6_DEFEATED },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9E10 */
GroupSpawn g_saulKadaRuinsASpawnGroup6[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, -6592, 0, 0, 2048, 24 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, -6720, 0, -2048, 2048, 25 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6784, -256, 512, 2048, 26 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6592, -256, 512, 2048, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6784, -256, -1536, 2048, 28 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6592, -256, -1536, 2048, 29 },
    { LIST_END },
};
/* clang-format on */

/* 0x800F9EB8 */
GroupSpawn g_saulKadaRuinsASpawnGroup7[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, -6592, 0, 0, 0, 24 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, -6720, 0, -2048, 0, 25 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6784, -256, -512, 0, 26 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6592, -256, -512, 0, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6784, -256, -2560, 0, 28 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6592, -256, -2560, 0, 29 },
    { LIST_END },
};

/* clang-format off */
/* 0x800F9F60 */
GroupSpawn g_saulKadaRuinsASpawnGroup8[10] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -6656, 0, -2304, 0, 33 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -6656, 0, 256, 0, 34 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -5632, 0, 896, 1024, 35 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, 1536, 128, 1088, 1024, 36 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -1536, 128, 896, 0, 33 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6144, -256, 896, 3072, 30 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6784, -256, -1280, 2048, 31 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6528, -256, -768, 2048, 32 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x3B, 1, 0, 1, { 0, 0, 0, 0 }, -2560, 128, 1024, 3072, 40 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FA050 */
GroupSpawn g_saulKadaRuinsASpawnGroup9[10] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -6656, 0, -2304, 0, 33 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -6656, 0, 256, 0, 34 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -5632, 0, 896, 1024, 35 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, 1536, 128, 1088, 1024, 36 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -1536, 128, 896, 0, 33 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6144, -256, 896, 1024, 30 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6784, -256, -1280, 0, 31 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -6528, -256, -768, 0, 32 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x3B, 1, 0, 1, { 0, 0, 0, 0 }, 1536, 128, 1024, 1024, 40 },
    { LIST_END },
};

/* 0x800FA140 */
GroupSpawn g_saulKadaRuinsASpawnGroup10[1] = {
    { LIST_END },
};

/* 0x800FA410 */
AreaCamera g_saulKadaRuinsAAreaCameras[7] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FA464 */
MapTileTextures g_saulKadaRuinsAMapTileTextures = {
    { { 64, 0, 95, 0 },     { 64, 32, 95, 32 },  { 64, 64, 95, 64 },    { 224, 32, 255, 32 },  { 160, 64, 191, 64 },
      { 224, 0, 255, 0 },   { 0, 224, 31, 224 }, { 64, 192, 95, 192 },  { 64, 224, 95, 224 },  { 64, 160, 95, 160 },
      { 64, 128, 95, 128 }, { 64, 96, 95, 96 },  { 96, 160, 127, 160 }, { 96, 128, 127, 128 }, { 128, 128, 159, 128 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 },     { 0, 0, 31, 0 },       { 0, 0, 31, 0 },       { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 },     { 0, 0, 31, 0 },       { 0, 0, 31, 0 },       { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 },     { 0, 0, 31, 0 },       { 0, 0, 31, 0 },       { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 } },
    { { 0, 1, 8, 9 },      { 16, 17, 24, 25 }, { 32, 33, 40, 41 }, { 3, 4, 11, 12 },   { 19, 20, 27, 28 },
      { 5, 6, 13, 14 },    { 48, 49, 13, 14 }, { 48, 51, 13, 59 }, { 57, 6, 13, 14 },  { 60, 233, 40, 61 },
      { 52, 217, 24, 53 }, { 44, 201, 8, 45 }, { 32, 63, 62, 97 }, { 16, 55, 54, 81 }, { 0, 47, 46, 65 },
      { 0, 0, 0, 0 },      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },      { 0, 0, 0, 0 } },
};

/* 0x800FA564 */
uint32_t g_saulKadaRuinsAFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800FA5E4 */
MapRenderSettings g_saulKadaRuinsAAreaDrawSettings[7] = {
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* 0x800FA750 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade14Keys[4] = {
    { 0xA2, 0x00, 0, 0 },
    { 0xA3, 0x00, 1, 0 },
    { 0xB3, 0x00, 30, 0 },
    { 0xA3, 0x00, 30, PALETTE_FADE_JUMP | 2 },
};

/* 0x800FA760 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade15Keys[2] = {
    { 0xA4, 0x00, 0, 0 },
    { 0xA5, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800FA768 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade16Keys[2] = {
    { 0xA6, 0x00, 0, 0 },
    { 0xA7, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800FA770 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade17Keys[4] = {
    { 0xD0, 0x00, 0, 0 },
    { 0xD1, 0x00, 1, 0 },
    { 0xE1, 0x00, 30, 0 },
    { 0xD1, 0x00, 30, PALETTE_FADE_JUMP | 2 },
};

/* 0x800FA780 */
PaletteFadeKey g_saulKadaRuinsAPaletteFade18Keys[2] = {
    { 0xD2, 0x00, 0, 0 },
    { 0xD3, 0x00, 1, PALETTE_FADE_STOP },
};

#if MML2_REGION_JP
/* 0x800FA830 */
MainDiscSegment g_saulKadaRuinsVoiceClips[26] = {
    { 4, 0, 0, { { 0, 0, 5720 } } },        { 4, 0, 5720, { { 0, 0, 16864 } } },
    { 4, 0, 0, { { 0x1, 0, 2129 } } },      { 4, 0, 2128, { { 0x1, 0, 4297 } } },
    { 4, 0, 4296, { { 0x1, 0, 5937 } } },   { 4, 0, 5936, { { 0x1, 0, 10713 } } },
    { 4, 0, 0, { { 0x2, 0, 2946 } } },      { 4, 0, 2944, { { 0x2, 0, 4178 } } },
    { 4, 0, 4176, { { 0x2, 0, 8346 } } },   { 4, 0, 0, { { 0x3, 0, 4411 } } },
    { 4, 0, 4408, { { 0x3, 0, 14779 } } },  { 4, 0, 0, { { 0x4, 0, 1316 } } },
    { 4, 0, 1312, { { 0x4, 0, 3892 } } },   { 4, 0, 3888, { { 0x4, 0, 5652 } } },
    { 4, 0, 5648, { { 0x4, 0, 7612 } } },   { 4, 0, 0, { { 0x5, 0, 3925 } } },
    { 4, 0, 3920, { { 0x5, 0, 4909 } } },   { 4, 0, 4904, { { 0x5, 0, 5933 } } },
    { 4, 0, 5928, { { 0x5, 0, 9205 } } },   { 4, 0, 9200, { { 0x5, 0, 13125 } } },
    { 4, 0, 0, { { 0x6, 0, 990 } } },       { 4, 0, 984, { { 0x6, 0, 12750 } } },
    { 4, 0, 0, { { 0x7, 0, 15927 } } },     { 4, 0, 15920, { { 0x7, 0, 16703 } } },
    { 4, 0, 16696, { { 0x7, 0, 19031 } } }, { 4, 0, 19024, { { 0x7, 0, 19807 } } },
};
#else
/* 0x800FA830 */
MainDiscSegment g_saulKadaRuinsVoiceClips[26] = {
    { 4, 0, 0, { { 0, 0, 5920 } } },        { 4, 0, 5920, { { 0, 0, 17064 } } },
    { 4, 0, 0, { { 0x1, 0, 2209 } } },      { 4, 0, 2208, { { 0x1, 0, 4417 } } },
    { 4, 0, 4416, { { 0x1, 0, 6057 } } },   { 4, 0, 6056, { { 0x1, 0, 10833 } } },
    { 4, 0, 0, { { 0x2, 0, 2946 } } },      { 4, 0, 2944, { { 0x2, 0, 4010 } } },
    { 4, 0, 4008, { { 0x2, 0, 8178 } } },   { 4, 0, 0, { { 0x3, 0, 4411 } } },
    { 4, 0, 4408, { { 0x3, 0, 14779 } } },  { 4, 0, 0, { { 0x4, 0, 1316 } } },
    { 4, 0, 1312, { { 0x4, 0, 3892 } } },   { 4, 0, 3888, { { 0x4, 0, 5652 } } },
    { 4, 0, 5648, { { 0x4, 0, 7612 } } },   { 4, 0, 0, { { 0x5, 0, 3925 } } },
    { 4, 0, 3920, { { 0x5, 0, 4909 } } },   { 4, 0, 4904, { { 0x5, 0, 5933 } } },
    { 4, 0, 5928, { { 0x5, 0, 9205 } } },   { 4, 0, 9200, { { 0x5, 0, 13125 } } },
    { 4, 0, 0, { { 0x6, 0, 990 } } },       { 4, 0, 984, { { 0x6, 0, 12750 } } },
    { 4, 0, 0, { { 0x7, 0, 15927 } } },     { 4, 0, 15920, { { 0x7, 0, 16703 } } },
    { 4, 0, 16696, { { 0x7, 0, 19031 } } }, { 4, 0, 19024, { { 0x7, 0, 19807 } } },
};
#endif

#if MML2_REGION_JP
/* 0x800FA900 */
MainDiscSegment g_saulKadaRuinsVoiceClipsHigh[59] = {
    { 13, 0, 0, { { 0x80, 0, 352 } } },  { 13, 0, 352, { { 0x80, 0, 2464 } } },
    { 13, 0, 0, { { 0x81, 0, 1281 } } }, { 13, 0, 1280, { { 0x81, 0, 2913 } } },
    { 13, 0, 0, { { 0x82, 0, 1378 } } }, { 13, 0, 1376, { { 0x82, 0, 2210 } } },
    { 13, 0, 0, { { 0x83, 0, 707 } } },  { 13, 0, 704, { { 0x83, 0, 1635 } } },
    { 13, 0, 0, { { 0x84, 0, 1284 } } }, { 13, 0, 1280, { { 0x84, 0, 1636 } } },
    { 13, 0, 0, { { 0x85, 0, 773 } } },  { 13, 0, 768, { { 0x85, 0, 1829 } } },
    { 13, 0, 0, { { 0x86, 0, 1126 } } }, { 13, 0, 1120, { { 0x86, 0, 3238 } } },
    { 13, 0, 0, { { 0x87, 0, 871 } } },  { 13, 0, 864, { { 0x87, 0, 2823 } } },
    { 13, 0, 0, { { 0x88, 0, 2088 } } }, { 13, 0, 2080, { { 0x88, 0, 3240 } } },
    { 13, 0, 0, { { 0x89, 0, 681 } } },  { 13, 0, 672, { { 0x89, 0, 1097 } } },
    { 13, 0, 0, { { 0x8A, 0, 298 } } },  { 13, 0, 288, { { 0x8A, 0, 1290 } } },
    { 13, 0, 0, { { 0x8B, 0, 299 } } },  { 13, 0, 288, { { 0x8B, 0, 555 } } },
    { 13, 0, 0, { { 0x8C, 0, 364 } } },  { 13, 0, 352, { { 0x8C, 0, 556 } } },
    { 13, 0, 0, { { 0x8D, 0, 365 } } },  { 13, 0, 352, { { 0x8D, 0, 845 } } },
    { 13, 0, 0, { { 0x8E, 0, 974 } } },  { 13, 0, 960, { { 0x8E, 0, 1454 } } },
    { 13, 0, 0, { { 0x8F, 0, 463 } } },  { 13, 0, 448, { { 0x8F, 0, 911 } } },
    { 13, 0, 0, { { 0x90, 0, 368 } } },  { 13, 0, 352, { { 0x90, 0, 624 } } },
    { 13, 0, 0, { { 0x91, 0, 625 } } },  { 13, 0, 608, { { 0x91, 0, 1201 } } },
    { 13, 0, 0, { { 0x92, 0, 2002 } } }, { 13, 0, 1984, { { 0x92, 0, 2930 } } },
    { 13, 0, 0, { { 0x93, 0, 947 } } },  { 13, 0, 928, { { 0x93, 0, 1523 } } },
    { 13, 0, 0, { { 0x94, 0, 628 } } },  { 13, 0, 608, { { 0x94, 0, 1428 } } },
    { 13, 0, 0, { { 0x95, 0, 725 } } },  { 13, 0, 704, { { 0x95, 0, 1685 } } },
    { 13, 0, 0, { { 0x96, 0, 534 } } },  { 13, 0, 512, { { 0x96, 0, 918 } } },
    { 13, 0, 0, { { 0x97, 0, 631 } } },  { 13, 0, 608, { { 0x97, 0, 1655 } } },
    { 13, 0, 0, { { 0x98, 0, 888 } } },  { 13, 0, 864, { { 0x98, 0, 1720 } } },
    { 13, 0, 0, { { 0x99, 0, 537 } } },  { 13, 0, 512, { { 0x99, 0, 825 } } },
    { 13, 0, 0, { { 0x9A, 0, 602 } } },  { 13, 0, 576, { { 0x9A, 0, 1850 } } },
    { 13, 0, 0, { { 0x9B, 0, 283 } } },  { 13, 0, 256, { { 0x9B, 0, 955 } } },
    { 13, 0, 0, { { 0x9C, 0, 476 } } },  { 13, 0, 448, { { 0x9C, 0, 1244 } } },
    { 13, 0, 0, { { 0x9D, 0, 701 } } },
};
#else
/* 0x800FA900 */
MainDiscSegment g_saulKadaRuinsVoiceClipsHigh[59] = {
    { 13, 0, 0, { { 0x80, 0, 352 } } },  { 13, 0, 352, { { 0x80, 0, 1792 } } },
    { 13, 0, 0, { { 0x81, 0, 1185 } } }, { 13, 0, 1184, { { 0x81, 0, 2785 } } },
    { 13, 0, 0, { { 0x82, 0, 1282 } } }, { 13, 0, 1280, { { 0x82, 0, 1794 } } },
    { 13, 0, 0, { { 0x83, 0, 643 } } },  { 13, 0, 640, { { 0x83, 0, 1251 } } },
    { 13, 0, 0, { { 0x84, 0, 1124 } } }, { 13, 0, 1120, { { 0x84, 0, 1412 } } },
    { 13, 0, 0, { { 0x85, 0, 773 } } },  { 13, 0, 768, { { 0x85, 0, 1477 } } },
    { 13, 0, 0, { { 0x86, 0, 838 } } },  { 13, 0, 832, { { 0x86, 0, 2630 } } },
    { 13, 0, 0, { { 0x87, 0, 519 } } },  { 13, 0, 512, { { 0x87, 0, 1959 } } },
    { 13, 0, 0, { { 0x88, 0, 1992 } } }, { 13, 0, 1984, { { 0x88, 0, 2760 } } },
    { 13, 0, 0, { { 0x89, 0, 489 } } },  { 13, 0, 480, { { 0x89, 0, 937 } } },
    { 13, 0, 0, { { 0x8A, 0, 298 } } },  { 13, 0, 288, { { 0x8A, 0, 970 } } },
    { 13, 0, 0, { { 0x8B, 0, 299 } } },  { 13, 0, 288, { { 0x8B, 0, 555 } } },
    { 13, 0, 0, { { 0x8C, 0, 300 } } },  { 13, 0, 288, { { 0x8C, 0, 492 } } },
    { 13, 0, 0, { { 0x8D, 0, 301 } } },  { 13, 0, 288, { { 0x8D, 0, 653 } } },
    { 13, 0, 0, { { 0x8E, 0, 942 } } },  { 13, 0, 928, { { 0x8E, 0, 1326 } } },
    { 13, 0, 0, { { 0x8F, 0, 463 } } },  { 13, 0, 448, { { 0x8F, 0, 815 } } },
    { 13, 0, 0, { { 0x90, 0, 368 } } },  { 13, 0, 352, { { 0x90, 0, 592 } } },
    { 13, 0, 0, { { 0x91, 0, 497 } } },  { 13, 0, 480, { { 0x91, 0, 945 } } },
    { 13, 0, 0, { { 0x92, 0, 1938 } } }, { 13, 0, 1920, { { 0x92, 0, 2674 } } },
    { 13, 0, 0, { { 0x93, 0, 755 } } },  { 13, 0, 736, { { 0x93, 0, 1299 } } },
    { 13, 0, 0, { { 0x94, 0, 596 } } },  { 13, 0, 576, { { 0x94, 0, 1236 } } },
    { 13, 0, 0, { { 0x95, 0, 693 } } },  { 13, 0, 672, { { 0x95, 0, 1653 } } },
    { 13, 0, 0, { { 0x96, 0, 534 } } },  { 13, 0, 512, { { 0x96, 0, 790 } } },
    { 13, 0, 0, { { 0x97, 0, 599 } } },  { 13, 0, 576, { { 0x97, 0, 1623 } } },
    { 13, 0, 0, { { 0x98, 0, 856 } } },  { 13, 0, 832, { { 0x98, 0, 1656 } } },
    { 13, 0, 0, { { 0x99, 0, 537 } } },  { 13, 0, 512, { { 0x99, 0, 825 } } },
    { 13, 0, 0, { { 0x9A, 0, 602 } } },  { 13, 0, 576, { { 0x9A, 0, 1658 } } },
    { 13, 0, 0, { { 0x9B, 0, 283 } } },  { 13, 0, 256, { { 0x9B, 0, 795 } } },
    { 13, 0, 0, { { 0x9C, 0, 476 } } },  { 13, 0, 448, { { 0x9C, 0, 1116 } } },
    { 13, 0, 0, { { 0x9D, 0, 605 } } },
};
#endif

/* 0x800FAAD8 */
AreaSignal g_saulKadaRuinsAreaSignals[4] = {
    { 0x290020, 0, 0 },
    { 0x1290020, 0, 0 },
    { 0x2290020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* clang-format off */
/* 0x800FABA0 */
EntitySpawn g_saulKadaRuinsAArea6TalkingNpc[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, 1024, 0, -192, 2048 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FABB4 */
EntitySpawn g_saulKadaRuinsAArea0MessageTrigger[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_SAUL_KADA_RUINS_A_THIRD_RUINS, 0, 13, 0 }, 0, 0, 0, 0x580 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FABC8 */
EntitySpawn g_saulKadaRuinsAArea1MessageTrigger[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 7, 0, { MESSAGE_SAUL_KADA_RUINS_A_ELEVATOR_NO_POWER, 0, 13, 0 }, 1456, -1, -1, 0x582 },
};
/* clang-format on */

/* 0x800FB234 */
CollisionShape g_wojigaironWindowsCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800FB240 */
CollisionCylinder g_wojigaironWindowsExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800FB400 */
uint8_t g_lavaSmokeMapPieces1[24] = {
    22, 16, 17, 18, 19, 20, 21, 22, 23, 29, 30, 31, 32, 33, 34, 35, 40, 48, 58, 59, 64, 65, 66, 0,
};

/* 0x800FB6A8 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800FB6C8 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800FB6F0 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800FB718 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800FB740 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x800FB9B4 */
MapItemMarker g_saulKadaRuinsNoMapMarkers[1] = {
    { MAP_MARKERS_END },
};

/* 0x800FB9BC */
MapItemMarker g_saulKadaRuinsRoom11MapMarkers[3] = {
    { 0x2C6, 0, -768, 1792 },
    { 0x2C3, 0, 768, 1792 },
    { MAP_MARKERS_END },
};

/* 0x800FB9D4 */
MapItemMarker g_saulKadaRuinsRoom17MapMarkers[4] = {
    { 0x2C4, 0, -512, 768 },
    { 0x2C0, 0, 512, 768 },
    { 0x2C1, 0, 0, 896 },
    { MAP_MARKERS_END },
};

/* 0x800FB9F4 */
MapItemMarker g_saulKadaRuinsRoom26MapMarkers[3] = {
    { 0x2C5, 0, -512, -896 },
    { 0x2C2, 0, 512, -896 },
    { MAP_MARKERS_END },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_saul_kada_ruins_a_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_lavaSmokeMapPieces1, sizeof(g_lavaSmokeMapPieces1)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAActorTypes, sizeof(g_saulKadaRuinsAActorTypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea0Doors, sizeof(g_saulKadaRuinsAArea0Doors)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea0Entities, sizeof(g_saulKadaRuinsAArea0Entities)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea0MessageTrigger, sizeof(g_saulKadaRuinsAArea0MessageTrigger)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea1Doors, sizeof(g_saulKadaRuinsAArea1Doors)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea1Entities, sizeof(g_saulKadaRuinsAArea1Entities)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea1MessageTrigger, sizeof(g_saulKadaRuinsAArea1MessageTrigger)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea2Doors, sizeof(g_saulKadaRuinsAArea2Doors)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea2Entities, sizeof(g_saulKadaRuinsAArea2Entities)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea3Doors, sizeof(g_saulKadaRuinsAArea3Doors)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea3Entities, sizeof(g_saulKadaRuinsAArea3Entities)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea4Doors, sizeof(g_saulKadaRuinsAArea4Doors)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea4Entities, sizeof(g_saulKadaRuinsAArea4Entities)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea5Doors, sizeof(g_saulKadaRuinsAArea5Doors)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea5Entities, sizeof(g_saulKadaRuinsAArea5Entities)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea6Doors, sizeof(g_saulKadaRuinsAArea6Doors)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea6Entities, sizeof(g_saulKadaRuinsAArea6Entities)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAArea6TalkingNpc, sizeof(g_saulKadaRuinsAArea6TalkingNpc)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAAreaCameras, sizeof(g_saulKadaRuinsAAreaCameras)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAAreaDoors, sizeof(g_saulKadaRuinsAAreaDoors)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAAreaDrawSettings, sizeof(g_saulKadaRuinsAAreaDrawSettings)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAAreaEntities, sizeof(g_saulKadaRuinsAAreaEntities)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAAreaUpdatesStory13, sizeof(g_saulKadaRuinsAAreaUpdatesStory13)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAAreaUpdatesStory14To20, sizeof(g_saulKadaRuinsAAreaUpdatesStory14To20)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsABackdrops, sizeof(g_saulKadaRuinsABackdrops)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsABackgroundLayers, sizeof(g_saulKadaRuinsABackgroundLayers)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsABouncingDebrisSubtypes, sizeof(g_saulKadaRuinsABouncingDebrisSubtypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAEventScenes, sizeof(g_saulKadaRuinsAEventScenes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAFogLevels, sizeof(g_saulKadaRuinsAFogLevels)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAGolbeshSubtypes, sizeof(g_saulKadaRuinsAGolbeshSubtypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAIdleAreaUpdates, sizeof(g_saulKadaRuinsAIdleAreaUpdates)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAKoniSubtypes, sizeof(g_saulKadaRuinsAKoniSubtypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAMapTileTextures, sizeof(g_saulKadaRuinsAMapTileTextures)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAMiitanSubtypes, sizeof(g_saulKadaRuinsAMiitanSubtypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAModelTypes, sizeof(g_saulKadaRuinsAModelTypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsANoSpawnTriggers, sizeof(g_saulKadaRuinsANoSpawnTriggers)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAObjectTypes, sizeof(g_saulKadaRuinsAObjectTypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade0Keys, sizeof(g_saulKadaRuinsAPaletteFade0Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade10Keys, sizeof(g_saulKadaRuinsAPaletteFade10Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade11Keys, sizeof(g_saulKadaRuinsAPaletteFade11Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade12Keys, sizeof(g_saulKadaRuinsAPaletteFade12Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade13Keys, sizeof(g_saulKadaRuinsAPaletteFade13Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade14Keys, sizeof(g_saulKadaRuinsAPaletteFade14Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade15Keys, sizeof(g_saulKadaRuinsAPaletteFade15Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade16Keys, sizeof(g_saulKadaRuinsAPaletteFade16Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade17Keys, sizeof(g_saulKadaRuinsAPaletteFade17Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade18Keys, sizeof(g_saulKadaRuinsAPaletteFade18Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade19Keys, sizeof(g_saulKadaRuinsAPaletteFade19Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade1Keys, sizeof(g_saulKadaRuinsAPaletteFade1Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade2Keys, sizeof(g_saulKadaRuinsAPaletteFade2Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade3Keys, sizeof(g_saulKadaRuinsAPaletteFade3Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade4Keys, sizeof(g_saulKadaRuinsAPaletteFade4Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade5Keys, sizeof(g_saulKadaRuinsAPaletteFade5Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade6Keys, sizeof(g_saulKadaRuinsAPaletteFade6Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade7Keys, sizeof(g_saulKadaRuinsAPaletteFade7Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade8Keys, sizeof(g_saulKadaRuinsAPaletteFade8Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFade9Keys, sizeof(g_saulKadaRuinsAPaletteFade9Keys)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPaletteFades, sizeof(g_saulKadaRuinsAPaletteFades)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAPohSubtypes, sizeof(g_saulKadaRuinsAPohSubtypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsARisingSmokeSubtypes, sizeof(g_saulKadaRuinsARisingSmokeSubtypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsARuinsElevatorSubtypes, sizeof(g_saulKadaRuinsARuinsElevatorSubtypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAShoebafunSubtypes, sizeof(g_saulKadaRuinsAShoebafunSubtypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASmallTypes, sizeof(g_saulKadaRuinsASmallTypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnGroup0, sizeof(g_saulKadaRuinsASpawnGroup0)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnGroup1, sizeof(g_saulKadaRuinsASpawnGroup1)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnGroup10, sizeof(g_saulKadaRuinsASpawnGroup10)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnGroup2, sizeof(g_saulKadaRuinsASpawnGroup2)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnGroup3, sizeof(g_saulKadaRuinsASpawnGroup3)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnGroup4, sizeof(g_saulKadaRuinsASpawnGroup4)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnGroup5, sizeof(g_saulKadaRuinsASpawnGroup5)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnGroup6, sizeof(g_saulKadaRuinsASpawnGroup6)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnGroup7, sizeof(g_saulKadaRuinsASpawnGroup7)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnGroup8, sizeof(g_saulKadaRuinsASpawnGroup8)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnGroup9, sizeof(g_saulKadaRuinsASpawnGroup9)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnGroups, sizeof(g_saulKadaRuinsASpawnGroups)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsASpawnTriggers, sizeof(g_saulKadaRuinsASpawnTriggers)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAStageAreaUpdates, sizeof(g_saulKadaRuinsAStageAreaUpdates)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsATownspersonSubtypes, sizeof(g_saulKadaRuinsATownspersonSubtypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAUnitTypes, sizeof(g_saulKadaRuinsAUnitTypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAWojigaironSubtypes, sizeof(g_saulKadaRuinsAWojigaironSubtypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAWolfonSubtypes, sizeof(g_saulKadaRuinsAWolfonSubtypes)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAreaSignals, sizeof(g_saulKadaRuinsAreaSignals)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsMapMarkers, sizeof(g_saulKadaRuinsMapMarkers)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsNoMapMarkers, sizeof(g_saulKadaRuinsNoMapMarkers)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsRoom11MapMarkers, sizeof(g_saulKadaRuinsRoom11MapMarkers)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsRoom17MapMarkers, sizeof(g_saulKadaRuinsRoom17MapMarkers)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsRoom26MapMarkers, sizeof(g_saulKadaRuinsRoom26MapMarkers)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsVoiceClips, sizeof(g_saulKadaRuinsVoiceClips)},
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsVoiceClipsHigh, sizeof(g_saulKadaRuinsVoiceClipsHigh)},
    {"DAT/ST26T.BIN", (void *)&g_wojigaironWindowsCollisionShape, sizeof(g_wojigaironWindowsCollisionShape)},
    {"DAT/ST26T.BIN", (void *)&g_wojigaironWindowsExtraCollisionShapes, sizeof(g_wojigaironWindowsExtraCollisionShapes)},
    {"DAT/ST27T.BIN", (void *)&g_lavaSmokeMapPieces1, sizeof(g_lavaSmokeMapPieces1)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsAEventScenes, sizeof(g_saulKadaRuinsAEventScenes)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsAKoniSubtypes, sizeof(g_saulKadaRuinsAKoniSubtypes)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsAShoebafunSubtypes, sizeof(g_saulKadaRuinsAShoebafunSubtypes)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBAreaUpdatesStory0To12, sizeof(g_saulKadaRuinsBAreaUpdatesStory0To12)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBAreaUpdatesStory13, sizeof(g_saulKadaRuinsBAreaUpdatesStory13)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBAreaUpdatesStory14To20, sizeof(g_saulKadaRuinsBAreaUpdatesStory14To20)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBDrillBonSubtypes, sizeof(g_saulKadaRuinsBDrillBonSubtypes)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBModelType27Subtypes, sizeof(g_saulKadaRuinsBModelType27Subtypes)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBNakelSubtypes, sizeof(g_saulKadaRuinsBNakelSubtypes)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBSharukurusuSubtypes, sizeof(g_saulKadaRuinsBSharukurusuSubtypes)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBTreasureChestSubtypes, sizeof(g_saulKadaRuinsBTreasureChestSubtypes)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsMapMarkers, sizeof(g_saulKadaRuinsMapMarkers)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsNoMapMarkers, sizeof(g_saulKadaRuinsNoMapMarkers)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsRoom11MapMarkers, sizeof(g_saulKadaRuinsRoom11MapMarkers)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsRoom17MapMarkers, sizeof(g_saulKadaRuinsRoom17MapMarkers)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsRoom26MapMarkers, sizeof(g_saulKadaRuinsRoom26MapMarkers)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsVoiceClips, sizeof(g_saulKadaRuinsVoiceClips)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsVoiceClipsHigh, sizeof(g_saulKadaRuinsVoiceClipsHigh)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsCAreaUpdatesStory13, sizeof(g_saulKadaRuinsCAreaUpdatesStory13)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsCAreaUpdatesStory14To20, sizeof(g_saulKadaRuinsCAreaUpdatesStory14To20)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsEarlyStoryAreaUpdates, sizeof(g_saulKadaRuinsEarlyStoryAreaUpdates)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsMapMarkers, sizeof(g_saulKadaRuinsMapMarkers)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsNoMapMarkers, sizeof(g_saulKadaRuinsNoMapMarkers)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsRoom11MapMarkers, sizeof(g_saulKadaRuinsRoom11MapMarkers)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsRoom17MapMarkers, sizeof(g_saulKadaRuinsRoom17MapMarkers)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsRoom26MapMarkers, sizeof(g_saulKadaRuinsRoom26MapMarkers)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDAreaUpdatesStory0To12, sizeof(g_saulKadaRuinsDAreaUpdatesStory0To12)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDAreaUpdatesStory13To20, sizeof(g_saulKadaRuinsDAreaUpdatesStory13To20)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsMapMarkers, sizeof(g_saulKadaRuinsMapMarkers)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsNoMapMarkers, sizeof(g_saulKadaRuinsNoMapMarkers)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsRoom11MapMarkers, sizeof(g_saulKadaRuinsRoom11MapMarkers)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsRoom17MapMarkers, sizeof(g_saulKadaRuinsRoom17MapMarkers)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsRoom26MapMarkers, sizeof(g_saulKadaRuinsRoom26MapMarkers)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironWindowsCollisionShape, sizeof(g_wojigaironWindowsCollisionShape)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironWindowsExtraCollisionShapes, sizeof(g_wojigaironWindowsExtraCollisionShapes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDAreaUpdatesStory0To12, sizeof(g_saulKadaRuinsDAreaUpdatesStory0To12)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDAreaUpdatesStory13To20, sizeof(g_saulKadaRuinsDAreaUpdatesStory13To20)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsMapMarkers, sizeof(g_saulKadaRuinsMapMarkers)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsNoMapMarkers, sizeof(g_saulKadaRuinsNoMapMarkers)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsRoom11MapMarkers, sizeof(g_saulKadaRuinsRoom11MapMarkers)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsRoom17MapMarkers, sizeof(g_saulKadaRuinsRoom17MapMarkers)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsRoom26MapMarkers, sizeof(g_saulKadaRuinsRoom26MapMarkers)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironWindowsCollisionShape, sizeof(g_wojigaironWindowsCollisionShape)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironWindowsExtraCollisionShapes, sizeof(g_wojigaironWindowsExtraCollisionShapes)},
    {"DAT/ST34T.BIN", (void *)&g_lavaSmokeMapPieces1, sizeof(g_lavaSmokeMapPieces1)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsEAreaUpdatesStory13, sizeof(g_saulKadaRuinsEAreaUpdatesStory13)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsEAreaUpdatesStory14To20, sizeof(g_saulKadaRuinsEAreaUpdatesStory14To20)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsEarlyStoryAreaUpdates, sizeof(g_saulKadaRuinsEarlyStoryAreaUpdates)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsMapMarkers, sizeof(g_saulKadaRuinsMapMarkers)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsNoMapMarkers, sizeof(g_saulKadaRuinsNoMapMarkers)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsRoom11MapMarkers, sizeof(g_saulKadaRuinsRoom11MapMarkers)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsRoom17MapMarkers, sizeof(g_saulKadaRuinsRoom17MapMarkers)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsRoom26MapMarkers, sizeof(g_saulKadaRuinsRoom26MapMarkers)},
    {0},
};
