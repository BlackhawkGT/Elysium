#include "actor_animation_status.h"
#include "angles.h"
#include "audio_listener.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state_views.h"
#include "geetz_wingtip_trail_work.h"
#include "hangekal.h"
#include "indexed_entity_records.h"
#include "life_and_energy.h"
#include "map_cell_drawing.h"
#include "map_cell_grid.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_group.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "sharukurusu_states.h"
#include "sharukurusu_tarble.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800EF474 */
void Sharukurusu_ClawAttack(Actor *self)
{
    EntityPosition *selfPosition;
    int result;
    int playerDistance;
    uint16_t(*approachAngles)[2];
    uint32_t playerHeading;
    SharukurusuData *data = (SharukurusuData *)&self->data;
    switch (self->phase) {
        case 0:
            if ((data->status & SHARUKURUSU_FADING_IN) != 0) {
                self->animation = 5;
                self->phase = 3;
                return;
            }
            result = IsOffScreenAndFar(&self->position.coordinates, 0);
            if (result != 0) {
                self->animation = 5;
                self->phase = 3;
                return;
            }
            self->animation = 3;
            self->phase++;
            data->status |= SHARUKURUSU_CLAWS_ARMED;
            PlaySoundAt(SOUND_SHARUKURUSU_CLAWS, &self->position.coordinates);
            return;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                self->phase++;
                data->timer = 1;
                return;
            }
            break;
        case 2:
            if (data->timer == 0) {
                selfPosition = &self->position.coordinates;
                playerDistance = GetDistance3D(&g_player.position.coordinates, selfPosition);
                if (playerDistance > 1024) {
                    result = ShortestAngleDelta12((int)self->rotation.heading,
                                                  (int)GetHeadingTo(&g_player.position.coordinates, selfPosition));
                    self->spawn.settings.spawnSetting = 2;
                    self->step = 2;
                    self->phase = 0;
                    data->status &= ~SHARUKURUSU_CLAWS_ARMED;
                    data->timer = 0;
                    if (result >= 512) {
                        self->animation = 13;
                        self->step = 3;
                        return;
                    }
                    if (result <= -512) {
                        self->animation = 14;
                        self->step = 3;
                    }
                    return;
                } else if (playerDistance < 512) {
                    result = ShortestAngleDelta12((int)self->rotation.heading,
                                                  (int)GetHeadingTo(&g_player.position.coordinates, selfPosition));
                    self->phase = 0;
                    data->status &= ~SHARUKURUSU_CLAWS_ARMED;
                    if (result >= 512) {
                        self->animation = 13;
                        self->step = 3;
                        return;
                    }
                    if (result <= -512) {
                        self->animation = 14;
                        self->step = 3;
                    } else {
                        self->previousAnimation = ANIMATION_NONE;
                        playerHeading = GetHeadingTo(&g_player.position.coordinates, selfPosition);
                        TurnEntityToward((struct EntityBody *)self, playerHeading, 2047);
                    }
                    return;
                } else {
                    self->spawn.settings.spawnSetting = 1;
                    self->step = 1;
                    approachAngles = &g_sharukurusuCloseRangeApproachAngles;
                    self->phase = 0;
                    data->frameCount = 0;
                    self->spawn.values.spawnValue2 = (*approachAngles)[self->variant >> 4];
                    result = ShortestAngleDelta12((int)self->rotation.heading,
                                                  (int)GetHeadingTo(&g_player.position.coordinates, selfPosition));
                    data->status &= ~SHARUKURUSU_CLAWS_ARMED;
                    if (result >= 512) {
                        self->animation = 13;
                        self->step = 3;
                        return;
                    }
                }
                if (result <= -512) {
                    self->animation = 14;
                    self->step = 3;
                }
            } else {
                data->timer--;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 3;
                self->phase = 1;
                data->status |= SHARUKURUSU_CLAWS_ARMED;
            }
    }
}

/* 0x800EFFF8 */
uint32_t Sharukurusu_PickFacingAngle(Actor *self, short currentHeading)
{
    int linkedHeading;
    uint32_t headingBits;
    DirectionalHitRecord *hits = SHARUKURUSU_DATA(self)->hits;
    linkedHeading = hits->heading;
    headingBits = (uint16_t)hits->heading;
    if (((linkedHeading - currentHeading) + ANGLE_90 & ANGLE_MASK) < ANGLE_180) {
        return headingBits & ANGLE_MASK | 0x10000;
    }
    return linkedHeading + ANGLE_180 & ANGLE_MASK;
}

/* 0x800EEFF4 */
void Sharukurusu_TurnTowardPlayer(Actor *self)
{
    uint32_t playerHeading;
    SharukurusuData *data = SHARUKURUSU_DATA(self);
    if ((signed char)self->animationStatus >= 0) {
        playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        TurnEntityToward((struct EntityBody *)self, (uint32_t)playerHeading, 85);
        return;
    }
    data->status &= ~SHARUKURUSU_BOUNCED;
    self->step = self->spawn.settings.spawnSetting;
    self->phase = 0;
}

/* 0x800F019C */
void Sharukurusu_Variant1_Init(Actor *self)
{
    SharukurusuVariant1Data *data = SHARUKURUSU_VARIANT_1_DATA(self);
    int32_t modelAttached;
    modelAttached = AttachEntityModelDefault(self);
    if (modelAttached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    *(uint32_t *)&self->scale = 0x1800180;
    *(uint32_t *)&self->scale.z = 0x1800180;
    self->animation = 0;
    data->flags = 0;
    data->tintBlue = 1;
    data->tintGreen = 1;
    data->tintRed = 1;
    data->fadeTimer = 0;
    data->timer = 30;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    self->subPhase = 0;
    self->tint = ENTITY_TINT_NORMAL;
}

/* 0x800EE12C */
void Sharukurusu_Init(Actor *self)
{
    DirectionalHitRecord *hits;
    uint8_t maxLife;
    int modelAttached;
    SharukurusuData *data = (SharukurusuData *)&self->data;
    modelAttached = AttachEntityModelVariant(self, &g_sharukurusuModelVariants[self->statsRow]);
    if (modelAttached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    maxLife = g_entityStats[self->type][self->statsRow].life;
    self->maxLife = maxLife << 1;
    self->life = maxLife << 1;
    if (g_gameplayState.location.halfword == 0x0B4F) {
        ShowTopLifeGauge((struct EntityBody *)self, 1, 1, 0x2222aa);
    }
    data->armor = g_entityStats[self->type][self->statsRow].stunDamage;
    self->collisionShape = &g_sharukurusuCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    *(uint32_t *)&self->scale = 0x1800180;
    *(uint32_t *)&self->scale.z = 0x1800180;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->acceleration.y = 48;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    hits = (DirectionalHitRecord *)&((ModelPartGroup *)GetModelPartGroup(self, 2))->matrices[3];
    data->hits = hits;
    hits[0].record.flags = 0;
    hits[1].record.flags = 0;
    data->status = 0;
    data->timer = 0;
    data->signalBits = 0;
    data->fadeTimer = 0;
    data->frameCount = 0;
    data->unusedSurfaceWord = 0;
    self->spawn.values.spawnValue2 = g_sharukurusuApproachAngles[self->variant >> 4];
    data->tintBlue = 16;
    data->tintGreen = 16;
    data->tintRed = 16;
    self->phase = 0;
    self->state = 1;
    self->step = 1;
    self->tint = ENTITY_TINT_NORMAL;
}

/* 0x800EE2EC */
void Sharukurusu_RunStep(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    ShortVector bodyCenter;
    ShortVector onClaw;
    ShortVector clawPosition;
    /* Dead code - this stack space is never used. */
    uint8_t unusedAfter[8];
    HitRecord *hits;
    EntityStats *stats;
    SharukurusuData *data;
    int facing;
    data = SHARUKURUSU_DATA(self);
    hits = &data->hits->record;
    self->tint = data->tintRed | (data->tintGreen << 5) | (data->tintBlue << 10);
    data->signalBits = 0;
    if (!(data->status & SHARUKURUSU_IGNORES_HITS) && (hits->flags & HIT_FROM_PLAYER)) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -(hits->flags & HIT_DAMAGE)) != 0) {
            self->step = 9;
            self->subPhase = 0;
            data->status = (data->status | SHARUKURUSU_IGNORES_HITS | SHARUKURUSU_AIRBORNE) &
                           ~(SHARUKURUSU_FADING_OUT | SHARUKURUSU_FADING_IN);
            self->velocity.z = -288;
            self->velocity.y = -288;
            self->airborne = 1;
            facing = Sharukurusu_PickFacingAngle(self, self->rotation.heading);
            self->rotation.heading = facing & ANGLE_MASK;
            if ((facing & 0xffff0000) == 0) {
                self->animation = 8;
                self->phase = 0;
            } else {
                self->animation = 10;
                self->phase = 1;
            }
        } else if (self->step != 8 && data->armor < (hits->flags & HIT_DAMAGE)) {
            self->step = 8;
            data->status |= SHARUKURUSU_AIRBORNE;
            self->velocity.z = -288;
            self->velocity.y = -288;
            self->airborne = 1;
            facing = Sharukurusu_PickFacingAngle(self, self->rotation.heading);
            self->rotation.heading = facing & ANGLE_MASK;
            if ((facing & 0xffff0000) == 0) {
                self->animation = 8;
                self->phase = 0;
            } else {
                self->animation = 10;
                self->phase = 1;
            }
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
    }
    if (!(self->variant & 1)) {
        if (data->status & SHARUKURUSU_FADING_OUT) {
            Sharukurusu_FadeOut(self);
        } else if (data->status & SHARUKURUSU_FADING_IN) {
            Sharukurusu_FadeIn(self);
        }
    }
    g_sharukurusuSteps[self->step](self);
    if (self->animationEvents & 2) {
        PlaySoundAt(0x23e, &self->position.coordinates);
    } else if (self->animationEvents & 4) {
        PlaySoundAt(0x23f, &self->position.coordinates);
    }
    bodyCenter.x = self->position.components.x.parts.units;
    bodyCenter.y = self->position.components.y.parts.units - 200;
    bodyCenter.z = self->position.components.z.parts.units;
    hits->x = self->previousPosition.x.parts.units;
    hits->z = self->previousPosition.z.parts.units;
    hits->flags = 0;
    stats = &g_entityStats[self->type][self->statsRow];
    if (!(data->status & SHARUKURUSU_FADING_OUT) && !(data->status & SHARUKURUSU_FADING_IN) &&
        (self->flags & ENTITY_VISIBLE)) {
        if (!(data->status & SHARUKURUSU_HARMLESS)) {
            AddHitSphere(
                &bodyCenter.x, hits,
                (self->index << 24) |
                    (((stats->hitStrength << 9) | (HIT_RECORD_ATTACKER_DIRECTION | HIT_CLASS_ENEMY)) & 0x00ffffff) |
                    0x2d,
                stats->contactDamage | (HIT_BODY | HIT_KNOCKDOWN));
        } else {
            AddHitSphere(
                &bodyCenter.x, hits,
                (self->index << 24) |
                    (((stats->hitStrength << 9) | (HIT_RECORD_ATTACKER_DIRECTION | HIT_CLASS_ENEMY)) & 0x00ffffff) |
                    0x2d,
                stats->contactDamage | HIT_TOUCH);
        }
    }
    if (data->status & SHARUKURUSU_CLAWS_ARMED) {
        onClaw.x = 0;
        onClaw.y = 154;
        onClaw.z = -4;
        TransformPointByModelPart(self, 2, &onClaw, &clawPosition);
        if (!(data->status & SHARUKURUSU_HARMLESS)) {
            AddHitSphere(&clawPosition.x, hits + 2,
                         (self->index << 24) |
                             (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffff) | 0x14,
                         stats->attackDamage | (HIT_KNOCKDOWN | HIT_ARMOR | HIT_NO_DANGER_WARNING));
        } else {
            AddHitSphere(&clawPosition.x, hits + 2,
                         (self->index << 24) |
                             (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffff) | 0x14,
                         stats->attackDamage | HIT_TOUCH);
        }
        onClaw.x = 0;
        onClaw.y = 154;
        onClaw.z = -4;
        TransformPointByModelPart(self, 4, &onClaw, &clawPosition);
        if (!(data->status & SHARUKURUSU_HARMLESS)) {
            AddHitSphere(&clawPosition.x, hits + 2,
                         (self->index << 24) |
                             (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffff) | 0x14,
                         stats->attackDamage | (HIT_KNOCKDOWN | HIT_ARMOR | HIT_NO_DANGER_WARNING));
        } else {
            AddHitSphere(&clawPosition.x, hits + 2,
                         (self->index << 24) |
                             (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffff) | 0x14,
                         stats->attackDamage | HIT_TOUCH);
        }
    }
}

/* 0x800EED40 */
void Sharukurusu_ChargeAtPlayer(Actor *self)
{
    SharukurusuData *data;
    int playerDistance;
    int heading;
    int collision;
    EntityPosition *playerPosition;
    uint8_t contacts;
    signed char countdown;
    signed char behind;
    data = (SharukurusuData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 5;
            self->phase++;
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 2;
                self->velocity.z = -960;
                self->phase++;
                data->status |= SHARUKURUSU_CLAWS_ARMED;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            collision = Sharukurusu_MoveWithCollision(self);
            contacts = data->signalBits;
            if (contacts & 2) {
                self->step = 4;
                self->phase = 0;
                self->animation = 6;
                self->airborne = 1;
                data->status &= ~SHARUKURUSU_CLAWS_ARMED;
                return;
            }
            if (contacts & 1) {
                ReflectAnglesOnCollision(&self->rotation, collision);
                data->status |= SHARUKURUSU_BOUNCED;
                self->spawn.settings.spawnSetting2 = 10;
                return;
            }
            playerPosition = &g_player.position;
            playerDistance = GetDistance3D(playerPosition, &self->position.coordinates);
            if (playerDistance > 512) {
                if ((data->status & SHARUKURUSU_BOUNCED) == 0) {
                    if ((unsigned)GetDistance3D(playerPosition, &self->position.coordinates) < 768) {
                        heading = GetHeadingTo(playerPosition, &self->position.coordinates);
                        TurnEntityToward((struct EntityBody *)self, heading, 64);
                    } else {
                        heading = GetHeadingTo(playerPosition, &self->position.coordinates);
                        TurnEntityToward((struct EntityBody *)self, heading + self->spawn.values.spawnValue2 / 4, 64);
                    }
                    if (IsOffScreenAndFar(&self->position.coordinates, 0) != 0) {
                        if (++data->timer > 300 && (self->variant & 1) == 0) {
                            data->status |= SHARUKURUSU_FADING_OUT;
                        }
                    } else {
                        data->timer = 0;
                    }
                } else {
                    countdown = self->spawn.settings.spawnSetting2 - 1;
                    self->spawn.settings.spawnSetting2 = countdown;
                    if (countdown == 0) {
                        data->status ^= SHARUKURUSU_BOUNCED;
                    }
                }
            } else {
                behind = Sharukurusu_CheckPlayerBehind(self);
                if (behind != 0) {
                    self->step = 5;
                    self->phase = 0;
                    data->status &= ~SHARUKURUSU_BOUNCED;
                    return;
                }
                heading = GetHeadingTo(playerPosition, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 2047);
                if (playerDistance < 256) {
                    self->step = 4;
                    self->phase = 0;
                    self->animation = 6;
                    self->airborne = 1;
                    data->status &= ~SHARUKURUSU_CLAWS_ARMED;
                    return;
                }
            }
            break;
    }
}

/* 0x800EF320 */
void Sharukurusu_SkidToStop(Actor *self)
{
    SharukurusuData *data = SHARUKURUSU_DATA(self);
    switch ((uint8_t)self->phase) {
        case 0:
            self->animation = 4;
            self->phase++;
            data->timer = 20;
            self->acceleration.z = 48;
            PlaySoundAt(SOUND_SHARUKURUSU_SKID, &self->position.coordinates);
            break;
        case 1:
            if (data->timer != 0) {
                data->timer--;
                self->velocity.z += self->acceleration.z;
            } else {
                self->phase++;
            }
            break;
        case 2:
            data->status &= ~SHARUKURUSU_CLAWS_ARMED;
            if ((self->variant & 1) == 0) {
                self->step = 7;
                self->phase = 0;
                return;
            }
            self->step = 1;
            self->phase = 0;
            data->frameCount = 0;
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    Sharukurusu_MoveWithCollision(self);
    if ((data->signalBits & SHARUKURUSU_CONTACT_LEDGE) != 0) {
        self->step = 4;
        self->phase = 0;
        self->animation = 6;
        self->airborne = 1;
    }
}

/* 0x800EE9E4 */
void Sharukurusu_StalkPlayer(Actor *self)
{
    int collision;
    signed char offScreen;
    int playerDistance;
    int angle;
    SharukurusuData *data = (SharukurusuData *)&self->data;
    if (self->phase == 0) {
        self->animation = 1;
        self->phase++;
        self->velocity.z = -160;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    collision = Sharukurusu_MoveWithCollision(self);
    if ((data->signalBits & SHARUKURUSU_CONTACT_LEDGE) != 0) {
        self->step = 4;
        self->phase = 0;
        self->animation = 6;
        self->airborne = 1;
        return;
    }
    if ((data->signalBits & SHARUKURUSU_CONTACT_WALL) != 0) {
        ReflectAnglesOnCollision(&self->rotation, collision);
        data->timer = 60;
        data->status |= SHARUKURUSU_BOUNCED;
        return;
    }
    if ((data->status & SHARUKURUSU_BOUNCED) == 0) {
        if ((uint32_t)GetDistance3D(&g_player.position.coordinates, &self->position.coordinates) < 512) {
            angle = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, angle, 48);
        } else {
            angle = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, angle + self->spawn.values.spawnValue2, 48);
        }
    } else if (--data->timer == 0) {
        data->status ^= SHARUKURUSU_BOUNCED;
    }
    offScreen = IsOffScreenAndFar(&self->position.coordinates, 0);
    playerDistance = GetDistance3D(&g_player.position.coordinates, &self->position.coordinates);
    if (playerDistance > 1024 && offScreen == 0) {
        angle = ShortestAngleDelta12(self->rotation.heading,
                                     GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
        self->spawn.settings.spawnSetting = 2;
        self->step = 2;
        self->phase = 0;
        data->timer = 0;
        if ((self->flags & ENTITY_VISIBLE) == 0) {
            data->status |= SHARUKURUSU_FADING_IN;
        }
        data->status &= ~SHARUKURUSU_BOUNCED;
        if (angle >= ANGLE_45) {
            self->animation = 13;
            self->step = 3;
        } else if (angle <= -ANGLE_45) {
            self->animation = 14;
            self->step = 3;
        }
    } else if (playerDistance < 512) {
        angle = ShortestAngleDelta12(self->rotation.heading,
                                     GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
        if (angle < 128 && angle > -128) {
            self->spawn.settings.spawnSetting = 6;
            self->step = 6;
            self->phase = 0;
        }
        if ((self->flags & ENTITY_VISIBLE) == 0) {
            data->status |= SHARUKURUSU_FADING_IN;
        }
        data->status &= ~SHARUKURUSU_BOUNCED;
        if (angle >= ANGLE_45) {
            self->animation = 13;
            self->step = 3;
            self->spawn.settings.spawnSetting = 6;
        } else if (angle <= -ANGLE_45) {
            self->animation = 14;
            self->step = 3;
            self->spawn.settings.spawnSetting = 6;
        }
    } else if (offScreen != 0) {
        if (data->frameCount > 60) {
            if ((self->variant & 1) == 0) {
                data->status |= (SHARUKURUSU_FADING_OUT | SHARUKURUSU_TWO_SPOTS_ONLY);
            }
        } else {
            data->frameCount++;
        }
    } else {
        data->frameCount = 0;
    }
}

/* 0x800EF738 */
void Sharukurusu_RunOffAndFade(Actor *self)
{
    SharukurusuData *data = SHARUKURUSU_DATA(self);
    uint32_t collision;
    switch (self->phase) {
        case 0:
            NEXT_RANDOM2();
            if ((g_randomSeed & 1) != 0) {
                self->animation = 13;
                self->phase++;
            } else {
                self->animation = 14;
                self->phase++;
            }
            break;
        case 1:
            /* Both branches do the same thing. */
            if (self->animation == 13) {
                self->rotation.heading += 42;
            } else {
                self->rotation.heading += 42;
            }
            if ((signed char)self->animationStatus < 0) {
                self->phase++;
            }
            break;
        case 2:
            self->animation = 2;
            self->velocity.z = -960;
            self->phase++;
            data->timer = 10;
            break;
        case 3:
            if (data->timer != 0) {
                data->timer--;
            } else if ((self->variant & 1) == 0) {
                data->status |= SHARUKURUSU_FADING_OUT;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            collision = Sharukurusu_MoveWithCollision(self);
            if ((data->signalBits & SHARUKURUSU_CONTACT_LEDGE) != 0) {
                self->step = 4;
                self->phase = 0;
                self->animation = 6;
                self->airborne = 1;
            } else if ((data->signalBits & SHARUKURUSU_CONTACT_WALL) != 0) {
                ReflectAnglesOnCollision(&self->rotation, collision);
            }
            break;
    }
}

/* 0x800F2D10 */
void UpdateSharukurusu(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_sharukurusuStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 96, 192, 0);
    }
}

/* 0x800F00B0 */
void UpdateSharukurusu_Variant1(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_sharukurusuVariant1States[self->state](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 96, 192, 0);
    }
}

/* 0x800F02B8 */
void Sharukurusu_Variant1_FadeInAfterDelay(Actor *self)
{
    SharukurusuVariant1Data *data = SHARUKURUSU_VARIANT_1_DATA(self);
    switch (self->phase) {
        case 0:
            if (data->timer != 0) {
                data->timer--;
                return;
            }
            data->flags |= SHARUKURUSU_VARIANT_1_FADING_IN;
            self->animation = 5;
            self->phase++;
            break;
        case 1:
            if ((data->flags & SHARUKURUSU_VARIANT_1_FADING_IN) == 0) {
                self->animation = 0;
                self->phase++;
                return;
            }
            if ((signed char)self->animationStatus < 0) {
                self->animation = 0;
                return;
            }
            break;
        case 2:
            break;
    }
}

/* 0x800F0360 */
void Sharukurusu_Variant1_FadeIn(Actor *self)
{
    SharukurusuVariant1Data *data = SHARUKURUSU_VARIANT_1_DATA(self);
    switch (self->subPhase) {
        case 0:
            SetPrimaryMotionModeBits(self, 1, 1);
            self->flags |= ENTITY_VISIBLE;
            self->subPhase++;
            return;
        case 1:
            if (data->tintBlue >= 16) {
                data->tintBlue = 16;
                self->subPhase++;
                data->fadeTimer = 20;
            } else {
                data->tintBlue++;
            }
            return;
        case 2:
            if (data->fadeTimer != 0) {
                data->fadeTimer--;
                if (data->tintRed != 16) {
                    data->tintRed++;
                    data->tintGreen++;
                    return;
                }
            } else {
                SetPrimaryMotionModeBits(self, 0, 1);
                self->subPhase++;
                return;
            }
            break;
        case 3:
            self->subPhase = 0;
            data->flags &= ~SHARUKURUSU_VARIANT_1_FADING_IN;
    }
}

/* 0x800EE73C */
void Sharukurusu_ReappearNearPlayer(Actor *self)
{
    uint8_t maxSpot;
    signed char spotIndex;
    signed char tries;
    int spawnHeading;
    ResidualVector fromPlayer;
    uint16_t *cell;
    uint16_t *resurfaceApproachAngles;
    SharukurusuData *data = (SharukurusuData *)&self->data;
    switch (self->phase) {
        case 0:
            self->phase++;
            data->timer = 30;
            return;
        case 1:
            if (data->timer != 0) {
                data->timer--;
            } else {
                self->phase++;
            }
            return;
        case 2:
            tries = 0;
            maxSpot = (data->status & SHARUKURUSU_TWO_SPOTS_ONLY) ? 1 : 7;
            spotIndex = NEXT_RANDOM2() & maxSpot;
            do {
                spawnHeading = g_cameraState.rotation.angles.yaw + SHARUKURUSU_SURFACE_ANGLES[spotIndex] & ANGLE_MASK;
                self->rotation.heading = spawnHeading - ANGLE_180 & ANGLE_MASK;
                if (spotIndex < 3) {
                    fromPlayer = MakeHeadingVectorXZ(spawnHeading, 768);
                } else {
                    fromPlayer = MakeHeadingVectorXZ(spawnHeading, 256);
                }
                self->position.components.x.parts.units =
                    g_player.position.components.x.parts.units + (short)fromPlayer.x;
                self->position.components.z.parts.units =
                    g_player.position.components.z.parts.units + (short)fromPlayer.z;
                cell = (uint16_t *)(GetMapCellAtXZ(self->position.components.x.parts.units,
                                                   self->position.components.z.parts.units));
                if ((short)(cell != 0 ? *cell : 3) < 0 && (short)(*cell & 0x4000) != 0 && (short)(*cell & 0x400) == 0) {
                    break;
                }
                if (spotIndex > maxSpot) {
                    spotIndex = 0;
                } else {
                    spotIndex++;
                    tries++;
                    if (tries > maxSpot) {
                        data->timer = 30;
                        self->phase = 3;
                    }
                }
            } while (tries < maxSpot + 1);
            if (self->phase != 3) {
                self->position.components.y.parts.units = GetEntityFloorHeight(self);
                data->status = (data->status | SHARUKURUSU_FADING_IN) & ~SHARUKURUSU_TWO_SPOTS_ONLY;
                resurfaceApproachAngles = g_sharukurusuSurfaceData.resurfaceApproachAngles;
                self->spawn.values.spawnValue2 = resurfaceApproachAngles[self->variant >> 4];
                self->step = 1;
                self->phase = 0;
                data->frameCount = 0;
                data->unusedSurfaceWord = 0;
            }
            break;
        case 3:
            if (data->timer == 0) {
                self->phase = 0;
                return;
            }
            data->timer--;
            break;
    }
}

/* 0x800EFDA4 */
/* Sub-phase zero falls through into the color countdown. */
void Sharukurusu_FadeOut(Actor *self)
{
    SharukurusuData *data = SHARUKURUSU_DATA(self);
    switch (self->subPhase) {
        case 0:
            SetPrimaryMotionModeBits(self, 1, 1);
            self->subPhase++;
        case 1:
            if (data->tintRed != 1) {
                data->tintRed--;
                data->tintGreen--;
            } else {
                self->subPhase++;
            }
            return;
        case 2:
            if (data->tintBlue != 1) {
                data->tintBlue--;
            } else {
                self->subPhase++;
                self->flags ^= ENTITY_VISIBLE;
            }
            return;
        case 3:
            self->step = 0;
            self->phase = 0;
            self->subPhase = 0;
            self->animation = 0;
            data->status &= ~(SHARUKURUSU_AIRBORNE | SHARUKURUSU_FADING_OUT);
        default:
            return;
    }
}

/* 0x800EFEB8 */
void Sharukurusu_FadeIn(Actor *self)
{
    SharukurusuData *data = SHARUKURUSU_DATA(self);
    switch (self->subPhase) {
        case 0:
            SetPrimaryMotionModeBits(self, 1, 1);
            self->flags |= ENTITY_VISIBLE;
            self->subPhase++;
            return;
        case 1:
            if (data->tintBlue >= 16) {
                data->tintBlue = 16;
                self->subPhase++;
                data->fadeTimer = 20;
            } else {
                data->tintBlue++;
            }
            return;
        case 2:
            if (data->fadeTimer != 0) {
                data->fadeTimer--;
                if (data->tintRed != 16) {
                    data->tintRed++;
                    data->tintGreen++;
                    return;
                }
            } else {
                SetPrimaryMotionModeBits(self, 0, 1);
                self->subPhase++;
                return;
            }
            break;
        case 3:
            self->subPhase = 0;
            data->status &= ~SHARUKURUSU_FADING_IN;
    }
}

/* 0x800EF8E8 */
void Sharukurusu_KnockedBack(Actor *self)
{
    uint8_t phase;
    int moveHeading;
    SharukurusuData *data = (SharukurusuData *)&self->data;
    phase = self->phase;
    if (phase < 2) {
        moveHeading =
            (phase == 0 ? (uint16_t)self->rotation.heading + ANGLE_180 : (uint16_t)self->rotation.heading) & ANGLE_MASK;
        MovePositionAtHeading(&self->position.coordinates, moveHeading, 0, (int)self->velocity.y,
                              (int)self->velocity.z);
        self->velocity.y += self->acceleration.y;
        Sharukurusu_MoveWithCollision(self);
        if ((data->signalBits & SHARUKURUSU_CONTACT_WALL) != 0) {
            self->velocity.z = 0;
        }
        if ((data->signalBits & SHARUKURUSU_CONTACT_LANDED) != 0) {
            if (self->phase == 0) {
                self->animation = 9;
                self->phase = 2;
                return;
            }
            self->animation = 11;
            self->phase = 2;
            return;
        }
    } else if (phase < 3) {
        if ((signed char)self->animationStatus < 0) {
            self->animation = 12;
            self->phase++;
            data->status &= ~SHARUKURUSU_AIRBORNE;
            return;
        }
    } else if ((signed char)self->animationStatus < 0) {
        if ((self->variant & 1) == 0) {
            self->step = 7;
            self->phase = 0;
            return;
        }
        self->spawn.settings.spawnSetting = 1;
        self->step = 1;
        self->phase = 0;
        data->frameCount = 0;
    }
}

/* 0x80100990 */
uint16_t g_sharukurusuApproachAngles[2] = {
    0x200,
    0xFE00,
};

/* 0x801009C0 */
SharukurusuSurfaceData g_sharukurusuSurfaceData = {
    {
        0x800,
        0x900,
        0x700,
        0xA00,
        0x600,
        0x400,
        0xC00,
        0,
    },
    {
        0x200,
        0xFE00,
    },
};

/* 0x800EFCA4 */
uint32_t Sharukurusu_MoveWithCollision(Actor *self)
{
    int floorHeight;
    int collision;
    SharukurusuData *data = SHARUKURUSU_DATA(self);
    collision = 0;
    if (TestEntityMapCollision((EntityBody *)self) < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if (collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->signalBits |= SHARUKURUSU_CONTACT_WALL;
        }
    }
    floorHeight = GetEntityFloorHeight((EntityBody *)self);
    if ((data->status & SHARUKURUSU_AIRBORNE) == 0) {
        if ((int32_t)((uint32_t)floorHeight - (uint32_t)self->position.components.y.parts.units) > 32) {
            data->signalBits |= SHARUKURUSU_CONTACT_LEDGE;
            return collision;
        }
        self->position.components.y.parts.units = (short)floorHeight;
    } else if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)floorHeight;
        data->signalBits |= SHARUKURUSU_CONTACT_LANDED;
    }
    return collision;
}

/* 0x800F0234 */
void Sharukurusu_Variant1_RunStep(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[48];
    SharukurusuVariant1Data *data = SHARUKURUSU_VARIANT_1_DATA(self);
    self->tint = data->tintRed | (data->tintGreen << 5) | (data->tintBlue << 10);
    if (data->flags & SHARUKURUSU_VARIANT_1_FADING_IN) {
        Sharukurusu_Variant1_FadeIn(self);
    }
    g_sharukurusuVariant1Steps[self->step](self);
}

/* 0x800EF068 */
void Sharukurusu_JumpThenChooseMove(Actor *self)
{
    EntityPosition *selfPosition;
    SharukurusuData *data = (SharukurusuData *)&self->data;
    int playerDistance;
    int headingDelta;
    switch (self->phase) {
        case 0:
            if ((self->animationEvents & 1) != 0) {
                self->velocity.y = -768;
                self->velocity.z = -640;
                data->status |= SHARUKURUSU_AIRBORNE;
                self->phase++;
                PlaySoundAt(SOUND_SHARUKURUSU_JUMP, &self->position.coordinates);
            }
            break;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            Sharukurusu_MoveWithCollision(self);
            if ((data->signalBits & SHARUKURUSU_CONTACT_WALL) != 0) {
                self->velocity.z = 0;
            }
            if ((data->signalBits & SHARUKURUSU_CONTACT_LANDED) != 0) {
                self->animation = 7;
                data->status &= ~SHARUKURUSU_AIRBORNE;
                self->phase++;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                selfPosition = &self->position.coordinates;
                playerDistance = GetDistance3D(&g_player.position.coordinates, selfPosition);
                if (playerDistance > 1024) {
                    headingDelta = ShortestAngleDelta12(self->rotation.heading,
                                                        GetHeadingTo(&g_player.position.coordinates, selfPosition));
                    self->spawn.settings.spawnSetting = 2;
                    self->step = 2;
                    self->phase = 0;
                    data->timer = 0;
                    if ((self->flags & ENTITY_VISIBLE) == 0) {
                        data->status |= SHARUKURUSU_FADING_IN;
                    }
                    if (headingDelta >= ANGLE_45) {
                        self->animation = 13;
                        self->step = 3;
                    } else if (headingDelta <= -ANGLE_45) {
                        self->animation = 14;
                        self->step = 3;
                    }
                } else if (playerDistance < 512) {
                    headingDelta = ShortestAngleDelta12(self->rotation.heading,
                                                        GetHeadingTo(&g_player.position.coordinates, selfPosition));
                    self->spawn.settings.spawnSetting = 6;
                    self->step = 6;
                    self->phase = 0;
                    if ((self->flags & ENTITY_VISIBLE) == 0) {
                        data->status |= SHARUKURUSU_FADING_IN;
                    }
                    if (headingDelta >= ANGLE_45) {
                        self->animation = 13;
                        self->step = 3;
                    } else if (headingDelta <= -ANGLE_45) {
                        self->animation = 14;
                        self->step = 3;
                    }
                } else {
                    headingDelta = ShortestAngleDelta12(self->rotation.heading,
                                                        GetHeadingTo(&g_player.position.coordinates, selfPosition));
                    self->spawn.settings.spawnSetting = 1;
                    self->step = 1;
                    self->phase = 0;
                    data->frameCount = 0;
                    if ((self->flags & ENTITY_VISIBLE) == 0) {
                        data->status |= SHARUKURUSU_FADING_IN;
                    }
                    if (headingDelta >= ANGLE_45) {
                        self->animation = 13;
                        self->step = 3;
                    } else if (headingDelta <= -ANGLE_45) {
                        self->animation = 14;
                        self->step = 3;
                    }
                }
            }
            break;
    }
}

/* 0x800EFA48 */
void Sharukurusu_Die(Actor *self)
{
    uint8_t phase;
    EntityStats *stats;
    int moveHeading;
    SharukurusuData *data = (SharukurusuData *)&self->data;
    PartPosition *partPosition;
    Model *explosion;
    stats = g_entityStats[self->type] + self->statsRow;
    phase = self->phase;
    if (phase < 2) {
        moveHeading =
            (phase == 0 ? (uint16_t)self->rotation.heading + ANGLE_180 : (uint16_t)self->rotation.heading) & ANGLE_MASK;
        MovePositionAtHeading(&self->position.coordinates, moveHeading, 0, (int)self->velocity.y,
                              (int)self->velocity.z);
        self->velocity.y += self->acceleration.y;
        Sharukurusu_MoveWithCollision(self);
        if ((data->signalBits & SHARUKURUSU_CONTACT_WALL) != 0) {
            self->velocity.z = 0;
        }
        if ((data->signalBits & SHARUKURUSU_CONTACT_LANDED) != 0) {
            if (self->phase == 0) {
                self->animation = 9;
            } else {
                self->animation = 11;
            }
            self->phase = 2;
            return;
        }
    } else if (phase < 3) {
        if (((signed char)self->animationStatus < 0) && (self->subPhase == 0)) {
            data->timer = 30;
            self->phase++;
            self->subPhase++;
            partPosition = GetModelPartPosition(self, 0);
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 8;
                explosion->variant = 0;
                explosion->spawnFlags |= 2;
                explosion->position.components.x.parts.units = partPosition->x;
                explosion->position.components.y.parts.units = partPosition->y;
                explosion->position.components.z.parts.units = partPosition->z;
                explosion->spawn.values.spawnValue = 0x60;
                explosion->spawn.values.spawnValue2 = 0x3c;
                return;
            }
        }
    } else if (data->timer != 0) {
        if ((data->timer & 1) != 0) {
            self->tint = 0x421f;
        }
        data->timer--;
        if (data->timer < 30) {
            data->status |= SHARUKURUSU_HARMLESS;
            return;
        }
    } else {
        self->state = 2;
        CountEnemyDefeat();
        if (*(uint16_t *)&g_currentStage != 0xb4f) {
            DropPickups(&self->position.coordinates, (uint32_t)stats->dropTable);
        }
    }
}

/* 0x800F003C */
uint8_t Sharukurusu_CheckPlayerBehind(Actor *self)
{
    int heading;
    short playerAngle;
    short selfAngle;
    heading = GetHeadingTo(&self->position.coordinates, &g_playerEntity.position.coordinates);
    playerAngle = (heading - g_playerEntity.rotation.heading + ANGLE_45) & ANGLE_MASK;
    selfAngle = (heading - self->rotation.heading + ANGLE_225) & ANGLE_MASK;
    if (selfAngle <= ANGLE_90 && playerAngle <= ANGLE_90) {
        return 1;
    }
    return 0;
}
