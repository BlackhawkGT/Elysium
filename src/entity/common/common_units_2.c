#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "controller.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_window.h"
#include "packet_tags.h"
#include "palette_fade.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "blade_arm_wall_flash.h"
#include "wrapped_weapon_updates.h"
#include "effect_functions.h"
#include "sound_names.h"
void AddShiningLaserBeamSprite();


/* 0x8010A6FC */
void ShiningLaserBeam_ChargeUp(Unit *unit, ShiningLaserWork *shotData)
{
    if (*(uint16_t *)&g_weaponFireStatus & PLAYER_FIRING_SPECIAL) {
        DrawShiningLaserBeam(unit, shotData);
        ++shotData->age;
        if (shotData->age == 8) {
            shotData->age = 16;
            shotData->soundTimer = 6;
            shotData->firing = 1;
            AddShiningLaserBeamSprite(unit, shotData);
            PlaySoundAtPlayer(SOUND_SHINING_LASER_BEAM);
            ++unit->state;
            return;
        }
    } else {
        shotData->age = 0;
        RemoveUnit(unit);
    }
}

#define VRAM_STAGING_BUFFER_BYTES 8192

/* 0x800D8BFC */
void PaletteFade_Finish(Unit *unit, PaletteFade *request)
{
    uint32_t *from, *to;
    int count;
    if (unit->variant == 1) {
        from = (uint32_t *)(g_vramStagingRows + request->dst * 32);
        to = (uint32_t *)((uintptr_t)g_vramStagingRows + VRAM_STAGING_BUFFER_BYTES + request->dst * 32);
        count = request->mode & 6;
        switch (count) {
            case 0:
                count = 8;
                break;
            case 2:
                count = 64;
                break;
            case 4:
                count = 128;
                break;
            default:
                count = 8;
                break;
        }
        do {
            uint32_t value = *from;
            *to = value;
            ++from;
            ++to;
        } while (--count);
    }
    RemoveUnit(unit);
}

/* 0x800D8CA0 */
uint32_t LerpPackedColor(uint32_t fromColor, uint32_t toColor, uint32_t t)
{
    uint32_t red;
    uint32_t green;
    uint32_t blue;
    int difference;
    uint32_t high;

    red = EXPAND_TO_8_BITS(fromColor >> 18, fromColor >> 13);
    difference = red - EXPAND_TO_8_BITS(toColor >> 18, toColor >> 13);
    red -= (difference * t + 0x800) >> 12;
    green = EXPAND_TO_8_BITS(fromColor >> 23, fromColor >> 18);
    difference = green - EXPAND_TO_8_BITS(toColor >> 23, toColor >> 18);
    green -= (difference * t + 0x800) >> 12;
    blue = EXPAND_TO_8_BITS(fromColor >> 28, fromColor >> 23);
    difference = blue - EXPAND_TO_8_BITS(toColor >> 28, toColor >> 23);
    blue -= (difference * t + 0x800) >> 12;
    high = (blue & 0xf8) << 23;
    high |= (green & 0xf8) << 18;
    high |= (red & 0xf8) << 13;
    red = EXPAND_TO_8_BITS((uint16_t)fromColor >> 2, (uint16_t)fromColor << 3);
    difference = red - EXPAND_TO_8_BITS((uint16_t)toColor >> 2, (uint16_t)toColor << 3);
    red -= (difference * t + 0x800) >> 12;
    green = EXPAND_TO_8_BITS((uint16_t)fromColor >> 7, (uint16_t)fromColor >> 2);
    difference = green - EXPAND_TO_8_BITS((uint16_t)toColor >> 7, (uint16_t)toColor >> 2);
    green -= (difference * t + 0x800) >> 12;
    blue = EXPAND_TO_8_BITS((uint16_t)fromColor >> 12, (uint16_t)fromColor >> 7);
    difference = blue - EXPAND_TO_8_BITS((uint16_t)toColor >> 12, (uint16_t)toColor >> 7);
    blue -= (difference * t + 0x800) >> 12;
    return high | ((fromColor | toColor) & 0x80008000 | (blue & 0xf8) << 7 | (green & 0xf8) << 2 | (red & 0xf8) >> 3);
}

/* 0x8010BE40 */
void BuildBladeArmWallFlashColors(uint32_t *out, uint32_t level)
{
    uint32_t scaled;
    uint32_t value;
    if (level > 7) {
        level = 7;
    }
    out[0] = level << 5;
    scaled = (level << 13) - out[0];
    value = scaled >> 8;
    out[1] = scaled >> 9 | value << 8 | (value & 0xfe) << 15;
    value = scaled >> 8;
    out[0] = scaled >> 10 | (value & 0xff) << 8 | (value & 0xfc) << 14;
}
