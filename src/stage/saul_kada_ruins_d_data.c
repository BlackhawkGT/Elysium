#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "collision_shape.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "scalar_types.h"
#include "staff_roll_steps.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "saul_kada_ruins_map.h"

void UpdateScreenWave(Unit *self);
void UpdateEnergyBallBurst(Unit *self);
void UpdateAttachedGlow(Unit *state);
void UpdateMessageTrigger(SmallEntity *trigger);
void UpdateSaulKadaRuinsLavaSmoke(SmallEntity *self);
void UpdateSaulKadaRuinsLavaSmoke_SaulKadaRuinsB(SmallEntity *self);
void UpdateWojigaironShot(SceneObject *self);
void RunDoorScene6(EventScene *scene);
void UpdateWojigairon(Actor *self);
void UpdateWojigairon_Variant1(Actor *self);
void UpdateWojigairon_Variant2(Actor *self);
void UpdateFlameTrail(Model *self);
void UpdateStalactite_Variant1(Model *self);
void UpdateRaceHourglass(Model *self);
void UpdateFlameSpray(SceneObject *self);
void UpdateDrillBonChasingBomb_SaulKadaRuins(SceneObject *self);
void UpdateWojigaironHomingOrb(SceneObject *self);
void UpdateAnimatedSpriteUnit(Unit *state);
void UpdateAnimatedSpriteUnit_Stage00(Unit *state);
void UpdateAnimatedSpriteUnit_KitoVillage(Unit *state);
void SaulKadaRuinsD_UpdateColorBurstUnit(void *state);
void SaulKadaRuinsD_UpdateColorBurstUnit2(void *state);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void UpdateCalbaniaPlainsASpawner(SmallEntity *self);
void AnimateSaulKadaRuinsDTexture(SmallEntity *animator);

/* 0x800F5BA0 in DAT/ST3302T.BIN */
ActorFunc g_saulKadaRuinsDWojigaironSubtypes[] = {
    UpdateWojigairon,
    UpdateWojigairon_Variant1,
    UpdateWojigairon_Variant2,
};

/* 0x800F5CF4 in DAT/ST3302T.BIN */
ModelFunc g_saulKadaRuinsDStalactiteSubtypes[] = {
    0,
    UpdateStalactite_Variant1,
};

/* 0x800F5E08 in DAT/ST3302T.BIN */
SceneObjectFunc g_saulKadaRuinsDObjectTypes[] = {
    0, 0, 0, 0, 0, UpdateFlameSpray,          0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateWojigaironShot, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, UpdateWojigaironHomingOrb,
};

/* 0x800F5E74 in DAT/ST3302T.BIN */
UnitFunc g_saulKadaRuinsDUnitTypes[] = {
    0, 0, 0, 0, 0, 0, UpdateAttachedGlow, 0, UpdateEnergyBallBurst, 0, UpdateScreenWave,
};

/* 0x800F5EA0 in DAT/ST3302T.BIN */
SmallEntityFunc g_saulKadaRuinsDSmallTypes[] = {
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
    UpdateLockedDoorPaletteFades,
    UpdateSaulKadaRuinsLavaSmoke,
    0,
    0,
    0,
    AnimateSaulKadaRuinsDTexture,
    UpdateMessageTrigger,
};

/* 0x800F5FFC in DAT/ST3302T.BIN */
EventSceneStepFunc g_saulKadaRuinsDEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6,
};

/* 0x800F5CF0 in DAT/ST3302T.BIN */
ModelFunc g_saulKadaRuinsDModelType32Subtypes[] = {
    UpdateFlameTrail,
};

extern ActorFunc g_saulKadaRuinsDWojigaironSubtypes[];

/* clang-format off */
/* 0x800F5BAC in DAT/ST3302T.BIN */
ActorFunc *g_saulKadaRuinsDActorTypes[80] = {
    /* 0x00 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x20 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x28 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x30 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x38 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x40 */ 0, 0, 0, 0, 0, g_saulKadaRuinsDWojigaironSubtypes, 0, 0,
    /* 0x48 */ 0, 0, 0, 0, 0, 0, 0, 0,
};
/* clang-format on */

/* 0x800F5F74 in DAT/ST33T.BIN */
SpawnTrigger g_saulKadaRuinsDNoSpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800F5F7C in DAT/ST3302T.BIN */
SpawnTrigger *g_saulKadaRuinsDSpawnTriggers[1] = { g_saulKadaRuinsDNoSpawnTriggers };

/* 0x800F5F80 in DAT/ST3302T.BIN */
AreaDoor g_saulKadaRuinsDArea0Doors[5] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 6, { -4584, 0, 512, 1024 }, { 1512, 0, 0, 1024 } },
    { 0x03, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 0, { 0, 0, 4072, 2048 }, { 512, -64, -7144, 2048 } },
    { 0x03, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x34, 0, { -4584, 0, -2560, 1024 }, { 1512, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 2, { 4584, 0, -2560, 3072 }, { -2536, 0, 512, 3072 } },
    { LIST_END },
};

/* 0x800F5FF8 in DAT/ST3302T.BIN */
AreaDoor *g_saulKadaRuinsDAreaDoors[1] = { g_saulKadaRuinsDArea0Doors };

extern GroupSpawn g_saulKadaRuinsDSpawnGroup0[];

/* 0x800F5F70 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
GroupSpawn *g_saulKadaRuinsDSpawnGroups[1] = {
    g_saulKadaRuinsDSpawnGroup0,
};

void UpdateWojigaironFireBreath(Model *self);

/* 0x800F5CFC in DAT/ST3302T.BIN */
ModelFunc g_saulKadaRuinsDModelType3CSubtypes[] = {
    UpdateWojigaironFireBreath,
};

extern PaletteFadeKey g_saulKadaRuinsDPaletteFade14Steps[];
extern PaletteFadeKey g_saulKadaRuinsDPaletteFade15Steps[];
extern PaletteFadeKey g_saulKadaRuinsDPaletteFade16Steps[];
extern PaletteFadeKey g_saulKadaRuinsDPaletteFade17Steps[];
extern PaletteFadeKey g_saulKadaRuinsDPaletteFade18Steps[];

/* 0x800F61C8 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade0Steps[2] = {
    { 0x98, 0x02, 30, 0 },
    { 0x88, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F61D0 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade1Steps[2] = {
    { 0xA8, 0x02, 30, 0 },
    { 0xB8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F61D8 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade2Steps[2] = {
    { 0xF0, 0x00, 30, 0 },
    { 0xF1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F61E0 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade3Steps[2] = {
    { 0xF2, 0x00, 30, 0 },
    { 0xF3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F61E8 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade4Steps[2] = {
    { 0xF4, 0x00, 30, 0 },
    { 0xF5, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F61F0 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade5Steps[2] = {
    { 0xC8, 0x02, 30, 0 },
    { 0xD8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F61F8 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade6Steps[2] = {
    { 0xF6, 0x00, 30, 0 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F6200 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade7Steps[2] = {
    { 0xA0, 0x00, 15, 0 },
    { 0xA1, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F6208 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade8Steps[2] = {
    { 0xB4, 0x00, 15, 0 },
    { 0xB5, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F6210 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade9Steps[2] = {
    { 0xB0, 0x00, 15, 0 },
    { 0xB1, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F6218 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade10Steps[2] = {
    { 0xD4, 0x00, 15, 0 },
    { 0xE4, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F6220 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade11Steps[2] = {
    { 0x90, 0x02, 30, 0 },
    { 0xC0, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F6228 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade12Steps[2] = {
    { 0xA2, 0x00, 30, 0 },
    { 0xB2, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F6230 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade13Steps[2] = {
    { 0xD0, 0x00, 30, 0 },
    { 0xE0, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F6270 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
PaletteFadeKey g_saulKadaRuinsDPaletteFade19Steps[2] = {
    { 0xE8, 0x02, 30, 0 },
    { 0xF8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F6278 in DAT/ST3302T.BIN and DAT/ST33T.BIN */
StagePaletteFade g_saulKadaRuinsDPaletteFades[20] = {
    { g_saulKadaRuinsDPaletteFade0Steps, 0 },  { g_saulKadaRuinsDPaletteFade1Steps, 0 },
    { g_saulKadaRuinsDPaletteFade2Steps, 0 },  { g_saulKadaRuinsDPaletteFade3Steps, 0 },
    { g_saulKadaRuinsDPaletteFade4Steps, 0 },  { g_saulKadaRuinsDPaletteFade5Steps, 0 },
    { g_saulKadaRuinsDPaletteFade6Steps, 0 },  { g_saulKadaRuinsDPaletteFade7Steps, 0 },
    { g_saulKadaRuinsDPaletteFade8Steps, 0 },  { g_saulKadaRuinsDPaletteFade9Steps, 0 },
    { g_saulKadaRuinsDPaletteFade10Steps, 0 }, { g_saulKadaRuinsDPaletteFade11Steps, 0 },
    { g_saulKadaRuinsDPaletteFade12Steps, 0 }, { g_saulKadaRuinsDPaletteFade13Steps, 0 },
    { g_saulKadaRuinsDPaletteFade14Steps, 0 }, { g_saulKadaRuinsDPaletteFade15Steps, 0 },
    { g_saulKadaRuinsDPaletteFade16Steps, 0 }, { g_saulKadaRuinsDPaletteFade17Steps, 0 },
    { g_saulKadaRuinsDPaletteFade18Steps, 0 }, { g_saulKadaRuinsDPaletteFade19Steps, 0 },
};

void UpdateRisingSmokePuffs(Model *self);

/* 0x800F5CEC */
ModelFunc g_saulKadaRuinsDModelType2ESubtypes[] = {
    UpdateRisingSmokePuffs,
};

void UpdateSaulKadaRuinsDoorKey(Model *self);

/* 0x800F5D00 */
ModelFunc g_saulKadaRuinsDModelType40Subtypes[] = {
    UpdateSaulKadaRuinsDoorKey,
};

/* 0x800F5D04 */
ModelFunc *g_saulKadaRuinsDModelTypes[] = {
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
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsDModelType2ESubtypes,
    0,
    0,
    0,
    g_saulKadaRuinsDModelType32Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsDStalactiteSubtypes,
    g_saulKadaRuinsDModelType3CSubtypes,
    0,
    0,
    0,
    g_saulKadaRuinsDModelType40Subtypes,
};

extern EntitySpawn g_saulKadaRuinsDArea0Entities[];

/* 0x800F5F54 */
EntitySpawn *g_saulKadaRuinsDAreaEntities[] = {
    g_saulKadaRuinsDArea0Entities,
};

extern StageAreaUpdate g_saulKadaRuinsDAreaUpdatesStory0To12[];
extern StageAreaUpdate g_saulKadaRuinsDAreaUpdatesStory13To20[];

/* 0x800F65B4 */
StageAreaUpdate *g_saulKadaRuinsDStageAreaUpdates[] = {
    g_saulKadaRuinsDAreaUpdatesStory0To12,  g_saulKadaRuinsDAreaUpdatesStory0To12,
    g_saulKadaRuinsDAreaUpdatesStory0To12,  g_saulKadaRuinsDAreaUpdatesStory0To12,
    g_saulKadaRuinsDAreaUpdatesStory0To12,  g_saulKadaRuinsDAreaUpdatesStory0To12,
    g_saulKadaRuinsDAreaUpdatesStory0To12,  g_saulKadaRuinsDAreaUpdatesStory0To12,
    g_saulKadaRuinsDAreaUpdatesStory0To12,  g_saulKadaRuinsDAreaUpdatesStory0To12,
    g_saulKadaRuinsDAreaUpdatesStory0To12,  g_saulKadaRuinsDAreaUpdatesStory0To12,
    g_saulKadaRuinsDAreaUpdatesStory0To12,  g_saulKadaRuinsDAreaUpdatesStory13To20,
    g_saulKadaRuinsDAreaUpdatesStory13To20, g_saulKadaRuinsDAreaUpdatesStory13To20,
    g_saulKadaRuinsDAreaUpdatesStory13To20, g_saulKadaRuinsDAreaUpdatesStory13To20,
    g_saulKadaRuinsDAreaUpdatesStory13To20, g_saulKadaRuinsDAreaUpdatesStory13To20,
    g_saulKadaRuinsDAreaUpdatesStory13To20,
};

extern MapItemMarker g_saulKadaRuinsNoMapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom11MapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom17MapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom26MapMarkers[];

/* 0x800F70F8 */
extern MapItemMarker *g_saulKadaRuinsMapMarkers[];

/* 0x800F5F10 */
BackgroundLayerSettings **g_saulKadaRuinsDBackgroundLayers[] = {
    0,
};

/* 0x800F5F14 */
uint32_t *g_saulKadaRuinsDBackdrops[] = {
    0,
};

/* 0x800F5F18 */
EntitySpawn g_saulKadaRuinsDArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -4096, -1, 512, 3072 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800F5F58 */
GroupSpawn g_saulKadaRuinsDSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800F6018 */
AreaCamera g_saulKadaRuinsDAreaCameras[1] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F6024 */
MapTileTextures g_saulKadaRuinsDMapTileTextures = {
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
      { 0, 0, 0, 0 },      { 0, 0, 0, 0 } }
};

/* 0x800F6124 */
uint32_t g_saulKadaRuinsDFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800F61A4 */
MapRenderSettings g_saulKadaRuinsDAreaDrawSettings[1] = {
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* 0x800F6238 */
PaletteFadeKey g_saulKadaRuinsDPaletteFade14Steps[4] = {
    { 0xA2, 0x00, 0, 0 },
    { 0xA3, 0x00, 1, 0 },
    { 0xB3, 0x00, 30, 0 },
    { 0xA3, 0x00, 30, PALETTE_FADE_JUMP | 2 },
};

/* 0x800F6248 */
PaletteFadeKey g_saulKadaRuinsDPaletteFade15Steps[2] = {
    { 0xA4, 0x00, 0, 0 },
    { 0xA5, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800F6250 */
PaletteFadeKey g_saulKadaRuinsDPaletteFade16Steps[2] = {
    { 0xA6, 0x00, 0, 0 },
    { 0xA7, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800F6258 */
PaletteFadeKey g_saulKadaRuinsDPaletteFade17Steps[4] = {
    { 0xD0, 0x00, 0, 0 },
    { 0xD1, 0x00, 1, 0 },
    { 0xE1, 0x00, 30, 0 },
    { 0xD1, 0x00, 30, PALETTE_FADE_JUMP | 2 },
};

/* 0x800F6268 */
PaletteFadeKey g_saulKadaRuinsDPaletteFade18Steps[2] = {
    { 0xD2, 0x00, 0, 0 },
    { 0xD3, 0x00, 1, PALETTE_FADE_STOP },
};

#if MML2_REGION_JP
/* 0x800F6318 */
MainDiscSegment g_saulKadaRuinsDVoiceClips[23] = {
    { 14, 0, 0, { { 0, 0, 4696 } } },        { 14, 0, 4696, { { 0, 0, 7352 } } },
    { 14, 0, 0, { { 0x1, 0, 2089 } } },      { 14, 0, 2088, { { 0x1, 0, 5929 } } },
    { 14, 0, 5928, { { 0x1, 0, 13201 } } },  { 14, 0, 13200, { { 0x1, 0, 21289 } } },
    { 14, 0, 0, { { 0x2, 0, 22906 } } },     { 14, 0, 0, { { 0x3, 0, 15275 } } },
    { 14, 0, 15272, { { 0x3, 0, 16259 } } }, { 14, 0, 0, { { 0x4, 0, 10052 } } },
    { 14, 0, 10048, { { 0x4, 0, 19692 } } }, { 14, 0, 0, { { 0x5, 0, 8133 } } },
    { 14, 0, 8128, { { 0x5, 0, 12301 } } },  { 14, 0, 0, { { 0x6, 0, 27438 } } },
    { 14, 0, 0, { { 0x7, 0, 7927 } } },      { 14, 0, 7920, { { 0x7, 0, 9127 } } },
    { 14, 0, 9120, { { 0x7, 0, 10031 } } },  { 14, 0, 10024, { { 0x7, 0, 13135 } } },
    { 14, 0, 13128, { { 0x7, 0, 14775 } } }, { 14, 0, 14768, { { 0x7, 0, 17879 } } },
    { 14, 0, 17872, { { 0x7, 0, 22535 } } }, { 14, 0, 22528, { { 0x7, 0, 25519 } } },
    { 14, 0, 25512, { { 0x7, 0, 26343 } } },
};
#else
/* 0x800F6318 */
MainDiscSegment g_saulKadaRuinsDVoiceClips[23] = {
    { 14, 0, 0, { { 0, 0, 4696 } } },        { 14, 0, 4696, { { 0, 0, 7432 } } },
    { 14, 0, 0, { { 0x1, 0, 2089 } } },      { 14, 0, 2088, { { 0x1, 0, 5929 } } },
    { 14, 0, 5928, { { 0x1, 0, 13201 } } },  { 14, 0, 13200, { { 0x1, 0, 21289 } } },
    { 14, 0, 0, { { 0x2, 0, 22906 } } },     { 14, 0, 0, { { 0x3, 0, 15275 } } },
    { 14, 0, 15272, { { 0x3, 0, 16259 } } }, { 14, 0, 0, { { 0x4, 0, 10052 } } },
    { 14, 0, 10048, { { 0x4, 0, 19692 } } }, { 14, 0, 0, { { 0x5, 0, 8133 } } },
    { 14, 0, 8128, { { 0x5, 0, 12301 } } },  { 14, 0, 0, { { 0x6, 0, 27438 } } },
    { 14, 0, 0, { { 0x7, 0, 7927 } } },      { 14, 0, 7920, { { 0x7, 0, 9127 } } },
    { 14, 0, 9120, { { 0x7, 0, 10031 } } },  { 14, 0, 10024, { { 0x7, 0, 13135 } } },
    { 14, 0, 13128, { { 0x7, 0, 14775 } } }, { 14, 0, 14768, { { 0x7, 0, 17879 } } },
    { 14, 0, 17872, { { 0x7, 0, 22535 } } }, { 14, 0, 22528, { { 0x7, 0, 25519 } } },
    { 14, 0, 25512, { { 0x7, 0, 26343 } } },
};
#endif

#if MML2_REGION_JP
/* 0x800F63D0 */
MainDiscSegment g_saulKadaRuinsDVoiceClipsHigh[59] = {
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
/* 0x800F63D0 */
MainDiscSegment g_saulKadaRuinsDVoiceClipsHigh[59] = {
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

/* 0x800F66BC */
EntitySpawn g_saulKadaRuinsDAfterFightMessageTrigger[1] = {
    { ENTITY_ACTIVE, 7, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { 24, 0, 13, 0 }, -1, -1, -1, 0x598 },
};

/* 0x800F6870 */
extern CollisionShape g_wojigaironWindowsCollisionShape;

/* 0x800F687C */
extern CollisionCylinder g_wojigaironWindowsExtraCollisionShapes[1];

/* 0x800F6B28 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800F6B48 */
EntitySpawn g_saulKadaRuinsEvent2DWojigairon[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x45, 1, 0, 0, { 0, 0, 0, 0 }, 512, 0, 512, 1024 },
};

/* 0x800F70A0 */
extern MapItemMarker g_saulKadaRuinsNoMapMarkers[1];

/* 0x800F70A8 */
extern MapItemMarker g_saulKadaRuinsRoom11MapMarkers[3];

/* 0x800F70C0 */
extern MapItemMarker g_saulKadaRuinsRoom17MapMarkers[4];

/* 0x800F70E0 */
extern MapItemMarker g_saulKadaRuinsRoom26MapMarkers[3];

/* 0x800F6680 */
EntitySpawn g_saulKadaRuinsDArea0Units[2] = {
    { ENTITY_ACTIVE, 5, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 17, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 6, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 18, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_saul_kada_ruins_d_data[] = {
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDActorTypes, sizeof(g_saulKadaRuinsDActorTypes)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDAfterFightMessageTrigger, sizeof(g_saulKadaRuinsDAfterFightMessageTrigger)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDArea0Doors, sizeof(g_saulKadaRuinsDArea0Doors)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDArea0Entities, sizeof(g_saulKadaRuinsDArea0Entities)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDArea0Units, sizeof(g_saulKadaRuinsDArea0Units)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDAreaCameras, sizeof(g_saulKadaRuinsDAreaCameras)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDAreaDoors, sizeof(g_saulKadaRuinsDAreaDoors)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDAreaDrawSettings, sizeof(g_saulKadaRuinsDAreaDrawSettings)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDAreaEntities, sizeof(g_saulKadaRuinsDAreaEntities)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDBackdrops, sizeof(g_saulKadaRuinsDBackdrops)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDBackgroundLayers, sizeof(g_saulKadaRuinsDBackgroundLayers)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDEventScenes, sizeof(g_saulKadaRuinsDEventScenes)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDFogLevels, sizeof(g_saulKadaRuinsDFogLevels)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDMapTileTextures, sizeof(g_saulKadaRuinsDMapTileTextures)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDModelType2ESubtypes, sizeof(g_saulKadaRuinsDModelType2ESubtypes)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDModelType32Subtypes, sizeof(g_saulKadaRuinsDModelType32Subtypes)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDModelType3CSubtypes, sizeof(g_saulKadaRuinsDModelType3CSubtypes)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDModelType40Subtypes, sizeof(g_saulKadaRuinsDModelType40Subtypes)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDModelTypes, sizeof(g_saulKadaRuinsDModelTypes)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDNoSpawnTriggers, sizeof(g_saulKadaRuinsDNoSpawnTriggers)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDObjectTypes, sizeof(g_saulKadaRuinsDObjectTypes)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade0Steps, sizeof(g_saulKadaRuinsDPaletteFade0Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade10Steps, sizeof(g_saulKadaRuinsDPaletteFade10Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade11Steps, sizeof(g_saulKadaRuinsDPaletteFade11Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade12Steps, sizeof(g_saulKadaRuinsDPaletteFade12Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade13Steps, sizeof(g_saulKadaRuinsDPaletteFade13Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade14Steps, sizeof(g_saulKadaRuinsDPaletteFade14Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade15Steps, sizeof(g_saulKadaRuinsDPaletteFade15Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade16Steps, sizeof(g_saulKadaRuinsDPaletteFade16Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade17Steps, sizeof(g_saulKadaRuinsDPaletteFade17Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade18Steps, sizeof(g_saulKadaRuinsDPaletteFade18Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade19Steps, sizeof(g_saulKadaRuinsDPaletteFade19Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade1Steps, sizeof(g_saulKadaRuinsDPaletteFade1Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade2Steps, sizeof(g_saulKadaRuinsDPaletteFade2Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade3Steps, sizeof(g_saulKadaRuinsDPaletteFade3Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade4Steps, sizeof(g_saulKadaRuinsDPaletteFade4Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade5Steps, sizeof(g_saulKadaRuinsDPaletteFade5Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade6Steps, sizeof(g_saulKadaRuinsDPaletteFade6Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade7Steps, sizeof(g_saulKadaRuinsDPaletteFade7Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade8Steps, sizeof(g_saulKadaRuinsDPaletteFade8Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFade9Steps, sizeof(g_saulKadaRuinsDPaletteFade9Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDPaletteFades, sizeof(g_saulKadaRuinsDPaletteFades)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDSmallTypes, sizeof(g_saulKadaRuinsDSmallTypes)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDSpawnGroup0, sizeof(g_saulKadaRuinsDSpawnGroup0)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDSpawnGroups, sizeof(g_saulKadaRuinsDSpawnGroups)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDSpawnTriggers, sizeof(g_saulKadaRuinsDSpawnTriggers)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDStageAreaUpdates, sizeof(g_saulKadaRuinsDStageAreaUpdates)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDStalactiteSubtypes, sizeof(g_saulKadaRuinsDStalactiteSubtypes)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDUnitTypes, sizeof(g_saulKadaRuinsDUnitTypes)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDVoiceClips, sizeof(g_saulKadaRuinsDVoiceClips)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDVoiceClipsHigh, sizeof(g_saulKadaRuinsDVoiceClipsHigh)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDWojigaironSubtypes, sizeof(g_saulKadaRuinsDWojigaironSubtypes)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsEvent2DWojigairon, sizeof(g_saulKadaRuinsEvent2DWojigairon)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDActorTypes, sizeof(g_saulKadaRuinsDActorTypes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDAfterFightMessageTrigger, sizeof(g_saulKadaRuinsDAfterFightMessageTrigger)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDArea0Doors, sizeof(g_saulKadaRuinsDArea0Doors)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDArea0Entities, sizeof(g_saulKadaRuinsDArea0Entities)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDArea0Units, sizeof(g_saulKadaRuinsDArea0Units)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDAreaCameras, sizeof(g_saulKadaRuinsDAreaCameras)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDAreaDoors, sizeof(g_saulKadaRuinsDAreaDoors)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDAreaDrawSettings, sizeof(g_saulKadaRuinsDAreaDrawSettings)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDAreaEntities, sizeof(g_saulKadaRuinsDAreaEntities)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDBackdrops, sizeof(g_saulKadaRuinsDBackdrops)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDBackgroundLayers, sizeof(g_saulKadaRuinsDBackgroundLayers)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDEventScenes, sizeof(g_saulKadaRuinsDEventScenes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDFogLevels, sizeof(g_saulKadaRuinsDFogLevels)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDMapTileTextures, sizeof(g_saulKadaRuinsDMapTileTextures)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDModelType2ESubtypes, sizeof(g_saulKadaRuinsDModelType2ESubtypes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDModelType32Subtypes, sizeof(g_saulKadaRuinsDModelType32Subtypes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDModelType3CSubtypes, sizeof(g_saulKadaRuinsDModelType3CSubtypes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDModelType40Subtypes, sizeof(g_saulKadaRuinsDModelType40Subtypes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDModelTypes, sizeof(g_saulKadaRuinsDModelTypes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDNoSpawnTriggers, sizeof(g_saulKadaRuinsDNoSpawnTriggers)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDObjectTypes, sizeof(g_saulKadaRuinsDObjectTypes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade0Steps, sizeof(g_saulKadaRuinsDPaletteFade0Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade10Steps, sizeof(g_saulKadaRuinsDPaletteFade10Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade11Steps, sizeof(g_saulKadaRuinsDPaletteFade11Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade12Steps, sizeof(g_saulKadaRuinsDPaletteFade12Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade13Steps, sizeof(g_saulKadaRuinsDPaletteFade13Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade14Steps, sizeof(g_saulKadaRuinsDPaletteFade14Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade15Steps, sizeof(g_saulKadaRuinsDPaletteFade15Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade16Steps, sizeof(g_saulKadaRuinsDPaletteFade16Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade17Steps, sizeof(g_saulKadaRuinsDPaletteFade17Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade18Steps, sizeof(g_saulKadaRuinsDPaletteFade18Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade19Steps, sizeof(g_saulKadaRuinsDPaletteFade19Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade1Steps, sizeof(g_saulKadaRuinsDPaletteFade1Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade2Steps, sizeof(g_saulKadaRuinsDPaletteFade2Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade3Steps, sizeof(g_saulKadaRuinsDPaletteFade3Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade4Steps, sizeof(g_saulKadaRuinsDPaletteFade4Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade5Steps, sizeof(g_saulKadaRuinsDPaletteFade5Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade6Steps, sizeof(g_saulKadaRuinsDPaletteFade6Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade7Steps, sizeof(g_saulKadaRuinsDPaletteFade7Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade8Steps, sizeof(g_saulKadaRuinsDPaletteFade8Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFade9Steps, sizeof(g_saulKadaRuinsDPaletteFade9Steps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDPaletteFades, sizeof(g_saulKadaRuinsDPaletteFades)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDSmallTypes, sizeof(g_saulKadaRuinsDSmallTypes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDSpawnGroup0, sizeof(g_saulKadaRuinsDSpawnGroup0)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDSpawnGroups, sizeof(g_saulKadaRuinsDSpawnGroups)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDSpawnTriggers, sizeof(g_saulKadaRuinsDSpawnTriggers)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDStageAreaUpdates, sizeof(g_saulKadaRuinsDStageAreaUpdates)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDStalactiteSubtypes, sizeof(g_saulKadaRuinsDStalactiteSubtypes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDUnitTypes, sizeof(g_saulKadaRuinsDUnitTypes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDVoiceClips, sizeof(g_saulKadaRuinsDVoiceClips)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDVoiceClipsHigh, sizeof(g_saulKadaRuinsDVoiceClipsHigh)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDWojigaironSubtypes, sizeof(g_saulKadaRuinsDWojigaironSubtypes)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsEvent2DWojigairon, sizeof(g_saulKadaRuinsEvent2DWojigairon)},
    {0},
};
