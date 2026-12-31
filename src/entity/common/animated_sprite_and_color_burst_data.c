#include "blade_arm_wall_flash.h"
#include "common_entity_dispatchers.h"
#include "drill_bon_bomb_tether.h"
#include "dust_puff_work.h"
#include "entity_pool_updates.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "palette_fade.h"
#include "parachute_cord.h"
#include "rising_puff_sprites.h"
#include "runtime_effect_tables.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "state_tables.h"

void InitAnimatedSpriteUnit(Unit *self);
void PlaySpriteFrameAnimation(Unit *unit);

/* 0x800DD414 in COMMON/GAME.BIN */
UnitFunc g_spriteUnitStates[] = {
    InitAnimatedSpriteUnit,
    PlaySpriteFrameAnimation,
};

void InitColorBurstUnit(Unit *self, uint8_t *data);
void DrawWorldTriangleUntilExpired(Unit *self, uint8_t *rays);
void DrawFadingSpriteUntilExpired(Unit *self, uint8_t *data);

/* 0x800DD42C in COMMON/GAME.BIN */
void (*g_colorBurstUnitStates[])(Unit *self, uint8_t *data) = {
    InitColorBurstUnit,
    DrawWorldTriangleUntilExpired,
    DrawFadingSpriteUntilExpired,
};

/* 0x80100F44 in DAT/ST27T.BIN */
UnitFunc g_saulKadaRuinsBAnimatedSpriteUnitStates[] = {
    StartRisingPuffsWhenVisible,
    DrawRisingPuffSprites,
    DespawnUnit,
};

/* Frames of the animated sprite variants. Variants 0, 2, 3 and 4 share the first list. */
extern SpriteKeyframe g_animatedSprite0Frames[8];
extern SpriteKeyframe g_animatedSprite1Frames[8];
extern SpriteKeyframe g_animatedSprite5Frames[4];
extern SpriteKeyframe g_animatedSprite6Frames[4];
extern SpriteKeyframe g_animatedSprite7Frames[4];
extern SpriteKeyframe g_animatedSprite8Frames[4];
extern SpriteKeyframe g_animatedSprite9Frames[6];

/* 0x800DD3EC - frame list of each animated sprite variant */
SpriteKeyframe *g_animatedSpriteAnimations[10] = {
    g_animatedSprite0Frames, g_animatedSprite1Frames, g_animatedSprite0Frames, g_animatedSprite0Frames,
    g_animatedSprite0Frames, g_animatedSprite5Frames, g_animatedSprite6Frames, g_animatedSprite7Frames,
    g_animatedSprite8Frames, g_animatedSprite9Frames,
};

/* 0x800DD1D4 */
AnimatedSpriteVariant g_spriteTextureInfos[10] = {
    { 0x2E, 0x7C10, 1, SOUND_SMALL_EXPLOSION },
    { 0x2F, 0x7C13, 1, SOUND_ENERGY_BURST },
    { 0xE, 0x7D12, 0, -1 },
    { 0x2E, 0x7C93, 1, -1 },
    { 0x4E, 0x7C93, 1, -1 },
    { 0x2F, 0x7C93, 1, -1 },
    { 0xF, 0x7CD3, 1, -1 },
    { 0x6F, 0x7D12, 1, -1 },
    { 0x2E, 0x7C93, 1, -1 },
    { 0x2F, 0x7C91, 1, 0x10f },
};

/* 0x800DD224 */
SpriteKeyframe g_animatedSprite0Frames[8] = {
    { 0x2C808080, 0, 0, 47, 47, 1, 0, 0, 0 },    { 0x2C808080, 48, 0, 95, 47, 1, 0, 0, 0 },
    { 0x2C808080, 96, 0, 143, 47, 1, 0, 0, 0 },  { 0x2C808080, 144, 0, 191, 47, 1, 0, 0, 0 },
    { 0x2C808080, 0, 48, 47, 95, 1, 0, 0, 0 },   { 0x2C808080, 48, 48, 95, 95, 1, 0, 0, 0 },
    { 0x2C808080, 96, 48, 143, 95, 1, 0, 0, 0 }, { 0x2C808080, 144, 48, 191, 95, 1, 255, 0, 0 },
};

/* 0x800DD284 */
SpriteKeyframe g_animatedSprite1Frames[8] = {
    { 0x2C808080, 96, 32, 127, 63, 1, 0, 0, 0 },  { 0x2C808080, 128, 32, 159, 63, 1, 0, 0, 0 },
    { 0x2C808080, 160, 32, 191, 63, 1, 0, 0, 0 }, { 0x2C808080, 192, 32, 223, 63, 1, 255, 0, 0 },
    { 0x2C808080, 0, 64, 31, 95, 1, 0, 0, 0 },    { 0x2C808080, 32, 64, 63, 95, 1, 0, 0, 0 },
    { 0x2C808080, 64, 64, 95, 95, 1, 0, 0, 0 },   { 0x2C808080, 96, 64, 127, 95, 1, 255, 0, 0 },
};

/* 0x800DD2E4 */
SpriteKeyframe g_animatedSprite5Frames[4] = {
    { 0x2C808080, 0, 160, 31, 191, 1, 0, 0, 0 },
    { 0x2C808080, 32, 160, 63, 191, 1, 0, 0, 0 },
    { 0x2C808080, 64, 160, 95, 191, 1, 0, 0, 0 },
    { 0x2C808080, 96, 160, 127, 191, 1, 255, 0, 0 },
};

/* 0x800DD314 */
SpriteKeyframe g_animatedSprite6Frames[4] = {
    { 0x2C808080, 0, 224, 31, 255, 1, 0, 0, 0 },
    { 0x2C808080, 32, 224, 63, 255, 1, 0, 0, 0 },
    { 0x2C808080, 64, 224, 95, 255, 1, 0, 0, 0 },
    { 0x2C808080, 96, 224, 127, 255, 1, 255, 0, 0 },
};

/* 0x800DD344 */
SpriteKeyframe g_animatedSprite7Frames[4] = {
    { 0x2C808080, 192, 128, 223, 159, 1, 0, 0, 0 },
    { 0x2C606060, 192, 128, 223, 159, 1, 0, 32, 0 },
    { 0x2C404040, 192, 128, 223, 159, 1, 0, 64, 0 },
    { 0x2C202020, 192, 128, 223, 159, 1, 255, 96, 0 },
};

/* 0x800DD374 */
SpriteKeyframe g_animatedSprite8Frames[4] = {
    { 0x2C808080, 96, 0, 143, 47, 1, 0, 0, 0 },
    { 0x2C808080, 144, 0, 191, 47, 1, 0, 0, 0 },
    { 0x2C808080, 0, 48, 47, 95, 1, 0, 0, 0 },
    { 0x2C808080, 96, 48, 143, 95, 1, 255, 0, 0 },
};

/* 0x800DD3A4 */
SpriteKeyframe g_animatedSprite9Frames[6] = {
    { 0x2C503C28, 0, 0, 31, 31, 0, 0, 0, 0 },     { 0x2C503C28, 32, 0, 63, 31, 0, 0, 8, 0 },
    { 0x2C503C28, 64, 0, 95, 31, 0, 0, 16, 0 },   { 0x2C503C28, 96, 0, 127, 31, 0, 0, 24, 0 },
    { 0x2C503C28, 128, 0, 159, 31, 0, 0, 32, 0 }, { 0x2C503C28, 160, 0, 191, 31, 0, 255, 40, 0 },
};

/* 0x80100F50 */
uint8_t g_risingPuffStartTimers[4] = {
    0,
    11,
    18,
    7,
};

/* 0x80100F54 */
signed char g_risingPuffStartHeights[4] = {
    0,
    58,
    90,
    38,
};

/* 0x80100F58 */
uint8_t g_risingPuffStartFramesLeft[4] = {
    64,
    53,
    46,
    57,
};

/* 0x80100F5C */
uint8_t g_risingPuffTextureU[8] = {
    0, 48, 96, 144, 0, 48, 96, 144,
};
