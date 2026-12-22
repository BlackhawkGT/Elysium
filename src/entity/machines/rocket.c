#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_helpers.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "player.h"
#include "position_math_functions.h"
#include "random.h"
#include "rocket.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "world_units.h"

/* 0x800EA0E0 */
void UpdateRocket(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_rocketStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    UpdateAnimationRootTransform(self);
}

/* 0x800EA28C */
void Rocket_RunStepAndDrawExhaust(Actor *self)
{
    g_rocketSteps[self->step](self);
    if ((self->flags & ENTITY_VISIBLE) != 0 && (self->step == 1 || (self->step == 0 && self->phase != 0))) {
        Rocket_DrawRandomAngleSprite(self);
        Rocket_DrawRandomAngleSpriteAdditive(self);
    }
}

/* 0x800EA1B8 */
void Rocket_Init(Actor *self)
{
    int attached;
    RocketData *data = ROCKET_DATA(self);
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN;
    self->animation = 0;
    self->collisionShape = &g_rocketCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    if ((signed char)self->spawn.settings.spawnSetting == 1) {
        self->rotation.pitch = 3968;
        self->rotation.roll = 0;
    } else {
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
    }
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->state = 1;
    self->step = self->spawn.settings.spawnSetting;
    ENTITY_RESET_PHASE(self);
    data->timer = 6;
    data->ringRadiusIndex = 0;
    data->effectTime = 0;
    data->linkedEffectsFlags = 0;
}

ActorFunc g_rocketStates[3] = {
    Rocket_Init,
    Rocket_RunStepAndDrawExhaust,
    RemoveActorState,
};

/* 0x800EA31C */
void Rocket_LiftOff(Actor *self)
{
    Model *effect;
    RocketData *data;
    signed char i;
    int limit;
    data = ROCKET_DATA(self);
    data->effectTime++;
    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            self->acceleration.y = 2;
            if (data->timer == 0) {
                effect = CreateStageModel();
                if (effect != 0) {
                    effect->flags = 1;
                    effect->type = 3;
                    effect->variant = 10;
                    effect->spawnFlags |= 2;
                    effect->position.components.y.parts.units = self->position.components.y.parts.units;
                    effect->position.components.x.parts.units =
                        self->position.components.x.parts.units + ((NEXT_RANDOM2() & 0xff) - 127);
                    effect->position.components.z.parts.units =
                        self->position.components.z.parts.units + ((NEXT_RANDOM2() & 0xff) - 127);
                    effect->spawn.settings.spawnSetting = 0;
                    effect->spawn.settings.spawnSetting2 = 0;
                    effect->spawn.values.spawnValue2 = 1;
                }
                data->timer = 6;
            } else {
                data->timer--;
            }
            return;
        case 1:
            limit = 128;
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, 0);
            if (self->velocity.y > -limit) {
                self->velocity.y -= self->acceleration.y;
            }
            if (data->timer == 0) {
                effect = CreateStageModel();
                if (effect != 0) {
                    effect->flags = 1;
                    effect->type = 3;
                    effect->variant = 0x1f;
                    effect->spawnFlags |= 2;
                    effect->position.components.y.parts.units = -768;
                    effect->position.components.x.parts.units = (NEXT_RANDOM2() & 0xff) - 199;
                    effect->position.components.z.parts.units = (NEXT_RANDOM2() & 0xff) - 279;
                    effect->spawn.settings.spawnSetting = 0;
                    effect->spawn.settings.spawnSetting2 = 0;
                    *(uint16_t *)&effect->spawn.values.spawnValue2 = 1;
                }
                data->timer = 8;
                data->secondTimer = 0;
            } else {
                data->timer--;
            }
            if (data->secondTimer == 8) {
                for (i = 8; i < 12; i++) {
                    effect = CreateStageModel();
                    if (effect != 0) {
                        effect->flags = 1;
                        effect->type = 3;
                        effect->variant = 0x23;
                        effect->spawnFlags |= 2;
                        effect->position.components.y.value = -WORLD_UNITS(768);
                        effect->position.components.x.value = -WORLD_UNITS(72);
                        effect->position.components.z.value = -WORLD_UNITS(152);
                        MovePositionAtHeading(&effect->position.coordinates, (i * 384) & ANGLE_MASK, 0, 0,
                                              -g_rocketRingRadii[data->ringRadiusIndex]);
                        effect->spawn.settings.spawnSetting = 0;
                        effect->spawn.settings.spawnSetting2 = 0;
                        effect->spawn.values.spawnValue2 = 1;
                    }
                }
                if (data->ringRadiusIndex <= 16) {
                    data->ringRadiusIndex++;
                }
            } else {
                data->secondTimer++;
            }
            return;
        case 2:
            if (self->subPhase == 0) {
                self->subPhase++;
                self->acceleration.y = 16;
                limit = 320;
            } else {
                limit = 320;
            }
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, 0);
            if (self->velocity.y > -limit) {
                self->velocity.y -= self->acceleration.y;
            }
            if (data->effectTime >= 900) {
                return;
            }
            if (data->timer == 0) {
                data->timer = 12;
                data->secondTimer = 0;
            } else {
                data->timer--;
            }
            if (data->effectTime < 200) {
                if (data->secondTimer == 12) {
                    for (i = 8; i < 12; i++) {
                        effect = CreateStageModel();
                        if (effect != 0) {
                            effect->flags = 1;
                            effect->type = 3;
                            effect->variant = 0x24;
                            effect->spawnFlags |= 2;
                            effect->position.components.y.value = -WORLD_UNITS(872);
                            effect->position.components.x.value = -WORLD_UNITS(72);
                            effect->position.components.z.value = -WORLD_UNITS(152);
                            MovePositionAtHeading(&effect->position.coordinates, (i * 384) & ANGLE_MASK, 0, 0,
                                                  -g_rocketRingRadii[data->ringRadiusIndex]);
                            effect->spawn.settings.spawnSetting = 0;
                            effect->spawn.settings.spawnSetting2 = 0;
                            effect->spawn.values.spawnValue2 = 1;
                        }
                    }
                    if (data->ringRadiusIndex <= 16) {
                        data->ringRadiusIndex++;
                    }
                } else {
                    data->secondTimer++;
                }
            } else {
                if (data->secondTimer == 12) {
                    for (i = 12; i < 18; i++) {
                        effect = CreateStageModel();
                        if (effect != 0) {
                            effect->flags = 1;
                            effect->spawnFlags |= 2;
                            effect->type = 3;
                            effect->variant = 0x24;
                            effect->position.components.y.value = -WORLD_UNITS(872);
                            effect->position.components.x.value = -WORLD_UNITS(72);
                            effect->position.components.z.value = -WORLD_UNITS(152);
                            MovePositionAtHeading(&effect->position.coordinates, (i << 8) & ANGLE_MASK, 0, 0,
                                                  -g_rocketRingRadii[data->ringRadiusIndex]);
                            effect->spawn.settings.spawnSetting = 0;
                            effect->spawn.settings.spawnSetting2 = 0;
                            effect->spawn.values.spawnValue2 = 1;
                        }
                    }
                    if (data->ringRadiusIndex <= 16) {
                        data->ringRadiusIndex++;
                    }
                } else {
                    data->secondTimer++;
                }
            }
            return;
    }
}

/* 0x800EA8D4 */
void Rocket_FlyAndExplode(Actor *self)
{
    ShortVector position;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Model *model;
    Unit *unit;
    RocketData *data = ROCKET_DATA(self);
    switch (self->phase) {
        case 0:
            self->velocity.y = -320;
            MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, -320, 0);
            data->secondTimer = 1;
            data->effectTime = 100;
            data->timer = 1;
            if ((data->linkedEffectsFlags & 1) == 0) {
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x67;
                    model->subtype = 0;
                    model->variant = 0;
                    model->statsRow = 0;
                    model->position.components.x.value = 0;
                    model->position.components.y.value = 0;
                    model->position.components.z.value = 0;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 0;
                    ROCKET_EXHAUST_DATA(model)->owner = self;
                    data->linked = model;
                }
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x67;
                    model->subtype = 0;
                    model->variant = 2;
                    model->statsRow = 0;
                    model->position.components.x.value = 0;
                    model->position.components.y.value = 0;
                    model->position.components.z.value = 0;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 0;
                    ROCKET_EXHAUST_DATA(model)->owner = self;
                    data->secondLinked = model;
                }
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x67;
                    model->subtype = 0;
                    model->variant = 1;
                    model->statsRow = 0;
                    model->position.components.x.value = 0;
                    model->position.components.y.value = 0;
                    model->position.components.z.value = 0;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 0;
                    ROCKET_EXHAUST_DATA(model)->owner = self;
                }
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x67;
                    model->subtype = 0;
                    model->variant = 3;
                    model->statsRow = 0;
                    model->position.components.x.value = 0;
                    model->position.components.y.value = 0;
                    model->position.components.z.value = 0;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 0;
                    ROCKET_EXHAUST_DATA(model)->owner = self;
                }
                data->linkedEffectsFlags |= 1;
            }
            break;
        case 1:
            if (data->effectTime > 80) {
                self->velocity.y = -320;
                MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, -320, 0);
                data->effectTime--;
            } else {
                self->phase++;
                data->effectTime = 100;
            }
            if ((g_frameCounter & 3) == 0) {
                unit = CreateCommonUnit();
                if (unit != 0) {
                    unit->flags = 1;
                    unit->type = 0;
                    unit->subtype = 0;
                    unit->variant = 0;
                    unit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                    position.x = unit->position.x =
                        self->position.components.x.parts.units + (((NEXT_RANDOM2() & 0x1ff) - 256) * 128 >> 8);
                    position.y = unit->position.y =
                        self->position.components.y.parts.units + (((NEXT_RANDOM2() & 0x1ff) - 256) * 128 >> 8);
                    position.z = unit->position.z =
                        self->position.components.z.parts.units + (((NEXT_RANDOM2() & 0x1ff) - 256) * 128 >> 8);
                    unit->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x7f) + 256;
                }
            }
            break;
        case 2:
            if (data->effectTime != 0) {
                data->effectTime--;
            } else {
                self->phase++;
            }
            if (data->secondTimer == 1) {
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 7;
                    model->variant = 0;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = self->position.components.x.parts.units;
                    model->position.components.y.parts.units = self->position.components.y.parts.units - 128;
                    model->position.components.z.parts.units = self->position.components.z.parts.units;
                    model->spawn.values.spawnValue = 768;
                    model->spawn.values.spawnValue2 = 0;
                }
                data->spotX = self->position.components.x.parts.units;
                data->spotY = self->position.components.y.parts.units;
                data->spotZ = self->position.components.z.parts.units;
                self->flags &= ~ENTITY_VISIBLE;
                data->linked->step = 2;
                data->secondLinked->step = 2;
                data->secondTimer--;
            } else if ((g_frameCounter & 7) == 0) {
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 7;
                    model->variant = 0;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = data->spotX + (NEXT_RANDOM2() & 0xff) - 127;
                    model->position.components.y.parts.units = data->spotY + (NEXT_RANDOM2() & 0xff) - 127;
                    model->position.components.z.parts.units = data->spotZ + (NEXT_RANDOM2() & 0xff) - 127;
                    model->spawn.values.spawnValue = 512;
                    model->spawn.values.spawnValue2 = 0;
                }
            }
            data->timer--;
            if ((data->timer & 7) == 0) {
                unit = CreateCommonUnit();
                if (unit != 0) {
                    unit->flags = 1;
                    unit->type = 0;
                    unit->subtype = 0;
                    unit->variant = 0;
                    unit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                    position.x = unit->position.x = data->spotX + (((NEXT_RANDOM2() & 0x1ff) - 256) * 384 >> 8);
                    position.y = unit->position.y = data->spotY + (((NEXT_RANDOM2() & 0x1ff) - 256) * 384 >> 8);
                    position.z = unit->position.z = data->spotZ + (((NEXT_RANDOM2() & 0x1ff) - 256) * 384 >> 8);
                    unit->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x7f) + 512;
                }
                if (data->effectTime < 80) {
                    model = CreateStageModel();
                    if (model != 0) {
                        model->flags = 1;
                        model->type = 3;
                        model->subtype = 0;
                        model->variant = 0x21;
                        model->position.components.x.value = (data->spotX + (NEXT_RANDOM2() & 0xff) - 127) << 16;
                        model->position.components.y.value = (data->spotY + (NEXT_RANDOM2() & 0xff) - 127) << 16;
                        model->position.components.z.value = (data->spotZ + (NEXT_RANDOM2() & 0xff) - 127) << 16;
                        model->spawn.settings.spawnSetting = 0;
                        model->spawn.settings.spawnSetting2 = 0;
                        model->spawn.values.spawnValue2 = 1;
                    }
                }
            }
            break;
        case 3:
            if ((g_frameCounter & 0xf) == 0) {
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 3;
                    model->subtype = 0;
                    model->variant = 0x21;
                    model->position.components.x.value = (data->spotX + (NEXT_RANDOM2() & 0xff) - 127) << 16;
                    model->position.components.y.value = (data->spotY + (NEXT_RANDOM2() & 0xff) - 127) << 16;
                    model->position.components.z.value = (data->spotZ + (NEXT_RANDOM2() & 0xff) - 127) << 16;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 1;
                }
            }
            break;
        case 4:
            break;
    }
}

/* 0x800EB070 */
void Rocket_DrawRandomAngleSprite(Actor *self)
{
    uint32_t positionZ;
    EffectSprite *packet;
    uint32_t angle;
    packet = (EffectSprite *)g_nextEffectPacket;
    ((EffectSprite *)g_nextEffectPacket)->colorCode = 0x2e808080;
    packet->xy = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                 self->position.components.x.parts.units & 0xffff;
    packet->uv0Clut = 0x7d1360e0;
    positionZ = (uint16_t)self->position.components.z.parts.units;
    packet->uv1Tpage = 0xf60ff;
    packet->z = positionZ;
    packet->uv2 = 0x7fe0;
    packet->uv3 = 0x7fff;
    NEXT_RANDOM2();
    angle = g_randomSeed & ANGLE_MASK;
    packet->sizeAngle = angle << 16 | 0xd0;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}

/* 0x800EB114 */
void Rocket_DrawRandomAngleSpriteAdditive(Actor *self)
{
    uint32_t positionZ;
    EffectSprite *packet;
    uint32_t angle;
    packet = (EffectSprite *)g_nextEffectPacket;
    ((EffectSprite *)g_nextEffectPacket)->colorCode = 0x2e808080;
    packet->xy = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                 self->position.components.x.parts.units & 0xffff;
    packet->uv0Clut = 0x7d1360e0;
    positionZ = (uint16_t)self->position.components.z.parts.units;
    packet->uv1Tpage = 0x2f60ff;
    packet->z = positionZ;
    packet->uv2 = 0x7fe0;
    packet->uv3 = 0x7fff;
    NEXT_RANDOM2();
    angle = g_randomSeed & ANGLE_MASK;
    packet->sizeAngle = angle << 16 | 0xd0;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}
