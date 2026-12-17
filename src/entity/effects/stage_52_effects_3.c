#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "random.h"
#include "effect_sprite.h"
#include "stage_52_effects.h"
#include "units.h"
#include "entity_allocators.h"

/* 0x800EE2A0 */
void Stage52Unit_DrawTrailingRibbon(Unit *self)
{
    int fade;
    int i;
    int red, green, blue;
    EffectSprite *packet;
    uint32_t uv;
    TrailingRibbonWork *work = &g_trailingRibbonWork;
    Unit *unit;
    TrailingRibbonUnitData *data = TRAILING_RIBBON_UNIT_DATA(self);
    switch (self->state) {
        case 0:
            switch (self->step) {
                case 0:
                    ZeroWordRange(data, &self->data.words[3]);
                    self->phase = 0;
                    for (i = 0; i < 8; i++) {
                        data->heights[i] = self->position.y;
                    }
                    self->step++;
                    break;
            }
            fade = self->phase;
            if (self->phase == 63) {
                ENTITY_SET_STATE(self, 1);
            }
            break;
        case 1:
            if (self->step == 0) {
                self->step++;
                self->phase = 0;
            }
            fade = -1;
            if (self->subPhase == 1) {
                ENTITY_SET_STATE(self, 2);
            }
            break;
        default:
            if (self->step == 0) {
                self->step++;
                self->phase = 0;
            }
            fade = (32 - self->phase) * 2;
            if (self->phase == 32) {
                RemoveUnit(self);
                return;
            }
            break;
    }
    for (i = 7; i > 0; i--) {
        data->heights[i] = data->heights[i - 1];
    }
    data->heights[0] = (rcossin_tbl[((self->spawn.spawnSettings << 4) & 0xfff) * 2] >> 10) + self->position.y;
    if ((self->spawn.spawnSettings & 3) == 0 && (signed char)self->spawn.settings.spawnSetting4 > 0) {
        self->position.y++;
        self->spawn.settings.spawnSetting4--;
    }
    work->colors[0].channels.r = (rcossin_tbl[((self->spawn.spawnSettings << 4) & 0xfff) * 2] >> 7) + 80;
    work->colors[0].channels.g = ((rcossin_tbl + 1)[((self->spawn.spawnSettings << 5) & 0xfff) * 2] >> 7) + 80;
    work->colors[0].channels.b = 80 - (rcossin_tbl[((self->spawn.spawnSettings << 6) & 0xfff) * 2] >> 7);
    work->colors[0].channels.code = 0;
    if (fade != -1) {
        red = work->colors[0].channels.r;
        green = work->colors[0].channels.g;
        work->colors[0].channels.r = red * fade >> 6;
        blue = work->colors[0].channels.b;
        work->colors[0].channels.g = green * fade >> 6;
        work->colors[0].channels.b = blue * fade >> 6;
    }
    for (i = 1; i < 8; i++) {
        int gradient = 64 - (i << 3);
        (work->colors + i)->channels.r = work->colors[0].channels.r * gradient >> 6;
        (work->colors + i)->channels.g = work->colors[0].channels.g * gradient >> 6;
        (work->colors + i)->channels.b = work->colors[0].channels.b * gradient >> 6;
        (work->colors + i)->channels.code = 0;
    }
    packet = (EffectSprite *)g_nextEffectPacket;
    work->point.pad = 0;
    i = 0;
    do {
        work->point.x = self->position.x << g_mapScaleShift;
        work->point.y = data->heights[i] << g_mapScaleShift;
        work->point.z = self->position.z << g_mapScaleShift;
        uv = (((i + 1) << 8) >> 6) | ((((i + self->spawn.spawnSettings) << 8) & 0xfff) << 16);
        packet->colorCode = (work->colors + i)->value | 0x2e000000;
        packet->xy = *(uint32_t *)&work->point;
        packet->z = *(uint32_t *)&work->point.z;
        packet->sizeAngle = uv;
        packet->uv0Clut = 0x7d502020;
        packet->uv1Tpage = 0x2f203f;
        packet->uv2 = 0x3f20;
        packet->uv3 = 0x3f3f;
        packet->x3y3 = 0;
        packet++;
        i++;
    } while (i < 8);
    g_nextEffectPacket = (uint32_t *)packet;
    if (self->state == 1) {
        if ((NEXT_RANDOM2() & 7) == 0) {
            unit = CreateStageUnit();
            if (unit != 0) {
                unit->flags = 3;
                unit->type = 0x21;
                unit->variant = 5;
                unit->spawnFlags |= 2;
                unit->position.x = self->position.x;
                unit->position.y = data->heights[0];
                unit->position.z = self->position.z;
                unit->spawn.spawnSettings = work->colors[0].value;
            }
        }
    }
    self->spawn.spawnSettings++;
    self->phase++;
}

/* 0x800EE750 */
void Stage52Unit_DrawDriftingSprite(Unit *self)
{
    ScatterUnitData *data = SCATTER_UNIT_DATA(self);
    EffectSprite *packet;
    int product;
    TrailingRibbonWork *work = &g_trailingRibbonWork;
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        data->age = 0;
        data->halfWidth = 40 - (NEXT_RANDOM2() & 0xf);
        data->driftY = NEXT_RANDOM2() & 0xfff;
        data->driftZ = (NEXT_RANDOM2() & 7) + 8;
        data->driftX = (NEXT_RANDOM2() & 1) + 2;
        data->height = 32 - (NEXT_RANDOM2() & 0x3f);
        data->spinY = -((NEXT_RANDOM2() & 0xf) + 16);
        data->spinZ = 32 - (NEXT_RANDOM2() & 0x3f);
    }
    work->colors[0].value = 0;
    if (data->age < (data->halfWidth >> 1)) {
        product = (signed char)self->spawn.settings.spawnSetting * data->age;
        work->colors[0].channels.r = product / (uint32_t)(data->halfWidth >> 1);
        product = (signed char)self->spawn.settings.spawnSetting2 * data->age;
        work->colors[0].channels.g = product / (uint32_t)(data->halfWidth >> 1);
        product = (signed char)self->spawn.settings.spawnSetting3 * data->age;
        work->colors[0].channels.b = product / (uint32_t)(data->halfWidth >> 1);
    } else {
        product = (signed char)self->spawn.settings.spawnSetting * (data->halfWidth - data->age);
        work->colors[0].channels.r = product / (uint32_t)(data->halfWidth >> 1);
        product = (signed char)self->spawn.settings.spawnSetting2 * (data->halfWidth - data->age);
        work->colors[0].channels.g = product / (uint32_t)(data->halfWidth >> 1);
        product = (signed char)self->spawn.settings.spawnSetting3 * (data->halfWidth - data->age);
        work->colors[0].channels.b = product / (uint32_t)(data->halfWidth >> 1);
    }
    packet = (EffectSprite *)g_nextEffectPacket;
    work->point.x = self->position.x << g_mapScaleShift;
    work->point.y = self->position.y << g_mapScaleShift;
    work->point.z = self->position.z << g_mapScaleShift;
    work->point.pad = 0;
    packet->colorCode = work->colors[0].value | 0x2e000000;
    packet->z = *(uint32_t *)&work->point.z;
    packet->xy = *(uint32_t *)&work->point.x;
    packet->uv0Clut = 0x7c502020;
    packet->uv1Tpage = 0x2f203f;
    packet->uv2 = 0x3f20;
    packet->uv3 = 0x3f3f;
    packet->sizeAngle = data->driftX;
    packet->x3y3 = 0;
    packet++;
    g_nextEffectPacket = (uint32_t *)packet;
    if (++data->age == data->halfWidth) {
        RemoveUnit(self);
        return;
    }
    MoveShortPositionAtHeading(&self->position.x, data->driftY, data->height, data->spinY, data->spinZ);
    data->driftY += data->driftZ;
}
