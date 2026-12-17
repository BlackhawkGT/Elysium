#include "callbacks_entity.h"
#include "controller.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "message_window.h"
#include "random.h"
#include "runtime_effect_tables.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "sound_names.h"

/* 0x800D7DAC */
void InitAnimatedSpriteUnit(Unit *self)
{
    int sound;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    ANIMATED_SPRITE_UNIT_DATA(self)->frames = ANIMATED_SPRITE_UNIT_DATA(self)->frame =
        g_animatedSpriteAnimations[self->variant];
    self->spawn.settings.spawnSetting3 = ANIMATED_SPRITE_UNIT_DATA(self)->frame->frames;
    self->spawn.settings.spawnSetting4 = 0;
    sound = g_spriteTextureInfos[self->variant].sound;
    if (sound >= 0) {
        PlaySoundAtShortPosition(sound, &self->position.x);
    }
    self->state++;
}

/* 0x800D8010 */
void InitColorBurstUnit(Unit *self, uint8_t *data)
{
    uint32_t color;
    uint32_t seed;
    uint32_t nextSeed;
    uint32_t i;
    int variant;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    color = g_colorBurstColors[self->spawn.settings.spawnSetting3 >> 1];
    variant = self->variant;
    i = color;
    self->phase = (char)(i >> 8);
    self->step = (char)i;
    self->subPhase = (char)(i >> 16);
    if (variant == 0) {
        i = 0;
        do {
            /* Combines low bits from two consecutive random seeds. */
            seed = NEXT_RANDOM_SEED2(g_randomSeed);
            nextSeed = NEXT_RANDOM_SEED2(seed);
            g_randomSeed = nextSeed;
            data[i] = (seed & 0x3f) | ((nextSeed & 3) << 6);
            i++;
        } while (i < 16);
        PlaySoundAtShortPosition(SOUND_ENERGY_BURST, &self->position.x);
        self->spawn.settings.spawnSetting4 = 6;
        self->state = 1;
        return;
    }
    self->spawn.settings.spawnSetting4 = 6;
    self->state = 2;
}

/* 0x800DD41C */
uint32_t g_colorBurstColors[4] = { 0x006060FF, 0x0060FF60, 0x0040C0C0, 0x00FF6060 };
