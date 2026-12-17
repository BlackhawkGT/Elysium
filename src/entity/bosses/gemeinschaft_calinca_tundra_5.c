#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gemeinschaft_janfoden.h"
#include "models_misc.h"
#include "player_struct.h"
#include "world_units.h"
#include "flag_names.h"
#include "audio_functions.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "sound_names.h"

/* 0x800EFB04 */
void Gemeinschaft_CalincaTundra_TakeHit(Actor *self)
{
    uint16_t savedLife;
    HitRecord *hits;
    HitRecord *hit;
    PartPosition *part;
    Model *model;
    short thirdOfLife;
    signed char i;
    int result;
    int died;
    GemeinschaftData *data = GEMEINSCHAFT_DATA(self);
    died = 0;
    hits = data->parts->hits;
    thirdOfLife = *(short *)&self->maxLife / 3;
    if ((data->statusData.status & GEMEINSCHAFT_BELOW_TWO_THIRDS_LIFE) == 0) {
        if ((hits[0].flags & HIT_FROM_PLAYER) != 0) {
            self->tint = 0;
            part = GetModelPartPosition(self, 0);
            part->blend = 0x7fff;
            AddEntityLife(self, -(int)(hits[0].flags & HIT_DAMAGE));
            if ((int)self->life < thirdOfLife * 2) {
                data->statusData.status |= GEMEINSCHAFT_BELOW_TWO_THIRDS_LIFE;
                SetGameFlag(0x582);
                self->step++;
                data->statusData.status |= GEMEINSCHAFT_AIMING;
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 3;
                    model->subtype = 0;
                    model->variant = 0x15;
                    model->statsRow = 0;
                    model->position.components.x.value = 0x510000;
                    model->position.components.y.value = -0x2620000;
                    model->position.components.z.value = 0x4000000;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 0;
                    FLYING_SMOKE_DATA(model)->owner = (EntityBody *)self;
                }
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 3;
                    model->subtype = 0;
                    model->variant = 0x14;
                    model->statsRow = 0;
                    model->position.components.x.value = -WORLD_UNITS(104);
                    model->position.components.y.value = -0x2620000;
                    model->position.components.z.value = 0x4000000;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 0;
                    FLYING_SMOKE_DATA(model)->owner = (EntityBody *)self;
                }
                PlaySoundPanned(0x282, 0, 0);
            }
        } else {
            if ((hits[1].flags & HIT_FROM_PLAYER) != 0) {
                self->tint = 0;
                part = GetModelPartPosition(self, 0);
                part->blend = 0x7fff;
                AddEntityLife(self, -(int)(hits[1].flags & HIT_DAMAGE));
                if ((int)self->life < thirdOfLife * 2) {
                    data->statusData.status |= GEMEINSCHAFT_BELOW_TWO_THIRDS_LIFE;
                    SetGameFlag(0x582);
                    self->step++;
                    data->statusData.status |= GEMEINSCHAFT_AIMING;
                    model = CreateStageModel();
                    if (model != 0) {
                        model->flags = 1;
                        model->type = 3;
                        model->subtype = 0;
                        model->variant = 0x15;
                        model->statsRow = 0;
                        model->position.components.x.value = 0x510000;
                        model->position.components.y.value = -0x2620000;
                        model->position.components.z.value = 0x4000000;
                        model->spawn.settings.spawnSetting = 0;
                        model->spawn.settings.spawnSetting2 = 0;
                        model->spawn.values.spawnValue2 = 0;
                        FLYING_SMOKE_DATA(model)->owner = (EntityBody *)self;
                    }
                    model = CreateStageModel();
                    if (model != 0) {
                        model->flags = 1;
                        model->type = 3;
                        model->subtype = 0;
                        model->variant = 0x14;
                        model->statsRow = 0;
                        model->position.components.x.value = -WORLD_UNITS(104);
                        model->position.components.y.value = -0x2620000;
                        model->position.components.z.value = 0x4000000;
                        model->spawn.settings.spawnSetting = 0;
                        model->spawn.settings.spawnSetting2 = 0;
                        model->spawn.values.spawnValue2 = 0;
                        FLYING_SMOKE_DATA(model)->owner = (EntityBody *)self;
                    }
                    PlaySoundPanned(0x284, 0, 0);
                }
            }
        }
        if ((data->statusData.status & GEMEINSCHAFT_BELOW_TWO_THIRDS_LIFE) == 0) {
            return;
        }
    }
    if ((hits[2].flags & HIT_FROM_PLAYER) != 0) {
        savedLife = *(uint16_t *)&self->life;
        self->life = data->savedShape;
        self->tint = 0;
        part = GetModelPartPosition(self, 1);
        part->blend = 0x7fff;
        result = AddEntityLife(self, -(int)(hits[2].flags & HIT_DAMAGE));
        if (result != 0) {
            data->savedShape = g_entityStats[self->type]->stunDamage;
            if ((data->statusData.status & GEMEINSCHAFT_CHARGING_SHOT) != 0) {
                data->statusData.status |= GEMEINSCHAFT_CHARGE_BROKEN;
            }
        } else {
            data->savedShape = *(uint16_t *)&self->life;
        }
        self->life = savedLife;
    }
    if (data->hitTimer != 0) {
        data->hitTimer--;
    }
    for (i = 4; i < 10; i++) {
        hit = hits;
        hit += i;
        if ((hit->flags & HIT_FROM_PLAYER) != 0) {
            if (data->hitTimer == 0) {
                AddEntityLife(self, -(int)(hit->flags & HIT_DAMAGE));
                data->hitTimer = 4;
            }
            if (self->life < thirdOfLife) {
                self->step = 4;
                self->animation = 1;
                SetGameFlag(0x582);
                SetGameFlag(0x586);
                data->statusData.status |= GEMEINSCHAFT_CHARGE_BROKEN | GEMEINSCHAFT_BELOW_THIRD_LIFE;
                PlaySoundPanned(0x282, 0, 0);
            } else {
                self->tint = 0;
                part = GetModelPartPosition(self, 2);
                part->blend = 0x7fff;
            }
        }
    }
    if (0 < self->animation) {
        if (data->hitSoundTimer != 0) {
            data->hitSoundTimer--;
        }
        result = IsGameFlagSet(FLAG_GEMEINSCHAFT_DEFEATED);
        if ((result == 0) && ((hits[0].flags & HIT_FROM_PLAYER) != 0)) {
            self->tint = 0;
            part = GetModelPartPosition(self, 8);
            part->blend = 0x7fff;
            if (data->hitTimer == 0) {
                died = AddEntityLife(self, -(int)(hits[0].flags & HIT_DAMAGE));
                data->hitTimer = 4;
            }
            if (data->hitSoundTimer == 0) {
                PlaySoundPanned(SOUND_GEMEINSCHAFT_HURT, 0, 0);
                data->hitSoundTimer = 120;
            }
            if (died != 0) {
                self->step = 5;
                self->phase = 0;
                SetGameFlag(0x582);
                SetGameFlag(FLAG_GEMEINSCHAFT_DEFEATED);
                PlaySoundPanned(SOUND_GEMEINSCHAFT_HURT, 0, 0);
            }
        }
    }
}
