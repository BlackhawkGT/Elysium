#include "actor_state_dispatch.h"
#include "angles.h"
#include "boss_functions.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hangekal.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "palette_fade.h"
#include "player.h"
#include "palette_fade.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "rimblemenji.h"
#include "rimblemenji_tables.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "sukaritt.h"
#include "weapon_functions.h"
#include "weapon_records.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"

/* 0x800F7204 */
void CenterRimblemenji(Actor *self)
{
    short coordinate;
    coordinate = self->position.components.x.parts.units;
    if (coordinate > 2) {
        self->position.components.x.parts.units = coordinate - 2;
    } else {
        if (coordinate < -2) {
            self->position.components.x.parts.units = coordinate + 2;
        } else {
            self->position.components.x.parts.units = 0;
        }
    }
    coordinate = self->position.components.z.parts.units;
    if (2 < coordinate) {
        self->position.components.z.parts.units = coordinate - 2;
        return;
    }
    if (coordinate < -2) {
        self->position.components.z.parts.units = coordinate + 2;
        return;
    }
    self->position.components.z.parts.units = 0;
}

/* 0x800F79A0 */
void Rimblemenji_FireExplosivePod(Actor *self)
{
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    short heading;
    RimblemenjiExtra *extra;
    SceneObject *shot;
    extra = data->extra;
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 0xd;
        shot->variant = 0;
        shot->spawnFlags |= 2;
        shot->position.components.x.value = self->position.components.x.value;
        shot->position.components.y.value =
            (uint32_t)self->position.components.y.value - ((uint32_t)extra->bodyHeight << 16);
        shot->position.components.z.value = self->position.components.z.value;
        shot->rotation.pitch = 0;
        heading = data->playerHeadingData.heading.playerHeading +
                  g_rimblemenjiSprayAngles[(uint16_t)extra->edgeAttackFrames & 0xf];
        shot->rotation.roll = 0;
        shot->velocity.x = 0;
        shot->velocity.y = 0;
        shot->velocity.z = -1024;
        shot->acceleration.x = 0;
        shot->acceleration.y = 0;
        shot->acceleration.z = 0;
        shot->spawn.spawnSettings = 1;
        shot->rotation.heading = heading;
    }
}

/* 0x800F7828 */
void Rimblemenji_SpawnEffectNearby(Actor *self, int spreadShift)
{
    Unit *effect;
    uint32_t random;
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 0;
        effect->variant = 0;
        effect->spawnFlags |= 2;
        NEXT_RANDOM2();
        effect->position.x =
            self->position.components.x.parts.units - (short)(((g_randomSeed & 0xff) - 128u) << spreadShift);
        effect->position.y = self->position.components.y.parts.units - 128;
        random = NEXT_RANDOM_SEED2(g_randomSeed);
        g_randomSeed = random;
        effect->position.z =
            self->position.components.z.parts.units - (short)(((random >> 16 & 0xff) - 128u) << spreadShift);
        effect->spawn.values.spawnValue = 256;
    }
}

/* 0x800F560C */
void Rimblemenji_QuiverAndDie(Actor *self)
{
    signed char channel;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    channel = *(signed char *)&data->core->spawn.settings.spawnSetting;
    if (channel < 16) {
        data->core->spawn.settings.spawnSetting++;
    }
    channel = *(signed char *)&data->core->spawn.settings.spawnSetting2;
    if (channel < 16) {
        data->core->spawn.settings.spawnSetting2++;
    }
    channel = *(signed char *)&data->core->spawn.settings.spawnSetting3;
    if (channel < 16) {
        data->core->spawn.settings.spawnSetting3++;
    }
    if (*(signed char *)&self->spawn.settings.spawnSetting < 16) {
        self->spawn.settings.spawnSetting++;
        self->spawn.settings.spawnSetting2++;
        self->spawn.settings.spawnSetting3++;
    }
    switch (self->phase) {
        case 0:
            data->timer--;
            if (((short)data->timer < 60) && ((data->timer & 7) == 0)) {
                Rimblemenji_SpawnEffectNearby(self, 1);
            }
            if (data->timer == 0) {
                self->scale.y = 640;
                self->phase++;
            } else {
                NEXT_RANDOM2();
                self->scale.y = (g_randomSeed & 0xf0) / 8 + 624;
            }
            NEXT_RANDOM2();
            self->scale.x = (g_randomSeed & 0xf) * 2 + 504;
            NEXT_RANDOM2();
            self->scale.z = (g_randomSeed & 0xf00) / 128 + 504;
            break;
        case 1:
            if (self->statsRow == 0) {
                SetGameFlag(FLAG_CALINCA_RUINS_RIMBLEMENJI_DEFEATED);
                return;
            }
            data->timer = 120;
            data->frameCountData.frameCount = 0;
            ENTITY_START_STATE(self, 5);
            return;
            break;
    }
}

/* 0x800F5204 */
void Rimblemenji_EnterSecondForm(Actor *self)
{
    RimblemenjiExtra *extra;
    signed char channel;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    extra = data->extra;
    Rimblemenji_TurnTowardAngle(self, data->playerHeadingData.heading.playerHeading);
    if (*(signed char *)&self->spawn.settings.spawnSetting < 16) {
        self->spawn.settings.spawnSetting++;
        self->spawn.settings.spawnSetting2++;
        self->spawn.settings.spawnSetting3++;
    }
    switch (self->phase) {
        case 0:
            if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
                data->statusData.status |= RIMBLEMENJI_SECOND_FORM;
                extra->secondFormTimer = 300;
                self->phase++;
            }
            return;
        case 1:
            channel = *(signed char *)&data->core->spawn.settings.spawnSetting2;
            if (channel > 12) {
                data->core->spawn.settings.spawnSetting2--;
            } else if (channel < 12) {
                data->core->spawn.settings.spawnSetting2++;
            }
            channel = *(signed char *)&data->core->spawn.settings.spawnSetting3;
            if (channel > 12) {
                data->core->spawn.settings.spawnSetting3--;
            } else if (channel < 12) {
                data->core->spawn.settings.spawnSetting3++;
            }
            channel = *(signed char *)&data->core->spawn.settings.spawnSetting;
            if (channel < 31) {
                data->core->spawn.settings.spawnSetting++;
                return;
            }
            data->timer = 90;
            data->statusData.status &= ~RIMBLEMENJI_AIM_AT_PLAYER;
            extra->damageTaken = 0;
            self->step = 0;
            self->phase = 0;
            return;
        default:
            return;
    }
}

/* 0x800F4364 */
void Rimblemenji_SetDefeatedFlagAndRemove(Actor *self)
{
    SetGameFlag(FLAG_MOTHER_ZONE_RIMBLEMENJI_DEFEATED);
    RemoveModel(RIMBLEMENJI_DATA(self)->core);
    RemoveActor(self);
}

/* 0x800F77B0 */
void Rimblemenji_SpawnExplosion(Actor *self)
{
    Model *effect;
    effect = CreateCommonModel();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 7;
        effect->spawnFlags |= 2;
        effect->variant = 1;
        effect->position.components.x.parts.units = self->position.components.x.parts.units;
        effect->position.components.y.parts.units = self->position.components.y.parts.units;
        effect->position.components.z.parts.units = self->position.components.z.parts.units;
        effect->spawn.values.spawnValue = 256;
        effect->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800F7904 */
void Rimblemenji_CreatePaletteFade(Actor *self)
{
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    Unit *unit;
    unit = CreateStageUnit();
    data->stageUnit = unit;
    if (unit != 0) {
        unit->flags = 1;
        data->stageUnit->type = 2;
        data->stageUnit->variant = 0;
        data->stageUnit->spawnFlags = 2;
        if (self->statsRow == 0) {
            data->stageUnit->spawn.spawnSettings = 5;
        } else {
            data->stageUnit->spawn.spawnSettings = 4;
        }
        ENTITY_START_STATE(data->stageUnit, 0);
    }
}

/* 0x800F43A0 */
void Rimblemenji_FacePlayerAndChooseMove(Actor *self)
{
    uint32_t status;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    Rimblemenji_TurnTowardAngle(self, data->playerHeadingData.heading.playerHeading);
    data->timer--;
    if (data->timer == 0) {
        status = data->statusData.status;
        if ((status & (RIMBLEMENJI_LIFE_LOW | RIMBLEMENJI_SECOND_FORM)) == RIMBLEMENJI_LIFE_LOW) {
            self->step = 5;
            self->phase = 0;
            return;
        }
        if ((status & RIMBLEMENJI_THROW_NEXT) == 0) {
            self->step = 1;
            if ((data->statusData.status & RIMBLEMENJI_SECOND_FORM) == 0) {
                self->velocity.z = 256;
                return;
            }
            self->velocity.z = 416;
            return;
        }
        data->statusData.status = status & ~RIMBLEMENJI_THROW_NEXT;
        self->step = 4;
        self->phase = 0;
    }
}

/* 0x800F5E34 */
void Rimblemenji_WanderUntilHit(Actor *self)
{
    RimblemenjiExtra *extra;
    uint32_t random;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    extra = data->extra;
    Rimblemenji_TurnTowardAngle(self, extra->facingGoal);
    data->timer--;
    if (data->timer == 0) {
        data->timer = 60;
        NEXT_RANDOM2();
        if ((g_randomSeed & 1) != 0) {
            random = NEXT_RANDOM2();
            extra->facingGoal += (random & 0x7ff) - 1024;
            if (2048 <= extra->facingGoal) {
                extra->facingGoal -= 4096;
            }
            if (extra->facingGoal < -2048) {
                extra->facingGoal += 4096;
            }
        }
    }
    if ((data->statusData.status & RIMBLEMENJI_STARTLED) != 0) {
        self->step = 1;
        self->phase = 0;
    }
}

/* 0x800F5F48 */
void Rimblemenji_FleeFromPlayer(Actor *self)
{
    ShortVector *scaleX = (ShortVector *)&self->scale;
    uint8_t phase;
    RimblemenjiExtra *extra;
    int awayAngle;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    phase = self->phase;
    extra = data->extra;
    switch (self->phase) {
        case 0:
            data->timer = 45;
            data->statusData.status &= ~(RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND);
            self->spawn.settings.spawnSetting4 = 0;
            self->velocity.z = 0;
            self->scale.x = 256;
            self->scale.y = 448;
            self->scale.z = 256;
            self->phase++;
            break;
        case 1:
            Rimblemenji_TurnTowardAngle(self, data->playerHeadingData.heading.playerHeading);
            data->timer--;
            if (data->timer == 0) {
                data->statusData.status |= RIMBLEMENJI_FLEEING | RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND;
                self->velocity.z = 416;
                self->phase++;
                return;
            }
            break;
        case 2:
            awayAngle = data->playerHeadingData.heading.playerHeading + ANGLE_180;
            if (ANGLE_180 <= awayAngle) {
                awayAngle -= ANGLE_360;
            }
            Rimblemenji_TurnTowardAngle(self, (short)awayAngle);
            data->timer++;
            if ((((*(signed char *)&self->spawn.settings.spawnSetting4) == 0) && (2048 <= data->playerDistance)) &&
                (150 < data->timer)) {
                data->timer = 0;
                data->statusData.status &= ~(RIMBLEMENJI_STARTLED | RIMBLEMENJI_FLEEING);
                extra->facingGoal = extra->moveHeading;
                self->velocity.z = 128;
                self->step = 0;
                self->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800F60E4 */
void Rimblemenji_ExplodeAndFlatten(Actor *self)
{
    uint16_t scale;
    int scaleY;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    switch (self->phase) {
        case 0:
            if (*(signed char *)&self->spawn.settings.spawnSetting4 != 0) {
                break;
            }
            self->acceleration.z = -16;
            self->phase++;
            break;
        case 1:
            if ((self->spawn.settings.spawnSetting4 & 7) == 0) {
                Rimblemenji_SpawnScatteredExplosion(self);
            }
            if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
                data->statusData.status =
                    data->statusData.status & ~(RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND) | RIMBLEMENJI_FLATTENED;
                self->phase++;
            }
            break;
        case 2:
            if (self->scale.x < 512) {
                scale = (uint16_t)(self->scale.x * 0x420 >> 10);
                scaleY = self->scale.y;
                self->scale.x = scale;
                self->scale.z = scale;
                scaleY = scaleY * 0x3e0 >> 10;
                self->scale.y = scaleY;
                break;
            }
            self->phase++;
            break;
    }
    if (((data->statusData.status & RIMBLEMENJI_FLATTENED) != 0) &&
        (11 < *(signed char *)&self->spawn.settings.spawnSetting)) {
        self->spawn.settings.spawnSetting--;
        self->spawn.settings.spawnSetting2--;
        self->spawn.settings.spawnSetting3--;
    }
    if (self->velocity.z <= 0) {
        self->velocity.z = 0;
        self->acceleration.z = 0;
    }
}

/* 0x800F445C */
void Rimblemenji_ChasePlayer(Actor *self)
{
    RimblemenjiExtra *extra;
    RimblemenjiData *data = (RimblemenjiData *)&self->data;
    extra = data->extra;
    Rimblemenji_TurnTowardAngle(self, data->playerHeadingData.heading.playerHeading);
    if (600 < extra->damageTaken) {
        if ((data->statusData.status & RIMBLEMENJI_LEAP_NEXT) == 0) {
            data->statusData.status |= RIMBLEMENJI_LEAP_NEXT;
            self->step = 2;
        } else {
            RaiseAreaSignal((FindAreaSignal(0x60, 0x1f, 3)), (1));
            PlaySoundAt(SOUND_FLOOR_APPEAR, 0);
            data->statusData.status &= ~RIMBLEMENJI_LEAP_NEXT;
            self->step = 3;
        }
        self->phase = 0;
        data->statusData.status |= RIMBLEMENJI_AIM_AT_PLAYER;
        if ((data->statusData.status & (RIMBLEMENJI_LIFE_LOW | RIMBLEMENJI_SECOND_FORM)) == 0) {
            data->statusData.status |= RIMBLEMENJI_INVULNERABLE;
        }
        data->frameCountData.frameCount = 0;
        self->velocity.z = 416;
    }
    if ((data->statusData.status & (RIMBLEMENJI_LIFE_LOW | RIMBLEMENJI_SECOND_FORM)) == RIMBLEMENJI_LIFE_LOW) {
        data->timer = 1;
        self->velocity.z = 0;
        self->step = 0;
        self->phase = 0;
    }
    if ((data->statusData.status & RIMBLEMENJI_EDGE_ATTACK) != 0) {
        if ((extra->edgeAttackFrames & 3) == 0) {
            PlaySoundAt(SOUND_RIMBLEMENJI_FIRE_POD, &self->position.coordinates);
        }
        Rimblemenji_FireExplosivePod(self);
        extra->edgeAttackFrames++;
        if (64 <= extra->edgeAttackFrames) {
            extra->edgeAttackFrames = 0;
            if (((data->statusData.status & RIMBLEMENJI_SECOND_FORM) != 0) &&
                (extra->edgeAttackCount = extra->edgeAttackCount + 1, 3 <= extra->edgeAttackCount)) {
                extra->edgeAttackCount = 0;
                self->step = 6;
                self->phase = 0;
            }
            extra->edgeWaitFrames = 0;
            data->statusData.status &= ~RIMBLEMENJI_EDGE_ATTACK;
        }
    } else {
        extra->edgeAttackFrames = 0;
    }
    if ((data->statusData.status & RIMBLEMENJI_PLAYER_PAST_EDGE) == 0) {
        if ((data->statusData.status & RIMBLEMENJI_SECOND_FORM) != 0) {
            extra->secondFormTimer--;
            if (extra->secondFormTimer == 0) {
                self->step = 6;
                self->phase = 0;
            }
        }
    }
    if (self->step != 1) {
        extra->edgeAttackFrames = 0;
        extra->edgeWaitFrames = 0;
        data->statusData.status &= ~RIMBLEMENJI_EDGE_ATTACK;
    }
}

/* 0x800F4698 */
void Rimblemenji_CenterAndSpreadFlat(Actor *self)
{
    RimblemenjiExtra *extra;
    int scale;
    int scaleY;
    RimblemenjiData *data = (RimblemenjiData *)&self->data;
    extra = data->extra;
    Rimblemenji_TurnTowardAngle(self, data->playerHeadingData.heading.playerHeading);
    if (self->phase != 0) {
        CenterRimblemenji(self);
    }
    data->frameCountData.frameCount++;
    if ((self->phase <= 2) && ((data->frameCountData.frameCount & 7) == 0)) {
        if (*(signed char *)&(RIMBLEMENJI_DATA(self)->core)->spawn.settings.spawnSetting < 31) {
            (RIMBLEMENJI_DATA(self)->core)->spawn.settings.spawnSetting++;
        }
        if (12 < *(signed char *)&(RIMBLEMENJI_DATA(self)->core)->spawn.settings.spawnSetting2) {
            (RIMBLEMENJI_DATA(self)->core)->spawn.settings.spawnSetting2--;
        }
        if (12 < *(signed char *)&(RIMBLEMENJI_DATA(self)->core)->spawn.settings.spawnSetting3) {
            (RIMBLEMENJI_DATA(self)->core)->spawn.settings.spawnSetting3--;
        }
    }
    switch (self->phase) {
        case 0:
            if (data->playerDistance <= 104) {
                data->statusData.status &= ~RIMBLEMENJI_AIM_AT_PLAYER;
                self->velocity.z = 0;
                self->phase++;
                return;
            }
            break;
        case 1:
            if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
                PlaySoundAt(SOUND_RIMBLEMENJI_STRETCH, &self->position.coordinates);
                data->statusData.status &= ~(RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND);
                self->phase++;
                return;
            }
            break;
        case 2:
            if (self->scale.x > 256) {
                if (extra->coreBaseHeight < 240) {
                    extra->coreBaseHeight += 2;
                }
                scale = self->scale.x;
                scaleY = self->scale.y;
                scale = scale * 0x7f >> 7;
                scaleY = scaleY * 0x41 >> 6;
                self->scale.x = scale;
                self->scale.y = scaleY;
                self->scale.z = scale;
                return;
            }
            self->phase++;
            data->timer = 30;
            return;
        case 3:
            extra->coreBaseHeight--;
            data->timer--;
            if (data->timer == 0) {
                self->phase++;
                PlaySoundAt(SOUND_RIMBLEMENJI_SPREAD, &self->position.coordinates);
                return;
            }
            break;
        case 4:
            if (self->scale.x < 2048) {
                if (extra->coreBaseHeight > 128) {
                    extra->coreBaseHeight -= 8;
                } else {
                    extra->coreBaseHeight = 128;
                }
                scaleY = self->scale.y;
                scale = self->scale.x * 9 >> 3;
                scaleY = scaleY * 0x39 >> 6;
                self->scale.x = scale;
                self->scale.y = scaleY;
                self->scale.z = scale;
                return;
            }
            self->phase++;
            return;
        case 5:
            if (self->scale.x > 512) {
                scale = self->scale.x * 0x3f >> 6;
                scaleY = self->scale.y;
                self->scale.x = scale;
                self->scale.z = scale;
                scaleY = scaleY * 0x40d >> 10;
                self->scale.y = scaleY;
            } else {
                data->timer = 30;
                data->statusData.status =
                    (data->statusData.status | RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND) & ~RIMBLEMENJI_INVULNERABLE;
                extra->damageTaken = 0;
                self->step = 0;
                self->phase = 0;
            }
            if ((data->frameCountData.frameCount & 3) == 0) {
                if (16 < *(signed char *)&data->core->spawn.settings.spawnSetting) {
                    data->core->spawn.settings.spawnSetting--;
                }
                if (*(signed char *)&data->core->spawn.settings.spawnSetting2 < 16) {
                    data->core->spawn.settings.spawnSetting2++;
                }
                if (*(signed char *)&data->core->spawn.settings.spawnSetting3 < 16) {
                    data->core->spawn.settings.spawnSetting3++;
                }
            }
    }
}

/* 0x800F4F0C */
void Rimblemenji_StretchUpAndThrow(Actor *self)
{
    RimblemenjiExtra *extra;
    int scale;
    int scaleY;
    RimblemenjiData *data = (RimblemenjiData *)&self->data;
    extra = data->extra;
    Rimblemenji_TurnTowardAngle(self, data->playerHeadingData.heading.playerHeading);
    if (self->phase != 0) {
        CenterRimblemenji(self);
    }
    switch (self->phase) {
        case 0:
            if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
                PlaySoundAt(SOUND_RIMBLEMENJI_STRETCH, &self->position.coordinates);
                data->statusData.status =
                    data->statusData.status & ~(RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND) | RIMBLEMENJI_INVULNERABLE;
                self->phase++;
                return;
            }
            break;
        case 1:
            if (256 < self->scale.x) {
                if (extra->coreBaseHeight < 208) {
                    extra->coreBaseHeight += 2;
                }
                scale = self->scale.x;
                scaleY = self->scale.y;
                scale = scale * 0x7f >> 7;
                scaleY = scaleY * 0x41 >> 6;
                self->scale.x = scale;
                self->scale.y = scaleY;
                self->scale.z = scale;
                return;
            }
            self->phase++;
            data->timer = 15;
            data->statusData.status &= ~RIMBLEMENJI_INVULNERABLE;
            data->frameCountData.frameCount = 0;
            extra->edgeAttackFrames = 32;
            return;
        case 2:
            if ((g_playerPosY.parts.units > -768) || ((int)self->life < (int)*(short *)&self->maxLife / 5)) {
                self->phase++;
                data->statusData.status |= RIMBLEMENJI_INVULNERABLE;
                return;
            }
            data->timer--;
            if (data->timer == 0) {
                data->statusData.status |= RIMBLEMENJI_HAS_THROWN;
                PlaySoundAt(SOUND_RIMBLEMENJI_THROW, &self->position.coordinates);
                Rimblemenji_ThrowAtPlayer(self);
                extra->edgeAttackFrames--;
                if (extra->edgeAttackFrames == 0) {
                    self->phase++;
                    data->statusData.status |= RIMBLEMENJI_INVULNERABLE;
                } else {
                    data->timer = 15;
                }
            }
            return;
        case 3:
            if (self->scale.x < 512) {
                if (128 < extra->coreBaseHeight) {
                    extra->coreBaseHeight -= 4;
                }
                scale = self->scale.x;
                scaleY = self->scale.y;
                scale = scale * 0x41 >> 6;
                scaleY = scaleY * 0x3e9 >> 10;
                self->scale.x = scale;
                self->scale.y = scaleY;
                self->scale.z = scale;
                return;
            }
            RaiseAreaSignal((FindAreaSignal(0x60, 0x1f, 3)), (1));
            PlaySoundAt(SOUND_FLOOR_VANISH, 0);
            data->timer = 30;
            data->statusData.status =
                (data->statusData.status | (RIMBLEMENJI_CREATE_UNIT | RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND)) &
                ~(RIMBLEMENJI_INVULNERABLE | RIMBLEMENJI_REGENERATING);
            extra->damageTaken = 0;
            self->step = 0;
            self->phase = 0;
    }
}

/* 0x800F7270 */
void Rimblemenji_TakeDamage(Actor *self)
{
    short pending;
    RimblemenjiExtra *hits;
    int damage;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    hits = data->extra;
    damage = 0;
    if ((hits->hits[0].flags & HIT_FROM_PLAYER) != 0) {
        damage = hits->hits[0].flags & HIT_DAMAGE;
        if ((data->statusData.status & RIMBLEMENJI_SPREAD_OUT) == 0) {
            self->tint = ENTITY_TINT_FLASH;
        }
        data->statusData.status |= RIMBLEMENJI_HIT;
    }
    if (damage == 0) {
        pending = hits->pendingDamage;
        if (pending > 32) {
            damage = 32;
            hits->pendingDamage -= 32;
        } else {
            damage = pending;
            hits->pendingDamage = 0;
        }
    } else if (damage > 32) {
        damage = 32;
        hits->pendingDamage = 0;
    } else {
        hits->pendingDamage = 0;
    }
    if (damage != 0) {
        if (AddEntityLife(self, -damage) != 0) {
            data->statusData.status |= RIMBLEMENJI_DEAD;
        }
    }
    if (self->life < (short)(*(short *)&self->maxLife / 5)) {
        data->statusData.status |= RIMBLEMENJI_LIFE_LOW;
    }
    hits->damageTaken += (short)damage;
}

/* 0x800F537C */
void Rimblemenji_SpreadOutAndTiltCore(Actor *self)
{
    RimblemenjiExtra *extra;
    uint32_t status;
    int scale;
    int scaleY;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    extra = data->extra;
    if (self->phase >= 1 && self->phase <= 2) {
        if (*(signed char *)&data->core->spawn.settings.spawnSetting > 12) {
            data->core->spawn.settings.spawnSetting--;
        }
        if (*(signed char *)&data->core->spawn.settings.spawnSetting2 > 4) {
            data->core->spawn.settings.spawnSetting2--;
        }
        if (*(signed char *)&data->core->spawn.settings.spawnSetting3 > 4) {
            data->core->spawn.settings.spawnSetting3--;
        }
        if (*(signed char *)&self->spawn.settings.spawnSetting > 11) {
            (*(signed char *)&self->spawn.settings.spawnSetting)--;
            (*(signed char *)&self->spawn.settings.spawnSetting2)--;
            (*(signed char *)&self->spawn.settings.spawnSetting3)--;
        }
    }
    if (self->velocity.z > 0) {
        self->acceleration.z = -4;
    } else {
        self->acceleration.z = 0;
        self->velocity.z = 0;
    }
    switch (self->phase) {
        case 0:
            if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
                data->statusData.status =
                    data->statusData.status & ~(RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND) | RIMBLEMENJI_SPREAD_OUT;
                PlaySoundAt(0x25f, &self->position.coordinates);
                (*(signed char *)&self->phase)++;
                return;
            }
            break;
        case 1:
            if (self->scale.x < 1536) {
                scale = self->scale.x;
                scaleY = self->scale.y;
                scale = scale * 0x21 >> 5;
                self->scale.x = scale;
                self->scale.z = scale;
                scaleY = scaleY * 0x1f >> 5;
                self->scale.y = scaleY;
                return;
            }
            data->timer = 120;
            data->statusData.status &= ~(RIMBLEMENJI_LIFE_LOW | RIMBLEMENJI_SECOND_FORM);
            EFFECT_MODEL_DATA(data->core)->extra.rimblemenjiCore.targetY = 512;
            (*(signed char *)&self->phase)++;
            return;
        case 2:
            if (--data->timer == 0) {
                (*(signed char *)&self->phase)++;
                return;
            }
            break;
        case 3:
            if (self->scale.x > 512) {
                scale = self->scale.x;
                scaleY = self->scale.y;
                scale = scale * 0x3f >> 6;
                self->scale.x = scale;
                self->scale.z = scale;
                scaleY = scaleY * 0x105 >> 8;
                self->scale.y = scaleY;
                return;
            }
            status = data->statusData.status & ~RIMBLEMENJI_SPREAD_OUT;
            data->statusData.status = status;
            if ((status & 1) == 0) {
                data->statusData.status = status | RIMBLEMENJI_LIFE_LOW | RIMBLEMENJI_SECOND_FORM | RIMBLEMENJI_WOBBLE |
                                          RIMBLEMENJI_BOB_SOUND;
                extra->secondFormTimer = 300;
                self->step = 5;
                self->phase = 1;
                return;
            }
            data->timer = 120;
            self->step = 7;
            self->phase = 0;
    }
}

/* 0x800F7C84 */
void Rimblemenji_SpawnGelGlob(Actor *self)
{
    RimblemenjiExtra *extra;
    SceneObject *blob;
    uint32_t random;
    extra = RIMBLEMENJI_DATA(self)->extra;
    blob = CreateStageObject();
    if (blob != 0) {
        blob->flags = 7;
        blob->type = 0x1d;
        if (self->statsRow == 0) {
            blob->variant = 1;
        } else {
            blob->variant = 0;
        }
        blob->spawnFlags |= 2;
        random = NEXT_RANDOM2();
        blob->spawn.values.spawnValue = ((random >> 24) & 0x3f) + 32;
        *(uint16_t *)&blob->spawn.values.spawnValue2 = 16;
        blob->position.components.x.value = self->position.components.x.value;
        blob->position.components.y.value = self->position.components.y.value + extra->bodyHeight * -0x20000;
        blob->position.components.z.value = self->position.components.z.value;
        blob->rotation.pitch = 0;
        blob->rotation.heading = NEXT_RANDOM2() & ANGLE_MASK;
        blob->rotation.roll = 0;
        blob->acceleration.y = 64;
        random = NEXT_RANDOM2();
        blob->velocity.y = -(((random >> 12) & 0x3ff) + 512);
        blob->velocity.z = 256;
    }
}

/* 0x800F6600 */
void Rimblemenji_StretchSpreadAndAdvance(Actor *self)
{
    RimblemenjiExtra *extra;
    signed char channel;
    int scale;
    int scaleY;
    RimblemenjiData *data = (RimblemenjiData *)&self->data;
    data->frameCountData.frameCount++;
    extra = data->extra;
    switch (self->phase) {
        case 0:
            data->timer--;
            if (data->timer == 0) {
                PlaySoundAt(SOUND_RIMBLEMENJI_STRETCH, &self->position.coordinates);
                self->scale.y = 448;
                self->phase++;
            } else {
                self->scale.y = ((NEXT_RANDOM2() & 0xf0) >> 3) + 432;
            }
            self->scale.x = (NEXT_RANDOM2() & 0xf) * 2 + 240;
            self->scale.z = ((NEXT_RANDOM2() & 0xf00) >> 7) + 240;
            if (((uint16_t)data->frameCountData.frameCount & 7) == 0) {
                channel = *(signed char *)&data->core->spawn.settings.spawnSetting;
                if (channel < 31) {
                    data->core->spawn.settings.spawnSetting = channel + 1;
                }
                channel = *(signed char *)&data->core->spawn.settings.spawnSetting2;
                if (12 < channel) {
                    data->core->spawn.settings.spawnSetting2 = channel - 1;
                }
                channel = *(signed char *)&data->core->spawn.settings.spawnSetting3;
                if (12 < channel) {
                    data->core->spawn.settings.spawnSetting3 = channel - 1;
                }
            }
            break;
        case 1:
            if (self->scale.y < 1978) {
                if (extra->coreBaseHeight < 240) {
                    extra->coreBaseHeight += 2;
                }
                scaleY = self->scale.y;
                scaleY = scaleY * 0x41 >> 6;
                self->scale.y = scaleY;
                self->scale.x = (NEXT_RANDOM2() & 0xf) + 248;
                self->scale.z = ((NEXT_RANDOM2() & 0xf00) >> 8) + 248;
            } else {
                self->phase++;
                data->timer = 30;
                self->scale.x = 256;
                self->scale.z = 256;
            }
            break;
        case 2:
            extra->coreBaseHeight--;
            data->timer--;
            if (data->timer == 0) {
                self->phase++;
                PlaySoundAt(SOUND_RIMBLEMENJI_SPREAD, &self->position.coordinates);
            }
            break;
        case 3:
            if (self->scale.x < 2048) {
                if (extra->coreBaseHeight > 128) {
                    extra->coreBaseHeight -= 8;
                } else {
                    extra->coreBaseHeight = 128;
                }
                scale = self->scale.x;
                scaleY = self->scale.y;
                scale = scale * 0x480 >> 10;
                scaleY = scaleY * 0x39 >> 6;
                self->scale.x = scale;
                self->scale.y = scaleY;
                self->scale.z = scale;
            } else {
                self->phase++;
            }
            break;
        case 4:
            scale = self->scale.x;
            if (scale > 512) {
                scale = scale * 0x3f >> 6;
                scaleY = self->scale.y;
                scaleY = scaleY * 0x40d >> 10;
                self->scale.y = scaleY;
                self->scale.x = scale;
                self->scale.z = scale;
            } else {
                data->timer = 45;
                data->statusData.status |= RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND;
                self->phase++;
            }
            if (((uint16_t)data->frameCountData.frameCount & 3) == 0) {
                channel = *(signed char *)&data->core->spawn.settings.spawnSetting;
                if (17 < channel) {
                    data->core->spawn.settings.spawnSetting = channel - 1;
                }
                channel = *(signed char *)&data->core->spawn.settings.spawnSetting2;
                if (channel < 16) {
                    data->core->spawn.settings.spawnSetting2 = channel + 1;
                }
                channel = *(signed char *)&data->core->spawn.settings.spawnSetting3;
                if (channel < 16) {
                    data->core->spawn.settings.spawnSetting3 = channel + 1;
                }
            }
            break;
        case 5:
            data->timer--;
            if (data->timer != 0)
                break;
            self->acceleration.z = 8;
            self->phase++;
            break;
        case 6:
            if (128 < self->velocity.z) {
                self->acceleration.z = 0;
                self->velocity.z = 128;
            }
    }
    if (200 <= data->frameCountData.frameCount) {
        self->position.components.y.parts.units = -640;
    }
}

/* 0x800F36BC */
void Rimblemenji_Init(Actor *self)
{
    RimblemenjiExtra *extra;
    short life;
    uint8_t *partGroup;
    RimblemenjiData *data;

    if (AttachEntityModelVariant(self, &self->statsRow) == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    ZeroWordRange(&self->velocity, &self->entityCollision);
    partGroup = GetModelPartGroup(self, 0);
    data = RIMBLEMENJI_DATA(self);
    extra = data->extra = (RimblemenjiExtra *)(partGroup + 0x40);
    ZeroWordRange(&data->statusData.status, &data->playerDistance);
    ZeroWordRange(extra, LAST_WORD(*extra));
    SetModelPartTransparency(self, 0, 1, 3);
    SetModelPartTransparency(self, 1, 0, 1);
    *(uint32_t *)&self->airborne = 0;
    self->groundEntity = 0;
    self->collisionShape = &g_rimblemenjiCollisionShape;
    self->spawn.spawnSettings = 0x101010;
    extra->stats = &g_entityStats[self->type][self->statsRow];
    extra->coreBaseHeight = 128;
    extra->edgeAttackFrames = 0;
    extra->edgeWaitFrames = 0;
    switch (self->variant) {
        case 0:
            self->velocity.z = 128;
            life = extra->stats->life << 5;
            self->scale.x = 256;
            self->scale.y = 448;
            self->scale.z = 256;
            self->state = 3;
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            self->maxLife = life;
            self->life = life;
            data->statusData.status |= RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND;
            data->timer = 60;
            extra->moveHeading = 1024;
            extra->facingGoal = 1024;
            break;
        case 1:
            life = extra->stats->life << 6;
            self->maxLife = life;
            self->life = life;
            ShowTopLifeGauge((struct EntityBody *)self, 1, 5, RIMBLEMENJI_LIFE_GAUGE_COLOR);
            self->scale.x = 512;
            self->scale.y = 640;
            self->scale.z = 512;
            self->state = 1;
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            data->statusData.status |= RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND;
            data->timer = 1;
            extra->moveHeading = 0;
            if (self->statsRow == 0) {
                extra->hintTimer = 120;
                extra->hintStep = 0;
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x30);
            }
            break;
        case 2:
            self->scale.x = 256;
            self->scale.y = 448;
            self->scale.z = 256;
            ENTITY_START_STATE(self, 4);
            self->spawn.spawnSettings = 0x111010;
            data->timer = 120;
            data->frameCountData.frameCount = 0;
            extra->moveHeading = 0;
            break;
        case 3:
            self->scale.x = 512;
            self->scale.y = 640;
            self->scale.z = 512;
            ENTITY_START_STATE(self, 5);
            data->timer = 120;
            data->frameCountData.frameCount = 0;
            extra->moveHeading = 0;
            break;
        default:
            RemoveActor(self);
            break;
    }
    self->animation = 0;
    SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
    data->core = CreateStageModel();
    if (data->core != 0) {
        data->core->flags = 3;
        data->core->type = 0x39;
        data->core->variant = 0;
        data->core->statsRow = self->statsRow;
        data->core->spawnFlags |= 6;
        data->core->spawn.spawnSettings = 0x101010;
        ENTITY_START_STATE(data->core, 0);
        data->core->position.coordinates = self->position.coordinates;
        data->core->position.coordinates.y.parts.units -= 128;
        data->core->rotation.pitch = 0;
        data->core->rotation.heading = extra->moveHeading;
    }
    if (self->variant == 3) {
        EFFECT_MODEL_DATA(data->core)->extra.rimblemenjiTarget = 0;
    }
}

/* 0x800F3A70 */
void Rimblemenji_RunBossSteps(Actor *self)
{
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    Player *player = &g_player;
    RimblemenjiExtra *extra;
    PartPosition *body;
    EntityPosition target;
    EntityPosition bodyPoint;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    short scaleX, scaleY;
    extra = data->extra;
    extra->bodyHeight = (self->scale.y << 7) >> 9;
    extra->coreHeight = extra->coreBaseHeight * self->scale.y >> 9;
    if (extra->coreHeight < 64) {
        extra->coreHeight = 64;
    }
    data->reach = self->scale.x * 0x160 >> 9;
    body = GetModelPartPosition(self, 0);
    if ((data->statusData.status & RIMBLEMENJI_AIM_AT_PLAYER) == 0) {
        target.x.value = player->position.coordinates.x.value;
        target.y.value = player->position.coordinates.y.value - (0x80 << 16);
        target.z.value = player->position.coordinates.z.value;
    } else {
        target.x.value = 0;
        target.y.value = (body->y - extra->coreHeight) << 16;
        target.z.value = 0;
    }
    bodyPoint.x.value = body->x << 16;
    bodyPoint.y.value = (body->y - extra->coreHeight) << 16;
    bodyPoint.z.value = body->z << 16;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    extra->lastPlayerHeading = data->playerHeadingData.heading.playerHeading;
    self->tint = (signed char)self->spawn.settings.spawnSetting |
                 ((signed char)self->spawn.settings.spawnSetting2 << 5) |
                 ((signed char)self->spawn.settings.spawnSetting3 << 10);
    data->playerDistance = GetDistanceXZ(&target, &bodyPoint);
    data->playerHeadingData.heading.playerHeading = GetHeadingTo(&target, &bodyPoint);
    data->playerHeadingData.heading.playerPitch = ANGLE_180 - GetPitchTo(&target, &bodyPoint);
    if (data->statusData.status & RIMBLEMENJI_AIM_AT_PLAYER) {
        target.x.value = player->position.coordinates.x.value;
        target.y.value = player->position.coordinates.y.value - (0x80 << 16);
        target.z.value = player->position.coordinates.z.value;
    }
    bodyPoint.y.value = (body->y - extra->bodyHeight) << 16;
    data->targetHeading = GetHeadingTo(&target, &bodyPoint);
    data->targetPitch = ANGLE_180 - GetPitchTo(&target, &bodyPoint);
    if (data->statusData.status & RIMBLEMENJI_WOBBLE) {
        if ((data->statusData.status & RIMBLEMENJI_SECOND_FORM) == 0) {
            scaleX = g_sinTable64[(signed char)self->spawn.settings.spawnSetting4] >> 6;
            scaleY = g_cosTable64[(signed char)self->spawn.settings.spawnSetting4] >> 5;
        } else {
            scaleX = g_sinTable64[((signed char)self->spawn.settings.spawnSetting4 * 2) & 0x3e] >> 5;
            scaleY = g_cosTable64[((signed char)self->spawn.settings.spawnSetting4 * 2) & 0x3e] >> 5;
        }
        scaleX += 512;
        scaleY += 512;
        self->scale.x = scaleX;
        self->scale.y = scaleY;
        self->scale.z = scaleX;
    }
    g_rimblemenjiSteps[self->step](self);
    if (data->playerHeadingData.heading.playerHeading >= ANGLE_180) {
        data->playerHeadingData.heading.playerHeading -= ANGLE_360;
    }
    if (self->rotation.heading >= ANGLE_180) {
        self->rotation.heading -= ANGLE_360;
    }
    if (self->rotation.heading < -ANGLE_180) {
        self->rotation.heading += ANGLE_360;
    }
    if (data->statusData.status & RIMBLEMENJI_BOB_SOUND) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            self->spawn.settings.spawnSetting4 = 64;
        }
        if ((data->statusData.status & RIMBLEMENJI_SECOND_FORM) == 0) {
            if ((signed char)self->spawn.settings.spawnSetting4 == 32) {
                PlaySoundAt(SOUND_RIMBLEMENJI_BOB, &self->position.coordinates);
            }
        } else if ((signed char)self->spawn.settings.spawnSetting4 == 16 ||
                   (signed char)self->spawn.settings.spawnSetting4 == 48) {
            PlaySoundAt(SOUND_RIMBLEMENJI_FAST_BOB, &self->position.coordinates);
        }
        self->spawn.settings.spawnSetting4--;
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MovePositionAtHeading(&self->position.coordinates, extra->moveHeading, 0, self->velocity.y, -self->velocity.z);
    if (self->position.coordinates.z.parts.units >= 1792) {
        self->position.coordinates.z.parts.units = 1792;
        data->statusData.status |= RIMBLEMENJI_AT_ARENA_EDGE;
    } else if (self->position.coordinates.z.parts.units <= -1792) {
        self->position.coordinates.z.parts.units = -1792;
        data->statusData.status |= RIMBLEMENJI_AT_ARENA_EDGE;
    } else {
        data->statusData.status &= ~RIMBLEMENJI_AT_ARENA_EDGE;
    }
    if (target.z.parts.units > 2016 || target.z.parts.units < -2016) {
        if (data->statusData.status & RIMBLEMENJI_AT_ARENA_EDGE) {
            data->statusData.status |= RIMBLEMENJI_PLAYER_PAST_EDGE;
            extra->edgeWaitFrames++;
            if (extra->edgeWaitFrames >= 90) {
                extra->edgeWaitFrames = 90;
                data->statusData.status |= RIMBLEMENJI_EDGE_ATTACK;
            }
        } else {
            data->statusData.status &= ~RIMBLEMENJI_PLAYER_PAST_EDGE;
        }
    } else {
        extra->edgeWaitFrames = 0;
        extra->edgeAttackCount = 0;
        data->statusData.status &= ~(RIMBLEMENJI_PLAYER_PAST_EDGE | RIMBLEMENJI_EDGE_ATTACK);
    }
    if (TestEntityMapCollision((EntityBody *)self) < 0) {
        MoveEntityWithMapCollision((struct EntityBody *)self);
    }
    StepPrimaryAnimation(self);
    if ((data->statusData.status & (RIMBLEMENJI_SECOND_FORM | RIMBLEMENJI_INVULNERABLE)) == 0) {
        Rimblemenji_TakeDamage(self);
    }
    data->core->position.coordinates = self->position.coordinates;
    data->core->position.coordinates.y.parts.units -= extra->coreHeight;
    if ((data->statusData.status & RIMBLEMENJI_SPREAD_OUT) == 0) {
        if ((data->statusData.status & RIMBLEMENJI_PLAYER_PAST_EDGE) == 0) {
            EFFECT_MODEL_DATA(data->core)->extra.rimblemenjiTarget = data->playerHeadingData.playerAngles;
        } else {
            EFFECT_MODEL_DATA(data->core)->extra.rimblemenjiTarget =
                data->playerHeadingData.heading.playerHeading + ANGLE_180;
        }
    }
    if (data->statusData.status & RIMBLEMENJI_HIT) {
        data->statusData.status &= ~RIMBLEMENJI_HIT;
        data->core->spawn.settings.spawnSetting4 = 1;
    }
    if (data->statusData.status & RIMBLEMENJI_CREATE_UNIT) {
        if ((data->statusData.status & RIMBLEMENJI_UNIT_CREATED) == 0) {
            data->statusData.status =
                (data->statusData.status | (RIMBLEMENJI_REGENERATING | RIMBLEMENJI_UNIT_CREATED)) &
                ~RIMBLEMENJI_CREATE_UNIT;
            Rimblemenji_CreatePaletteFade(self);
        } else if (*(int16_t *)&PALETTE_FADE_DATA(data->stageUnit)->step == 0) {
            data->statusData.status &= ~(RIMBLEMENJI_UNIT_CREATED | RIMBLEMENJI_CREATE_UNIT);
            data->stageUnit->state = 2;
        }
    }
    if (data->statusData.status & RIMBLEMENJI_REGENERATING) {
        self->life++;
        if (self->life > (int16_t)self->maxLife) {
            self->life = self->maxLife;
        }
        CheckPlayerFellBelowHeightAndFreeze(player, -768);
    }
    AddRimblemenjiHitShapes(self);
    if (self->statsRow != 0) {
        return;
    }
    switch (extra->hintStep) {
        case 0:
            if (--extra->hintTimer == 0) {
                ResetMessageBox(4, 1);
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x31);
                extra->hintStep++;
            }
            break;
        case 1:
            if (self->step == 2) {
                ResetMessageBox(4, 1);
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x32);
                extra->hintStep++;
            }
            break;
        case 2:
            if (self->step == 3) {
                ResetMessageBox(4, 1);
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x33);
                extra->hintStep++;
            }
            break;
        case 3:
            if (data->statusData.status & RIMBLEMENJI_UNIT_CREATED) {
                ResetMessageBox(4, 1);
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x34);
                extra->hintStep++;
            }
            break;
        case 4:
            if (data->statusData.status & RIMBLEMENJI_HAS_THROWN) {
                ResetMessageBox(4, 1);
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x35);
                extra->hintStep++;
            } else if (data->statusData.status & RIMBLEMENJI_SECOND_FORM) {
                extra->hintStep++;
            }
            break;
        case 5:
            if (data->statusData.status & RIMBLEMENJI_SECOND_FORM) {
                ResetMessageBox(4, 1);
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x36);
                extra->hintStep++;
            }
            break;
        case 6:
            if (self->step == 6 && (data->statusData.status & RIMBLEMENJI_SPREAD_OUT)) {
                ResetMessageBox(4, 1);
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x37);
                extra->hintTimer = 130;
                extra->hintStep++;
            }
            break;
        case 7:
            if (extra->hintTimer != 0) {
                extra->hintTimer--;
            }
            if (self->life <= ((int16_t)self->maxLife >> 3) && extra->hintTimer == 0) {
                ResetMessageBox(4, 1);
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x38);
                extra->hintStep++;
            }
            break;
    }
}

/* 0x800F7454 */
void AddRimblemenjiHitShapes(Actor *self)
{
    RimblemenjiExtra *extra;
    RimblemenjiData *data;
    uint32_t damage, hitKind;
    short x, y, z;
    int yprod;
    PaddedShortVector center;
    PaddedShortVector capsuleEnd;

    data = RIMBLEMENJI_DATA(self);
    extra = data->extra;
    extra->hits[0].flags = 0;
    extra->hits[0].x = self->previousPosition.x.parts.units;
    extra->hits[0].z = self->previousPosition.z.parts.units;
    extra->hits[1].flags = 0;
    extra->hits[1].x = self->previousPosition.x.parts.units;
    extra->hits[1].z = self->previousPosition.z.parts.units;
    center.x = data->core->position.coordinates.x.parts.units;
    center.y = data->core->position.coordinates.y.parts.units;
    center.z = data->core->position.coordinates.z.parts.units;
    if ((data->statusData.status & RIMBLEMENJI_FLATTENED) == 0) {
        if (data->statusData.status & (RIMBLEMENJI_SECOND_FORM | RIMBLEMENJI_INVULNERABLE)) {
            hitKind = HIT_ARMOR;
        } else {
            hitKind = HIT_BODY;
        }
        damage = hitKind | extra->stats->contactDamage;
        AddHitSphere(&center.x, &extra->hits[0], (uint32_t)self->index << 24 | 0x400010, damage);
    } else {
        QueueCollisionProbe(self, 1, -1, 0);
    }
    if ((data->statusData.status & (RIMBLEMENJI_SPREAD_OUT | RIMBLEMENJI_FLATTENED)) == 0) {
        x = self->position.coordinates.x.parts.units;
        y = self->position.coordinates.y.parts.units - extra->bodyHeight;
        z = self->position.coordinates.z.parts.units;
        center.x = x;
        center.y = y;
        center.z = z;
        capsuleEnd.x = x;
        capsuleEnd.y = y;
        capsuleEnd.z = z;
        x = data->reach * rcossin_tbl[(data->targetHeading & ANGLE_MASK) * 2] >> 12;
        yprod = extra->bodyHeight * rcossin_tbl[(data->targetPitch & ANGLE_MASK) * 2];
        z = data->reach * (rcossin_tbl + 1)[(data->targetHeading & ANGLE_MASK) * 2] >> 12;
        x = x * (rcossin_tbl + 1)[(data->targetPitch & ANGLE_MASK) * 2] >> 12;
        z = z * (rcossin_tbl + 1)[(data->targetPitch & ANGLE_MASK) * 2] >> 12;
        center.y += yprod >> 12;
        center.x = capsuleEnd.x - x;
        center.z = capsuleEnd.z - z;
        AddHitCapsule(&center.x, 12, &capsuleEnd.x, 12, &extra->hits[1],
                      (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x603000),
                      extra->stats->contactDamage | (HIT_KNOCKDOWN | HIT_BODY));
    }
}

extern ActorFunc g_rimblemenjiStates[];

/* 0x800F3680 */
void UpdateRimblemenji(Actor *self)
{
    g_rimblemenjiStates[self->state](self);
}

/* 0x800F4A20 */
void Rimblemenji_CenterLeapAndSpread(Actor *self)
{
    signed char channel;
    RimblemenjiExtra *extra;
    int scaleX;
    int scaleY;
    uint32_t status;
    RimblemenjiData *data = (RimblemenjiData *)&self->data;
    extra = data->extra;
    Rimblemenji_TurnTowardAngle(self, data->playerHeadingData.heading.playerHeading);
    if (self->phase != 0) {
        CenterRimblemenji(self);
    }
    data->frameCountData.frameCount++;
    if ((self->phase <= 3) && ((data->frameCountData.frameCount & 7) == 0)) {
        channel = *(char *)&(RIMBLEMENJI_DATA(self)->core)->spawn.settings.spawnSetting;
        if (channel < 31) {
            *(char *)&(RIMBLEMENJI_DATA(self)->core)->spawn.settings.spawnSetting = channel + 1;
        }
        channel = *(char *)&(RIMBLEMENJI_DATA(self)->core)->spawn.settings.spawnSetting2;
        if (12 < channel) {
            *(char *)&(RIMBLEMENJI_DATA(self)->core)->spawn.settings.spawnSetting2 = channel - 1;
        }
        channel = *(char *)&(RIMBLEMENJI_DATA(self)->core)->spawn.settings.spawnSetting3;
        if (12 < channel) {
            *(char *)&(RIMBLEMENJI_DATA(self)->core)->spawn.settings.spawnSetting3 = channel - 1;
        }
    }
    switch (self->phase) {
        case 0:
            if (data->playerDistance <= 104) {
                data->statusData.status &= ~RIMBLEMENJI_AIM_AT_PLAYER;
                self->velocity.z = 0;
                self->phase++;
                return;
            }
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
                data->timer = 300;
                data->statusData.status &= ~(RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND);
                self->phase++;
                return;
            }
            break;
        case 2:
            data->timer--;
            if (data->timer == 0) {
                PlaySoundAt(SOUND_RIMBLEMENJI_SPREAD, &self->position.coordinates);
                self->scale.x = 512;
                self->scale.y = 640;
                self->scale.z = 512;
                self->phase++;
            } else {
                NEXT_RANDOM2();
                self->scale.x = (g_randomSeed & 0xf) * 2 + 496;
                NEXT_RANDOM2();
                self->scale.y = ((g_randomSeed & 0xf0) >> 3) + 624;
                NEXT_RANDOM2();
                self->scale.z = ((g_randomSeed & 0xf00) >> 7) + 496;
            }
            return;
        case 3:
            scaleX = self->scale.x;
            if (1024 > scaleX) {
                scaleX = scaleX * 9 >> 3;
                scaleY = self->scale.y;
                self->scale.x = scaleX;
                self->scale.z = scaleX;
                scaleY = scaleY * 0x380 >> 10;
                self->scale.y = scaleY;
            } else {
                self->phase++;
            }
            return;
        case 4:
            if (extra->coreBaseHeight < 240) {
                extra->coreBaseHeight += 8;
            }
            scaleX = self->scale.x;
            if (256 < scaleX) {
                scaleX = scaleX * 0x380 >> 10;
                scaleY = self->scale.y;
                self->velocity.y = -768;
                self->acceleration.y = 48;
                self->scale.x = scaleX;
                self->scale.z = scaleX;
                self->airborne = 1;
                scaleY = scaleY * 0x4c0 >> 10;
                self->scale.y = scaleY;
            } else {
                PlaySoundAt(SOUND_RIMBLEMENJI_LEAP, &self->position.coordinates);
                self->phase++;
            }
            return;
        case 5:
            if (128 < extra->coreBaseHeight) {
                extra->coreBaseHeight -= 2;
            }
            scaleX = self->scale.x;
            if (scaleX < 512) {
                scaleX = scaleX * 0x41c >> 10;
                scaleY = self->scale.y;
                self->scale.x = scaleX;
                self->scale.z = scaleX;
                scaleY = scaleY * 0x3dd >> 10;
                self->scale.y = scaleY;
            }
            if ((signed char)self->airborne != 0) {
                return;
            }
            PlaySoundAt(SOUND_RIMBLEMENJI_LAND, &self->position.coordinates);
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase++;
        case 6:
            if (64 < extra->coreBaseHeight) {
                extra->coreBaseHeight -= 8;
            }
            scaleX = self->scale.x;
            if (1024 > scaleX) {
                scaleX = scaleX * 9 >> 3;
                scaleY = self->scale.y;
                self->scale.x = scaleX;
                self->scale.z = scaleX;
                scaleY = scaleY * 0x380 >> 10;
                self->scale.y = scaleY;
            } else {
                data->statusData.status |= RIMBLEMENJI_CREATE_UNIT;
                self->phase++;
            }
            return;
        case 7:
            if (extra->coreBaseHeight < 128) {
                extra->coreBaseHeight += 8;
            } else {
                extra->coreBaseHeight = 128;
            }
            scaleX = self->scale.x;
            if (scaleX > 512) {
                scaleX = scaleX * 0x3f0 >> 10;
                scaleY = self->scale.y;
                self->scale.x = scaleX;
                self->scale.z = scaleX;
                scaleY = scaleY * 0x414 >> 10;
                self->scale.y = scaleY;
            } else {
                status = data->statusData.status;
                data->timer = 30;
                data->statusData.status =
                    (status | RIMBLEMENJI_THROW_NEXT | RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND) &
                    ~RIMBLEMENJI_INVULNERABLE;
                extra->damageTaken = 0;
                self->step = 0;
                self->phase = 0;
            }
            if ((data->frameCountData.frameCount & 1) == 0) {
                channel = data->core->spawn.settings.spawnSetting;
                if (16 < channel) {
                    data->core->spawn.settings.spawnSetting = channel - 1;
                }
                channel = data->core->spawn.settings.spawnSetting2;
                if (channel < 16) {
                    data->core->spawn.settings.spawnSetting2 = channel + 1;
                }
                channel = data->core->spawn.settings.spawnSetting3;
                if (channel < 16) {
                    data->core->spawn.settings.spawnSetting3 = channel + 1;
                }
            }
    }
}

/* 0x800F7130 */
void Rimblemenji_TurnTowardAngle(Actor *self, short targetAngle)
{
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    short heading;
    short step;
    short delta;
    RimblemenjiExtra *extra;
    extra = data->extra;
    heading = extra->moveHeading;
    delta = heading - targetAngle;
    step = (data->statusData.status & (RIMBLEMENJI_AIM_AT_PLAYER | RIMBLEMENJI_SECOND_FORM | RIMBLEMENJI_STARTLED)) == 0
               ? 32
               : 128;
    if (delta >= 2048)
        delta -= 4096;
    if (delta < -2048)
        delta += 4096;
    if (delta >= step)
        extra->moveHeading -= step;
    else if (delta <= -step)
        extra->moveHeading += step;
    else
        extra->moveHeading = targetAngle;
    if (extra->moveHeading >= 2048)
        extra->moveHeading -= 4096;
    if (extra->moveHeading < -2048)
        extra->moveHeading += 4096;
}

/* 0x800F76A8 */
void Rimblemenji_SpawnScatteredExplosion(Actor *self)
{
    Model *effect;
    PaddedShortVector position;
    uint32_t random;

    random = NEXT_RANDOM2();
    position.x = self->position.components.x.parts.units - (random & 0xff) + 128;
    NEXT_RANDOM2();
    position.y = self->position.components.y.parts.units - ((g_randomSeed & 0xff00) >> 8);
    NEXT_RANDOM2();
    position.z = self->position.components.z.parts.units - (g_randomSeed >> 16 & 0xff) + 128;
    effect = CreateCommonModel();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 7;
        effect->variant = 0;
        effect->spawnFlags |= 2;
        effect->position.components.x.parts.units = position.x;
        effect->position.components.y.parts.units = position.y;
        effect->position.components.z.parts.units = position.z;
        effect->spawn.values.spawnValue = 64;
        effect->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800F6DF4 */
void Rimblemenji_ShrinkAwayAndExplode(Actor *self)
{
    int scale;
    int scaleY;
    RimblemenjiExtra *extra;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    extra = data->extra;
    data->frameCountData.frameCount++;
    switch (self->phase) {
        case 0:
            if (20 <= (short)data->frameCountData.frameCount) {
                self->phase++;
                data->timer = (NEXT_RANDOM2() & 3) + 2;
                return;
            }
            break;
        case 1:
            if (--data->timer == 0) {
                Rimblemenji_SpawnEffectNearby(self, 2);
                data->timer = NEXT_RANDOM2() % 7 + 2;
            }
            scale = self->scale.x;
            if (1440 > scale) {
                scale = scale * 0x406 >> 10;
                self->scale.x = scale;
                scaleY = self->scale.y;
                scaleY = scaleY * 0x3fa >> 10;
                self->scale.y = scaleY;
                self->scale.z = scale;
            } else {
                data->timer = 30;
                self->phase++;
            }
            return;
        case 2:
            if (--data->timer == 0) {
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((data->frameCountData.frameCount & 3) == 0) {
                PlaySoundAt(SOUND_RIMBLEMENJI_THROW, &self->position.coordinates);
                Rimblemenji_SpawnGelGlob(self);
            }
            if (self->scale.x > 0) {
                scale = self->scale.x - 16;
                if (scale < 0) {
                    scale = 0;
                }
                self->scale.x = scale;
                self->scale.z = scale;
            } else {
                self->phase++;
                data->timer = 60;
            }
            return;
        case 4:
            if (--data->timer == 0) {
                self->velocity.z = 128;
                self->phase++;
                extra->moveHeading = EFFECT_MODEL_DATA(data->core)->extra.rimblemenjiCore.targetX;
                data->timer = 16;
                return;
            }
            break;
        case 5:
            EFFECT_MODEL_DATA(data->core)->extra.rimblemenjiCore.targetY += 32;
            if (--data->timer == 0) {
                self->phase++;
                self->velocity.z = 0;
                data->timer = 30;
                return;
            }
            break;
        case 6:
            if (--data->timer == 0) {
                *(signed char *)&data->core->flags &= ~ENTITY_VISIBLE;
                *(signed char *)&self->flags &= ~ENTITY_VISIBLE;
                self->phase++;
                Rimblemenji_SpawnExplosion(self);
                return;
            }
            break;
        case 7:
            if (self->statsRow != 0) {
                ENTITY_START_STATE(self, 2);
            }
    }
}

/* 0x800F580C */
void Rimblemenji_RunWanderSteps(Actor *self)
{
    EntityPosition target;
    EntityPosition bodyPoint;
    EntityRotation bounceAngles;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    Player *player = &g_player;
    RimblemenjiExtra *extra;
    PartPosition *body;
    int widthWobble;
    int heightWobble;
    int turned;
    extra = data->extra;
    extra->bodyHeight = (self->scale.y << 7) >> 9;
    extra->coreHeight = (extra->coreBaseHeight * self->scale.y) >> 9;
    if (extra->coreHeight < 64) {
        extra->coreHeight = 64;
    }
    data->reach = (self->scale.x * 352) >> 9;
    body = GetModelPartPosition(self, 0);
    target.x.value = player->position.coordinates.x.value;
    target.y.value = player->position.coordinates.y.value - (0x80 << 16);
    target.z.value = player->position.coordinates.z.value;
    bodyPoint.x.value = body->x << 16;
    bodyPoint.y.value = (body->y - extra->coreHeight) << 16;
    bodyPoint.z.value = body->z << 16;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    extra->lastPlayerHeading = data->playerHeadingData.heading.playerHeading;
    self->tint = (signed char)self->spawn.settings.spawnSetting |
                 ((signed char)self->spawn.settings.spawnSetting2 << 5) |
                 ((signed char)self->spawn.settings.spawnSetting3 << 10);
    data->playerDistance = GetDistanceXZ(&target, &bodyPoint);
    data->playerHeadingData.heading.playerHeading = GetHeadingTo(&target, &bodyPoint);
    data->playerHeadingData.heading.playerPitch = ANGLE_180 - GetPitchTo(&target, &bodyPoint);
    bodyPoint.y.value = (body->y - extra->bodyHeight) << 16;
    data->targetHeading = GetHeadingTo(&target, &bodyPoint);
    data->targetPitch = ANGLE_180 - GetPitchTo(&target, &bodyPoint);
    if (data->statusData.status & RIMBLEMENJI_WOBBLE) {
        if ((data->statusData.status & RIMBLEMENJI_FLEEING) == 0) {
            widthWobble = g_sinTable64[(signed char)self->spawn.settings.spawnSetting4] >> 7;
            heightWobble = g_cosTable64[(signed char)self->spawn.settings.spawnSetting4] >> 6;
        } else {
            widthWobble = g_sinTable64[((signed char)self->spawn.settings.spawnSetting4 * 2) & 0x3e] >> 7;
            heightWobble = g_cosTable64[((signed char)self->spawn.settings.spawnSetting4 * 2) & 0x3e] >> 6;
        }
        self->scale.x = widthWobble + 256;
        self->scale.y = heightWobble + 384;
        self->scale.z = widthWobble + 256;
    }
    g_rimblemenjiWanderSteps[self->step](self);
    if (data->playerHeadingData.heading.playerHeading >= ANGLE_180) {
        data->playerHeadingData.heading.playerHeading -= ANGLE_360;
    }
    if (self->rotation.heading >= ANGLE_180) {
        self->rotation.heading -= ANGLE_360;
    }
    if (self->rotation.heading < -ANGLE_180) {
        self->rotation.heading += ANGLE_360;
    }
    if (data->statusData.status & RIMBLEMENJI_BOB_SOUND) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            self->spawn.settings.spawnSetting4 = 64;
        }
        self->spawn.settings.spawnSetting4--;
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MovePositionAtHeading(&self->position.coordinates, extra->moveHeading, 0, self->velocity.y, -self->velocity.z);
    if (self->position.coordinates.z.parts.units >= 1792) {
        self->position.coordinates.z.parts.units = 1792;
        data->statusData.status |= RIMBLEMENJI_AT_ARENA_EDGE;
    } else if (self->position.coordinates.z.parts.units <= -1792) {
        self->position.coordinates.z.parts.units = -1792;
        data->statusData.status |= RIMBLEMENJI_AT_ARENA_EDGE;
    } else {
        data->statusData.status &= ~RIMBLEMENJI_AT_ARENA_EDGE;
    }
    turned = 0;
    if (TestEntityMapCollision((EntityBody *)self) < 0) {
        heightWobble = MoveEntityWithMapCollision((EntityBody *)self);
        if (heightWobble & 0xf00) {
            bounceAngles.pitch = 0;
            bounceAngles.heading = extra->moveHeading;
            bounceAngles.roll = 0;
            ReflectAnglesOnCollision(&bounceAngles, heightWobble);
            turned = 1;
            extra->moveHeading = extra->facingGoal = bounceAngles.heading;
        }
    }
    if ((data->statusData.status & RIMBLEMENJI_AT_ARENA_EDGE) && !turned) {
        extra->moveHeading = extra->facingGoal = (ANGLE_180 - extra->moveHeading) & ANGLE_MASK;
    }
    StepPrimaryAnimation(self);
    if (self->step != 2) {
        Rimblemenji_ApplyHitDamage(self);
        if (data->statusData.status & RIMBLEMENJI_DEAD) {
            data->statusData.status |= RIMBLEMENJI_WOBBLE | RIMBLEMENJI_BOB_SOUND;
            self->spawn.settings.spawnSetting4 = 0;
            self->step = 2;
            self->phase = 0;
        }
    }
    data->core->position.coordinates = self->position.coordinates;
    data->core->position.coordinates.y.parts.units -= extra->coreHeight;
    if ((data->statusData.status & RIMBLEMENJI_FLATTENED) == 0) {
        if ((data->statusData.status & (RIMBLEMENJI_STARTLED | RIMBLEMENJI_FLEEING)) == 0) {
            widthWobble = extra->moveHeading;
        } else if ((data->statusData.status & RIMBLEMENJI_FLEEING) == 0) {
            widthWobble = data->playerHeadingData.heading.playerHeading;
        } else {
            widthWobble = data->playerHeadingData.heading.playerHeading + ANGLE_180;
            if (widthWobble >= ANGLE_180) {
                widthWobble -= ANGLE_360;
            }
        }
        widthWobble &= 0xffff;
        if ((data->statusData.status & (RIMBLEMENJI_STARTLED | RIMBLEMENJI_FLEEING)) == 0) {
            widthWobble |= (g_cosTable64[(signed char)self->spawn.settings.spawnSetting4] >> 6) << 16;
        } else {
            widthWobble += g_sinTable64[((signed char)self->spawn.settings.spawnSetting4 * 2) & 0x3e] >> 4;
        }
        EFFECT_MODEL_DATA(data->core)->extra.rimblemenjiTarget = widthWobble;
    } else {
        EFFECT_MODEL_DATA(data->core)->extra.rimblemenjiTarget = 0x2000000;
        if ((signed char)data->core->spawn.settings.spawnSetting > 8) {
            data->core->spawn.settings.spawnSetting--;
            data->core->spawn.settings.spawnSetting2--;
            data->core->spawn.settings.spawnSetting3--;
        }
    }
    if (data->statusData.status & RIMBLEMENJI_HIT) {
        data->statusData.status &= ~RIMBLEMENJI_HIT;
        data->core->spawn.settings.spawnSetting4 = 1;
    }
    AddRimblemenjiHitShapes(self);
}

/* 0x800F6258 */
void Rimblemenji_RunStretchAndAdvance(Actor *self)
{
    EntityPosition target;
    EntityPosition bodyPoint;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    Player *player = &g_player;
    RimblemenjiExtra *extra;
    PartPosition *body;
    int sideScale;
    int heightScale;
    extra = data->extra;
    extra->bodyHeight = (self->scale.y << 7) >> 9;
    extra->coreHeight = (extra->coreBaseHeight * self->scale.y) >> 9;
    if (extra->coreHeight < 64) {
        extra->coreHeight = 64;
    }
    data->reach = (self->scale.x * 352) >> 9;
    body = GetModelPartPosition(self, 0);
    target.x.value = player->position.coordinates.x.value;
    target.y.value = player->position.coordinates.y.value - (0x80 << 16);
    target.z.value = player->position.coordinates.z.value;
    bodyPoint.x.value = body->x << 16;
    bodyPoint.y.value = (body->y - extra->coreHeight) << 16;
    bodyPoint.z.value = body->z << 16;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    extra->lastPlayerHeading = data->playerHeadingData.heading.playerHeading;
    self->tint = (signed char)self->spawn.settings.spawnSetting |
                 ((signed char)self->spawn.settings.spawnSetting2 << 5) |
                 ((signed char)self->spawn.settings.spawnSetting3 << 10);
    data->playerDistance = GetDistanceXZ(&target, &bodyPoint);
    data->playerHeadingData.heading.playerHeading = GetHeadingTo(&target, &bodyPoint);
    data->playerHeadingData.heading.playerPitch = ANGLE_180 - GetPitchTo(&target, &bodyPoint);
    bodyPoint.y.value = (body->y - extra->bodyHeight) << 16;
    data->targetHeading = GetHeadingTo(&target, &bodyPoint);
    data->targetPitch = ANGLE_180 - GetPitchTo(&target, &bodyPoint);
    if (data->statusData.status & RIMBLEMENJI_WOBBLE) {
        sideScale = (g_sinTable64[(signed char)self->spawn.settings.spawnSetting4] >> 6) + 512;
        heightScale = (g_cosTable64[(signed char)self->spawn.settings.spawnSetting4] >> 5) + 512;
        self->scale.x = sideScale;
        self->scale.y = heightScale;
        self->scale.z = sideScale;
    }
    Rimblemenji_StretchSpreadAndAdvance(self);
    if (data->playerHeadingData.heading.playerHeading >= ANGLE_180) {
        data->playerHeadingData.heading.playerHeading -= ANGLE_360;
    }
    if (self->rotation.heading >= ANGLE_180) {
        self->rotation.heading -= ANGLE_360;
    }
    if (self->rotation.heading < -ANGLE_180) {
        self->rotation.heading += ANGLE_360;
    }
    if (data->statusData.status & RIMBLEMENJI_BOB_SOUND) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            self->spawn.settings.spawnSetting4 = 64;
        }
        if ((signed char)self->spawn.settings.spawnSetting4 == 32) {
            PlaySoundAt(SOUND_RIMBLEMENJI_BOB, &self->position.coordinates);
        }
        self->spawn.settings.spawnSetting4--;
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MovePositionAtHeading(&self->position.coordinates, extra->moveHeading, 0, self->velocity.y, -self->velocity.z);
    StepPrimaryAnimation(self);
    data->core->position.coordinates = self->position.coordinates;
    data->core->position.coordinates.y.parts.units -= extra->coreHeight;
    EFFECT_MODEL_DATA(data->core)->extra.rimblemenjiTarget = data->playerHeadingData.playerAngles;
}

/* 0x800F6A80 */
void Rimblemenji_RunShrinkAwayAndExplode(Actor *self)
{
    EntityPosition target;
    EntityPosition bodyPoint;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    Player *player = &g_player;
    RimblemenjiExtra *extra;
    PartPosition *body;
    int sideScale;
    int heightScale;
    extra = data->extra;
    extra->bodyHeight = (self->scale.y << 7) >> 9;
    extra->coreHeight = (extra->coreBaseHeight * self->scale.y) >> 9;
    if (extra->coreHeight < 64) {
        extra->coreHeight = 64;
    }
    data->reach = (self->scale.x * 352) >> 9;
    body = GetModelPartPosition(self, 0);
    target.x.value = player->position.coordinates.x.value;
    target.y.value = player->position.coordinates.y.value - (0x80 << 16);
    target.z.value = player->position.coordinates.z.value;
    bodyPoint.x.value = body->x << 16;
    bodyPoint.y.value = (body->y - extra->coreHeight) << 16;
    bodyPoint.z.value = body->z << 16;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    extra->lastPlayerHeading = data->playerHeadingData.heading.playerHeading;
    self->tint = (signed char)self->spawn.settings.spawnSetting |
                 ((signed char)self->spawn.settings.spawnSetting2 << 5) |
                 ((signed char)self->spawn.settings.spawnSetting3 << 10);
    data->playerDistance = GetDistanceXZ(&target, &bodyPoint);
    data->playerHeadingData.heading.playerHeading = GetHeadingTo(&target, &bodyPoint);
    data->playerHeadingData.heading.playerPitch = ANGLE_180 - GetPitchTo(&target, &bodyPoint);
    bodyPoint.y.value = (body->y - extra->bodyHeight) << 16;
    data->targetHeading = GetHeadingTo(&target, &bodyPoint);
    data->targetPitch = ANGLE_180 - GetPitchTo(&target, &bodyPoint);
    if (data->statusData.status & RIMBLEMENJI_WOBBLE) {
        sideScale = (g_sinTable64[(signed char)self->spawn.settings.spawnSetting4] >> 6) + 512;
        heightScale = (g_cosTable64[(signed char)self->spawn.settings.spawnSetting4] >> 5) + 512;
        self->scale.x = sideScale;
        self->scale.y = heightScale;
        self->scale.z = sideScale;
    }
    Rimblemenji_ShrinkAwayAndExplode(self);
    if (data->playerHeadingData.heading.playerHeading >= ANGLE_180) {
        data->playerHeadingData.heading.playerHeading -= ANGLE_360;
    }
    if (self->rotation.heading >= ANGLE_180) {
        self->rotation.heading -= ANGLE_360;
    }
    if (self->rotation.heading < -ANGLE_180) {
        self->rotation.heading += ANGLE_360;
    }
    if (data->statusData.status & RIMBLEMENJI_BOB_SOUND) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            self->spawn.settings.spawnSetting4 = 64;
        }
        self->spawn.settings.spawnSetting4--;
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MovePositionAtHeading(&self->position.coordinates, extra->moveHeading, 0, self->velocity.y, -self->velocity.z);
    StepPrimaryAnimation(self);
    data->core->position.coordinates = self->position.coordinates;
    data->core->position.coordinates.y.parts.units -= extra->coreHeight;
}

/* 0x8010A8B4 */
void DestroyUnitEffect(struct Effect *self, struct PlayerWeaponData *unusedState)
{
    RemoveEffect(self);
}

/* 0x800CBC34 */
uint32_t IsFireButtonHeldForWeapon(Player *player)
{
    uint16_t buttonsHeld = player->buttonsHeld;
    if (((buttonsHeld & player->specialWeaponButton) != 0 && player->currentSpecialWeapon != 0 &&
         player->specialWeaponEnergy >= player->specialWeaponShotCost &&
         g_weaponRecords[player->currentSpecialWeapon].firesWhileMoving == 0) ||
        ((buttonsHeld & player->mainWeaponButton) != 0 &&
         g_weaponRecords[player->currentMainWeapon].firesWhileMoving == 0)) {
        return 1;
    }
    return 0;
}

/* 0x800F73B8 */
void Rimblemenji_ApplyHitDamage(Actor *self)
{
    uint32_t hit;
    int died;
    int damage;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    hit = **(uint32_t **)&data->extra;
    damage = 0;
    if ((hit & HIT_FROM_PLAYER) != 0) {
        if ((data->statusData.status & (RIMBLEMENJI_STARTLED | RIMBLEMENJI_FLEEING)) == 0) {
            data->statusData.status |= RIMBLEMENJI_STARTLED;
        }
        self->tint = ENTITY_TINT_FLASH;
        damage = hit & HIT_DAMAGE;
        data->statusData.status |= RIMBLEMENJI_HIT;
    }
    if (damage != 0) {
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            data->statusData.status |= RIMBLEMENJI_DEAD;
        }
    }
}

/* 0x800F7A84 */
void Rimblemenji_ThrowAtPlayer(Actor *self)
{
    SceneObject *projectile;
    RimblemenjiExtra *src;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    int headingChange;
    EntityPosition target;
    src = data->extra;
    projectile = CreateStageObject();
    if (projectile == 0) {
        return;
    }
    projectile->flags = 7;
    projectile->type = 0x1d;
    projectile->variant = 0;
    projectile->spawnFlags |= 2;
    projectile->spawn.values.spawnValue = 0x40;
    projectile->spawn.values.spawnValue2 = 4;
    projectile->position.components.x.value = self->position.components.x.value;
    projectile->position.components.y.value = self->position.components.y.value - (src->bodyHeight << 17);
    projectile->position.components.z.value = self->position.components.z.value;
    target.x.value = g_player.position.components.x.value;
    target.y.value = g_player.position.components.y.value - 0x400000;
    target.z.value = g_player.position.components.z.value;
    headingChange = data->playerHeadingData.heading.playerHeading - src->lastPlayerHeading;
    if (headingChange < -ANGLE_180) {
        headingChange += ANGLE_360;
    }
    if (headingChange >= ANGLE_180) {
        headingChange -= ANGLE_360;
    }
    if (headingChange > 0) {
        if ((data->statusData.status & RIMBLEMENJI_PLAYER_HEADING_ROSE) != 0) {
            if (data->frameCountData.frameCount < 10) {
                data->frameCountData.frameCount++;
            }
        } else {
            data->frameCountData.frameCount = 0;
        }
        data->statusData.status =
            (data->statusData.status | RIMBLEMENJI_PLAYER_HEADING_ROSE) & ~RIMBLEMENJI_PLAYER_HEADING_FELL;
    } else if (headingChange < 0) {
        if ((data->statusData.status & RIMBLEMENJI_PLAYER_HEADING_FELL) != 0) {
            if (data->frameCountData.frameCount > -10) {
                data->frameCountData.frameCount--;
            }
        } else {
            data->frameCountData.frameCount = 0;
        }
        data->statusData.status =
            data->statusData.status & ~RIMBLEMENJI_PLAYER_HEADING_ROSE | RIMBLEMENJI_PLAYER_HEADING_FELL;
    } else {
        data->frameCountData.frameCount = 0;
        data->statusData.status &= ~(RIMBLEMENJI_PLAYER_HEADING_ROSE | RIMBLEMENJI_PLAYER_HEADING_FELL);
    }
    projectile->rotation.pitch = 0;
    projectile->rotation.heading =
        (uint16_t)data->frameCountData.frameCount * 32 + data->playerHeadingData.heading.playerHeading;
    projectile->rotation.roll = 0;
    projectile->acceleration.y = 32;
    projectile->velocity.z = 1024;
    projectile->velocity.y =
        CalcArcSpeedY(&projectile->position.coordinates, &target, 1024, projectile->acceleration.y, 2560);
}
