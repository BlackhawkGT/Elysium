#include "angles.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hangekal.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "rimblemenji.h"
#include "struct_copies.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"
#include "rimblemenji_effects.h"
#include "rimblemenji_tables.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
void CenterRimblemenji();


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
