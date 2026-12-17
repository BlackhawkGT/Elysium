#include "ps1_libgte.h"
#include "actor_animation_status.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_variant_dispatch.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fingerii.h"
#include "fingerii_abandoned_mine.h"
#include "fingerii_abandoned_mine_controller.h"
#include "fingerii_calbania_controller.h"
#include "fingerii_calbania_steps.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "position_math_functions.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "servbot_mole.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "world_map_work_view.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"
#include "zimmerman_variant1_steps.h"
#include "entity_dispatch.h"
#include "save_state_views.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"

/* 0x800EE67C */
uint32_t Fingerii_CheckPlayerLeftZone(Actor *self, FingeriiRisingData *data)
{
    int inZone;
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 3;
    }
    inZone = Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]);
    if (inZone == 0) {
        data->statusData.status = data->statusData.status & ~FINGERII_GLOW | FINGERII_GLOW_OFF;
        return 1;
    }
    return 0;
}

/* 0x800ED1A8 */
void Fingerii_InitFacingPlayer(Actor *self, FingeriiRisingData *data)
{
    int life;
    int floorHeight;
    uint32_t result;
    int playerHeading;
    result = AttachEntityModelVariant(self, ((uint8_t *)&g_fingeriiModelVariants) + self->statsRow);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life << 2;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_fingeriiCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight;
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    data->targetHeading = (short)playerHeading;
    data->homeHeading = self->rotation.heading;
    MarkEntityCell((uint32_t)self->index, 1);
    if (self->variant == 3) {
        data->statusData.status |= 8;
    }
}

/* 0x800ED2D8 */
void Fingerii_RunVariantState(Actor *self, FingeriiRisingData *data)
{
    ENTITY_HANDLER(self, g_fingeriiVariants, variant)(self, data);
}

/* 0x800EC0D0 */
void Fingerii_CalbaniaPlains_ThrowEnergyBalls(Actor *self)
{
    int distance;
    int dx;
    int dz;
    int nextStep;
    FingeriiData *data = FINGERII_DATA(self);
    Player *player;
    if (self->phase == 0) {
        *(volatile uint8_t *)(&self->phase) = 1;
        self->animation = 2;
        data->extra.timer = (uint16_t)data->action << 6;
    }
    if (((uint16_t)data->extra.timer & 0x3f) == 0) {
        data->statusData.status |= FINGERII_THROW;
    }
    *(volatile uint16_t *)&data->extra.timer = data->extra.timer - 1;
    player = &g_player;
    dx = (int)player->position.components.x.parts.units - (int)self->position.components.x.parts.units;
    dz = (int)player->position.components.z.parts.units - (int)self->position.components.z.parts.units;
    distance = SquareRoot0(dx * dx + dz * dz);
    if (((data->extra.timer == 0) || (3072 <= distance)) || (self->variant == 0 ? distance < 1024 : distance < 240)) {
        nextStep = 2;
        if (self->variant == 0)
            nextStep = 1;
        self->step = nextStep;
        ENTITY_RESET_PHASE(self);
        data->statusData.status |= FINGERII_RELEASE;
        data->action = 0;
    }
}

/* 0x800EC20C */
void Fingerii_CalbaniaPlains_Flinch(Actor *self)
{
    int nextStep;
    FingeriiData *data = FINGERII_DATA(self);
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 7;
        data->statusData.status |= FINGERII_GLOW_OFF | FINGERII_RELEASE;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        nextStep = 2;
        if (self->variant == 0)
            nextStep = 1;
        self->step = nextStep;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EC274 */
void Fingerii_CalbaniaPlains_SinkIntoGround(Actor *self)
{
    uint32_t zone;
    FingeriiData *data = FINGERII_DATA(self);
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 5;
        data->groundY = self->position.components.y.parts.units;
        data->statusData.status |= (FINGERII_STILL | FINGERII_INVULNERABLE | FINGERII_GLOW_OFF | FINGERII_RELEASE);
        data->extra.timer = 0;
        PlaySoundAt(SOUND_SINK_INTO_GROUND, &self->position.coordinates);
    }
    self->position.components.y.parts.units += 32;
    if (((uint16_t)data->extra.timer & 3) == 0) {
        zone = GetMapCellZone(&self->position.coordinates);
        SpawnSmokePuffVariant5At(self->position.components.x.parts.units, data->groundY,
                                 self->position.components.z.parts.units, zone);
        if (data->extra.timer == 0) {
            SpawnEffectUnitByKind(self->position.components.x.parts.units, data->groundY,
                                  self->position.components.z.parts.units, zone);
            SpawnEffectUnitByKind(self->position.components.x.parts.units, data->groundY,
                                  self->position.components.z.parts.units, zone);
        }
    }
    data->extra.timer++;
    if (512 <= (int)self->position.components.y.parts.units - (int)data->groundY) {
        RemoveActor(self);
    }
}

/* 0x800EC394 */
void Fingerii_CalbaniaPlains_ExplodeAndDropPickups(Actor *self)
{
    FingeriiData *data = FINGERII_DATA(self);
    Model *explosion;
    PartPosition *partPosition;
    EntityStats *stats;
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 7;
        data->statusData.status |= FINGERII_INVULNERABLE | FINGERII_GLOW_OFF | FINGERII_RELEASE;
        data->extra.timer = 0;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            partPosition = GetModelPartPosition(self, 0);
            explosion->position.components.x.parts.units = partPosition->x;
            explosion->position.components.y.parts.units = partPosition->y;
            explosion->position.components.z.parts.units = partPosition->z;
            explosion->spawn.values.spawnValue = 0x80;
            explosion->spawn.values.spawnValue2 = 0x10;
        }
    }
    self->tint = 0x421f;
    if (data->extra.timer == 15) {
        stats = g_entityStats[self->type];
        stats += self->statsRow;
        DropPickups(&self->position.coordinates, stats->dropTable);
        CountEnemyDefeat();
        RemoveActor(self);
        return;
    }
    data->extra.timer++;
}

/* 0x800EEAAC */
int Fingerii_GetDistanceToPlayer(Actor *self)
{
    Player *player = &g_player;
    int distance;
    int dx;
    int dz;
    dx = (int)player->position.components.x.parts.units - (int)self->position.components.x.parts.units;
    dz = (int)player->position.components.z.parts.units - (int)self->position.components.z.parts.units;
    distance = SquareRoot0(dx * dx + dz * dz);
    return distance;
}

/* 0x800EE81C */
uint32_t Fingerii_IsPlayerInZone(Actor *self, FingeriiRisingData *data, short *box)
{
    int distance;
    int localAngle;
    int localX;
    int localZ;
    distance = Fingerii_GetDistanceToPlayer(self);
    localAngle =
        ((int)GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) - (int16_t)data->homeHeading) &
        ANGLE_MASK;
    localX = rcossin_tbl[(localAngle & ANGLE_MASK) * 2] * distance >> 12;
    localZ = *(rcossin_tbl + (localAngle & ANGLE_MASK) * 2 + 1) * distance >> 12;
    if (localX > box[0] && localX < box[2] && localZ > box[1] && localZ < box[3]) {
        return 1;
    }
    return 0;
}

/* 0x800ED314 */
void Fingerii_DieAndDropPickups(Actor *self, FingeriiRisingData *data)
{
    Model *explosion;
    PartPosition *partPosition;
    EntityStats *stats;
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 7;
        data->statusData.status |= (FINGERII_INVULNERABLE | FINGERII_GLOW_OFF | FINGERII_RELEASE);
        data->extra.timer = 0;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            partPosition = GetModelPartPosition(self, 0);
            explosion->position.components.x.parts.units = partPosition->x;
            explosion->position.components.y.parts.units = partPosition->y;
            explosion->position.components.z.parts.units = partPosition->z;
            explosion->spawn.values.spawnValue = 0x80;
            explosion->spawn.values.spawnValue2 = 0x10;
        }
    }
    self->tint = 0x421f;
    if (data->extra.timer == 15) {
        stats = g_entityStats[self->type] + self->statsRow;
        DropPickups(&self->position.coordinates, stats->dropTable);
        CountEnemyDefeat();
        RemoveActor(self);
        return;
    }
    data->extra.timer++;
}

/* 0x800ECFC0 */
void UpdateFingerii(Actor *self)
{
    FingeriiRisingData *data;
    int floorHeight;
    data = (FingeriiRisingData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->previousAnimation = self->animation;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_fingeriiStates[self->state](self, data);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (TestEntityMapCollision(self) < 0) {
        data->mapCollision = MoveEntityWithMapCollision((struct EntityBody *)self);
    } else {
        data->mapCollision = 0;
    }
    floorHeight = GetEntityFloorHeight(self);
    if (self->position.components.y.parts.units < floorHeight - 32) {
        self->velocity.y += 3;
        self->position.components.y.parts.units += self->velocity.y;
        if (self->position.components.y.parts.units > floorHeight - 32) {
            self->position.components.y.parts.units = (short)floorHeight;
            self->velocity.y = 0;
        }
    } else {
        self->position.components.y.parts.units = (short)floorHeight;
        self->velocity.y = 0;
    }
    Fingerii_TakeDamage(self, data);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    } else {
        StepPrimaryAnimation(self);
    }
    Fingerii_UpdatePartEffects(self, data);
    AddShadow((struct EntityBody *)self, 64, 256, 0);
    switch (self->animation) {
        case 0:
            if ((signed char)self->animationPose == 15 || (signed char)self->animationPose == 31) {
                PlaySoundAt(SOUND_FINGERII_STEP, &self->position.coordinates);
            }
            break;
        case 4:
            if ((signed char)self->animationPose == 3 || (signed char)self->animationPose == 9) {
                PlaySoundAt(SOUND_FINGERII_STEP, &self->position.coordinates);
            }
            break;
    }
}

/* 0x800EC4C8 */
void Fingerii_CalbaniaPlains_UpdatePartEffects(Actor *self)
{
    FingeriiData *data = FINGERII_DATA(self);
    Unit *chargeUnit;
    SceneObject *ballObject;
    PartPosition *partPosition;
    EntityBody *chargeEffect;
    EntityBody *ball;
    uint32_t holdTime;
    if (data->chargeEffect == 0) {
        if ((data->statusData.status & FINGERII_GLOW) != 0) {
            chargeUnit = CreateStageUnit();
            if (chargeUnit != 0) {
                partPosition = GetModelPartPosition(self, 0);
                chargeUnit->flags = 3;
                chargeUnit->spawnFlags |= 6;
                chargeUnit->type = 4;
                chargeUnit->subtype = 0;
                chargeUnit->variant = 0;
                chargeUnit->spawn.settings.spawnSetting = 1;
                chargeUnit->position.x = partPosition->x;
                chargeUnit->position.y = partPosition->y;
                chargeUnit->position.z = partPosition->z;
                *(uint16_t *)&chargeUnit->extra.damage =
                    (uint16_t)g_entityStats[self->type][self->statsRow].attackDamage << 2;
                HIT_RECORD_DATA(chargeUnit)->flags = 0;
                chargeUnit->data.words[1] = 0;
                data->chargeEffect = chargeUnit->index;
                g_attackClaimFlagsStorage.frames.current |= 2;
            }
        }
    } else {
        if ((data->statusData.status & FINGERII_GLOW_OFF) != 0) {
            data->chargeEffect = 0;
        } else {
            chargeEffect = GetEntityByHandle((uint32_t)data->chargeEffect);
            if (chargeEffect != 0) {
                partPosition = GetModelPartPosition(self, 0);
                chargeEffect->spawn.settings.spawnSetting = 1;
                chargeEffect->position.components.x.parts.fraction = partPosition->x;
                chargeEffect->position.components.x.parts.units = partPosition->y;
                chargeEffect->position.components.y.parts.fraction = partPosition->z;
            }
            g_attackClaimFlagsStorage.frames.current |= 2;
        }
    }
    if (data->ball == 0) {
        if ((data->statusData.status & FINGERII_THROW) != 0) {
            data->ball = 0;
            ballObject = CreateStageObject();
            if (ballObject != 0) {
                partPosition = GetModelPartPosition(self, 1);
                ballObject->flags = 3;
                ballObject->spawnFlags |= 2;
                ballObject->type = 4;
                ballObject->subtype = 0;
                ballObject->variant = self->spawn.settings.spawnSetting4;
                ballObject->spawn.settings.spawnSetting = g_entityStats[self->type][self->statsRow].shotDamage << 1;
                ballObject->spawn.settings.spawnSetting2 = 1;
                ballObject->spawn.settings.spawnSetting3 = 0;
                ballObject->spawn.settings.spawnSetting4 = (NEXT_RANDOM2() & 1) + 1;
                ballObject->position.components.x.value = (int)partPosition->x << 16;
                ballObject->position.components.y.value = (partPosition->y - 80) * 0x10000;
                ballObject->position.components.z.value = (int)partPosition->z << 16;
                *(uint32_t *)&ballObject->data = *(uint32_t *)(*(uint8_t **)&self->meshTextures + 4) | 0x20;
                data->ball = ballObject->index;
                data->ballHoldTime = 32;
            }
        }
    } else {
        ball = GetEntityByHandle((uint32_t)data->ball);
        if ((((ball != 0) && ((ball->flags & 1) != 0)) && (ball->type == 4)) &&
            ((ball->state == 1 && ((data->statusData.status & FINGERII_RELEASE) == 0)))) {
            partPosition = GetModelPartPosition(self, 1);
            ball->step = 1;
            ball->position.components.x.value = (int)partPosition->x << 16;
            ball->position.components.y.value = (partPosition->y - 80) * 0x10000;
            ball->position.components.z.value = (int)partPosition->z << 16;
            holdTime = (uint8_t)data->ballHoldTime;
            if (holdTime != 0) {
                data->ballHoldTime = holdTime - 1;
            } else {
                data->ball = 0;
                data->ballHoldTime = 0;
            }
        } else {
            data->ball = 0;
            data->ballHoldTime = 0;
        }
    }
    data->statusData.status &= ~(FINGERII_GLOW | FINGERII_GLOW_OFF | FINGERII_THROW | FINGERII_RELEASE);
}

/* 0x800EDF74 */
void Fingerii_RunVariantState_WalkTowardPlayer(Actor *self, FingeriiRisingData *data)
{
    int step;
    int targetHeading;
    uint32_t result;
    EntityBody *linkedEntity;
    int flankHeading;
    int playerHeading;
    step = self->step;
    switch (step) {
        case 0:
            if (self->phase == 0) {
                ENTITY_START_PHASE(self, 1);
                self->animation = 0;
                data->extra.timer = 0;
            }
            if (data->turnTime == 0) {
                playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                data->targetHeading = playerHeading;
            }
            Fingerii_TurnToDirectionAndMove(self, data);
            data->homeHeading = self->rotation.heading;
            result = Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]);
            if ((result != 0) &&
                (((g_gameplayState.attackClaimFlags.frames.current | g_gameplayState.attackClaimFlags.frames.previous) &
                  2) == 0)) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                data->statusData.status |= FINGERII_GLOW;
            } else {
                result = FindEntityInNearbyCells((EntityBody *)self, &data->nearbyLink, 1);
                if (result != 0) {
                    self->step = 1;
                    ENTITY_RESET_PHASE(self);
                }
            }
            data->extra.timer++;
            break;
        case 1:
            if (self->phase == 0) {
                ChooseRelativeMoveDirection(self, &data->nearbyLink);
                ENTITY_START_PHASE(self, 1);
            }
            linkedEntity = (EntityBody *)GetEntityFromLink((uint32_t)data->nearbyLink);
            if (data->turnTime == 0) {
                if ((data->nearbyLink & RELATIVE_MOVE_FLANK) != 0) {
                    flankHeading = GetFlankHeading(self, linkedEntity, &data->nearbyLink, 320);
                    targetHeading = flankHeading & ANGLE_MASK;
                } else {
                    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    targetHeading = playerHeading;
                }
                data->targetHeading = targetHeading;
            }
            Fingerii_TurnToDirectionAndMove(self, data);
            data->homeHeading = self->rotation.heading;
            if (((signed char)linkedEntity->flags == 0) ||
                (((int16_t)(uint16_t)self->position.components.x.parts.units >> 7) !=
                 ((int16_t)(uint16_t)linkedEntity->position.components.x.parts.units >> 7)) ||
                (((int16_t)(uint16_t)self->position.components.z.parts.units >> 7) !=
                 ((int16_t)(uint16_t)linkedEntity->position.components.z.parts.units >> 7))) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            result = Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]);
            if ((result != 0) &&
                (((g_gameplayState.attackClaimFlags.frames.current | g_gameplayState.attackClaimFlags.frames.previous) &
                  2) == 0)) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                data->statusData.status |= FINGERII_GLOW;
            }
            data->extra.timer++;
            break;
        case 2:
            result = Fingerii_CheckPlayerLeftZone(self, data);
            if (result == 0) {
                return;
            }
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            break;
        default:
            result = Fingerii_PlayAnimation7(self, data);
            if (result == 0) {
                return;
            }
            self->step = 0;
            ENTITY_RESET_PHASE(self);
    }
}

/* 0x80100B78 */
CollisionShape g_fingeriiCollisionShape = { -64, 64, -512, 0, -64, 64 };

/* 0x800EBD2C */
void Fingerii_CalbaniaPlains_WalkTowardPlayer(Actor *self)
{
    uint16_t targetHeading;
    union {
        unsigned int index;
        EntityBody *body;
    } linkedEntity;
    int distance;
    int dx;
    int dz;
    uint32_t playerHeading;
    FingeriiData *data = FINGERII_DATA(self);
    switch (self->phase) {
        case 0:
            self->phase = 1;
            self->subPhase = 0;
            self->animation = 0;
            data->extra.timer = 0;
        case 1:
            if (data->turnTime == 0) {
                playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                data->targetHeading = playerHeading;
            }
            Fingerii_CalbaniaPlains_TurnAwayFromWalls(self);
            linkedEntity.index = FindEntityInNearbyCells((EntityBody *)self, &data->flankLinkData.flankLink, 1);
            if (linkedEntity.index != 0) {
                self->phase = 2;
                self->subPhase = 0;
            }
            break;
        case 2:
            if (self->subPhase == 0) {
                ChooseRelativeMoveDirection(self, &data->flankLinkData.flankLink);
                self->subPhase = 1;
            }
            linkedEntity.body = (EntityBody *)GetEntityFromLink(data->flankLinkData.flankLink);
            if (data->turnTime == 0) {
                if ((data->flankLinkData.flankLink & RELATIVE_MOVE_FLANK) != 0) {
                    targetHeading =
                        GetFlankHeading(self, linkedEntity.body, &data->flankLinkData.flankLink, 320) & ANGLE_MASK;
                } else {
                    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    targetHeading = playerHeading;
                }
                data->targetHeading = targetHeading;
            }
            if ((signed char)linkedEntity.body->flags == 0 ||
                (self->position.components.x.parts.units >> 7) !=
                    (linkedEntity.body->position.components.x.parts.units >> 7) ||
                (self->position.components.z.parts.units >> 7) !=
                    (linkedEntity.body->position.components.z.parts.units >> 7)) {
                self->phase = 1;
                self->subPhase = 0;
            }
            Fingerii_CalbaniaPlains_TurnAwayFromWalls(self);
            break;
    }
    ++data->extra.timer;
    dx = g_player.position.components.x.parts.units - self->position.components.x.parts.units;
    dz = g_player.position.components.z.parts.units - self->position.components.z.parts.units;
    distance = SquareRoot0(dx * dx + dz * dz);
    if (self->variant == 1 && distance >= 3072) {
        ENTITY_START_STATE(self, 2);
        self->step = 0;
        return;
    }
    if (distance < 240 &&
        ((g_gameplayState.attackClaimFlags.frames.current | g_gameplayState.attackClaimFlags.frames.previous) & 2) ==
            0) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        data->statusData.status |= FINGERII_GLOW;
        return;
    }
    if ((data->extra.timer & 0xf) == 0 && Fingerii_RollRandomAction(self) != 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EBFB8 */
void Fingerii_CalbaniaPlains_GlowWhilePlayerNear(Actor *self)
{
    int timer;
    uint32_t distance;
    int dx;
    int dz;
    FingeriiData *data = FINGERII_DATA(self);
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 3;
        timer = 30;
        if (self->variant == 0) {
            timer = 90;
        }
        data->extra.timer = timer;
    }
    if (data->extra.timer == 0) {
        dx = g_player.position.components.x.parts.units - self->position.components.x.parts.units;
        dz = g_player.position.components.z.parts.units - self->position.components.z.parts.units;
        distance = SquareRoot0(dx * dx + dz * dz);
        if ((int)distance >= (self->variant == 0 ? 1024 : 240)) {
            self->step = self->variant == 0 ? 1 : 2;
            ENTITY_RESET_PHASE(self);
            data->statusData.status = data->statusData.status & ~FINGERII_GLOW | FINGERII_GLOW_OFF;
        }
    } else {
        data->extra.timer--;
    }
}

/* 0x800EB8AC */
void Fingerii_CalbaniaPlains_Init(Actor *self)
{
    int life;
    uint32_t playerHeading;
    FingeriiData *data = FINGERII_DATA(self);
    if (AttachEntityModelVariant(self, &g_fingeriiCalbaniaPlainsModelVariants[self->statsRow]) == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
    /* Both variants start the same way. */
    if (self->variant == 0) {
        self->step = 0;
        self->animation = 6;
        data->groundY = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = data->groundY + 512;
        playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        self->rotation.heading = playerHeading;
        data->statusData.status |= FINGERII_STILL | FINGERII_INVULNERABLE;
    } else {
        self->step = 0;
        self->animation = 6;
        data->groundY = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = data->groundY + 512;
        playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        self->rotation.heading = playerHeading;
        data->statusData.status |= FINGERII_STILL | FINGERII_INVULNERABLE;
    }
    self->previousAnimation = ANIMATION_NONE;
    life = g_entityStats[self->type][self->statsRow].life << 2;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_fingeriiCalbaniaPlainsCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    data->targetHeading = playerHeading;
    MarkEntityCell(self->index, 1);
}

extern ActorFunc g_fingeriiCalbaniaPlainsSteps[];

/* 0x800EB9E4 */
void Fingerii_CalbaniaPlains_RunStep(Actor *self)
{
    ENTITY_HANDLER(self, g_fingeriiCalbaniaPlainsSteps, step)(self);
}

extern ActorFunc g_fingeriiCalbaniaPlainsExitSteps[];

/* 0x800EBA20 */
void Fingerii_CalbaniaPlains_RunExitStep(Actor *self)
{
    ENTITY_HANDLER(self, g_fingeriiCalbaniaPlainsExitSteps, step)(self);
}
