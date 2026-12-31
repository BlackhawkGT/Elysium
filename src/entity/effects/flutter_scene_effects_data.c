#include "collision_shape.h"
#include "drill_bon_bomb_tether.h"
#include "effect_sprite.h"
#include "entity_helpers.h"
#include "flares_and_glows.h"
#include "flutter_scene_effect_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "units.h"

/* 0x800F078C */
uint8_t g_arcAndSpawnKeyframeSettings[8] = {
    47, 0, 210, 124, 1, 0, 0, 0,
};

/* 0x800F0870 */
SpriteKeyframe g_arcUntilCollisionKeyframes[3][16] = {
    {
        { 0x2C808080, 0, 0, 15, 15, 4, 0, 0, 0 },
        { 0x2C808080, 16, 0, 31, 15, 4, 0, 0, 0 },
        { 0x2C808080, 32, 0, 47, 15, 4, 0, 0, 0 },
        { 0x2C808080, 48, 0, 63, 15, 4, 0, 0, 0 },
        { 0x2C808080, 0, 16, 15, 31, 4, 0, 0, 0 },
        { 0x2C808080, 48, 0, 63, 15, 4, 0, 0, 0 },
        { 0x2C808080, 32, 0, 47, 15, 4, 0, 0, 0 },
        { 0x2C808080, 16, 0, 31, 15, 4, 128, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    },
    {
        { 0x2C808080, 16, 16, 31, 31, 4, 0, 0, 0 },
        { 0x2C808080, 32, 16, 47, 31, 4, 0, 0, 0 },
        { 0x2C808080, 48, 16, 63, 31, 4, 0, 0, 0 },
        { 0x2C808080, 0, 32, 15, 47, 4, 0, 0, 0 },
        { 0x2C808080, 48, 16, 63, 31, 4, 0, 0, 0 },
        { 0x2C808080, 32, 16, 47, 31, 4, 128, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    },
    {
        { 0x2C808080, 16, 32, 31, 47, 6, 0, 0, 0 },
        { 0x2C808080, 32, 32, 47, 47, 6, 0, 0, 0 },
        { 0x2C808080, 48, 32, 63, 47, 6, 0, 0, 0 },
        { 0x2C808080, 0, 48, 15, 63, 6, 0, 0, 0 },
        { 0x2C808080, 16, 48, 31, 63, 6, 0, 0, 0 },
        { 0x2C808080, 32, 48, 47, 63, 6, 0, 0, 0 },
        { 0x2C808080, 48, 48, 63, 63, 6, 128, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    },
};

/* 0x800F0B84 */
CollisionShape g_arcAndSpawnCollisionShape[2] = {
    { -32, 32, -32, 32, -32, 32 },
    { -48, 48, -48, 48, -48, 48 },
};

/* 0x800F0B9C */
CollisionShape g_arcAndBounceCollisionShape = { -24, 24, -24, 24, -24, 24 };

/* 0x800F0858 */
uint8_t g_arcUntilCollisionKeyframeSettings[24] = {
    44, 0, 192, 61, 0, 0, 0, 0, 44, 0, 192, 61, 0, 0, 0, 0, 44, 0, 192, 61, 0, 0, 0, 0,
};

/* 0x800F0774 */
uint16_t g_flutterTintStartValues[6] = {
    32, 64, 96, 48, 36, 0,
};

/* 0x800F0794 */
SpriteKeyframe g_arcAndSpawnKeyframes[1][16] = {
    {
        { 0x2C808080, 0, 64, 31, 95, 4, 0, 4, 19 },
        { 0x2C707070, 32, 64, 63, 95, 2, 0, 4, 19 },
        { 0x2C606060, 64, 64, 95, 95, 2, 0, 4, 19 },
        { 0x2C505050, 96, 64, 127, 95, 2, 0, 4, 19 },
        { 0x2C404040, 128, 64, 159, 95, 2, 0, 4, 19 },
        { 0x2C303030, 160, 64, 191, 95, 2, 0, 4, 19 },
        { 0x2C202020, 192, 64, 223, 95, 2, 0, 4, 19 },
        { 0x2C101010, 224, 64, 255, 95, 2, 255, 4, 19 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    },
};

/* 0x800F0854 */
uint16_t g_arcAndSpawnStartValues[2] = {
    96,
    0,
};

void FlutterSceneEffects_FlickerOrangeTint(Unit *self);
void FlutterSceneEffects_StartRisingSprite(Unit *self);
void FlutterSceneEffects_StartArcAndSpawn(Unit *self);
void ArcAndSpawnUnitOnImpact(Unit *self);
void FlutterSceneEffects_StartWhiteFlash(Unit *self);
void FlutterSceneEffects_StartArcUntilCollision(Unit *self);
void ArcUntilMapCollision(Unit *self);
void LeaveFlutterSceneEffectsTrailEveryOtherFrame(Unit *self);

/* 0x800F031C */
UnitFunc g_flutterSceneEffectOrangeTintStates[] = {
    FlutterSceneEffects_StartOrangeTint,
    FlutterSceneEffects_FlickerOrangeTint,
    DespawnUnit,
};

/* 0x800F0328 */
UnitFunc g_flutterSceneEffectRisingSpriteStates[] = {
    FlutterSceneEffects_StartRisingSprite,
    FlutterSceneEffects_RiseAndAnimate,
    DespawnUnit,
};

/* 0x800F0334 */
UnitFunc g_flutterSceneEffectArcAndSpawnStates[] = {
    FlutterSceneEffects_StartArcAndSpawn,
    ArcAndSpawnUnitOnImpact,
    DespawnUnit,
};

/* 0x800F0340 */
UnitFunc g_flutterSceneEffectWhiteFlashStates[] = {
    FlutterSceneEffects_StartWhiteFlash,
    FlutterSceneEffects_FadeWhiteFlash,
    DespawnUnit,
};

/* 0x800F034C */
UnitFunc g_flutterSceneEffectArcUntilCollisionStates[] = {
    FlutterSceneEffects_StartArcUntilCollision,
    ArcUntilMapCollision,
    DespawnUnit,
};

/* 0x800F0364 */
UnitFunc g_flutterSceneEffectTrailStates[] = {
    FlutterSceneEffects_StartTrail,
    LeaveFlutterSceneEffectsTrailEveryOtherFrame,
    DespawnUnit,
};
