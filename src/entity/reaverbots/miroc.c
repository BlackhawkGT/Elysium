#include "angles.h"
#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "hangekal.h"
#include "hit_record.h"
#include "main_flow_functions.h"
#include "menu_data.h"
#include "message_window_views.h"
#include "minimap_runtime_state.h"
#include "miroc_states.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "puurian_harin_miroc.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "roll.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"

/* 0x800F53CC */
void Miroc_FallToFloor(Actor *self)
{
    MirocData *data = MIROC_DATA(self);
    int landed;
    switch (self->phase) {
        case 0:
            data->status = 0x4d;
            self->phase = 1;
            self->animation = 0;
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            self->acceleration.y = 64;
        case 1:
            landed = Sukaritt_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F5238 */
void Miroc_KnockedBack(Actor *self)
{
    int landed;
    MirocData *data = MIROC_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x42;
            ENTITY_START_PHASE(self, 1);
            self->animation = 3;
            self->rotation.heading = data->targetHeading;
            self->airborne = 1;
            self->velocity.x = 0;
            self->velocity.z = -76;
            self->velocity.y = -1749;
            self->acceleration.y = 583;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            if (0 > self->life) {
                data->status |= MIROC_NO_FALL;
            } else {
                data->status &= ~MIROC_NO_FALL;
            }
            return;
        case 1:
            landed = Sukaritt_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                ENTITY_START_PHASE(self, 2);
                self->airborne = 0;
                self->animation = 4;
                data->extra.timer = 5;
                return;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                if (self->life < 0) {
                    ENTITY_START_STATE(self, 3);
                    return;
                }
                data->extra.timer--;
                if (data->extra.timer == 0) {
                    ENTITY_START_PHASE(self, 3);
                    self->animation = 5;
                    return;
                }
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F4B50 */
void Miroc_WaitForPlayer(Actor *self)
{
    int wakeDistance;
    int rangeSetting;
    int playerDistance;
    MirocData *data = MIROC_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        ENTITY_START_PHASE(self, 1);
        self->animation = 0;
    }
    wakeDistance = 1000;
    rangeSetting = (signed char)self->spawn.settings.spawnSetting3;
    if (rangeSetting != 0) {
        wakeDistance = rangeSetting * 256;
    }
    if ((data->wanderTimer < 0) && (self->variant == 0)) {
        ENTITY_START_STATE(self, 4);
    }
    playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if (playerDistance < wakeDistance) {
        if ((signed char)self->spawn.settings.spawnSetting == 0) {
            self->step = 1;
        } else {
            self->step = 5;
        }
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F563C */
void Miroc_Vanish(Actor *self)
{
    uint8_t phase;
    Model *effect;
    int value;
    int16_t *xOffset, *zOffset;
    MirocData *data = MIROC_DATA(self);
    phase = self->phase;
    switch (phase) {
        case 0:
            data->status = 0xb;
            self->phase = 1;
            self->animation = 0;
            data->extra.timer = 15;
        case 1:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                data->status |= MIROC_NO_LOCK_ON;
                value = 0;
                zOffset = g_mirocVanishSpotsZ;
                xOffset = g_mirocVanishSpotsX;
                do {
                    effect = CreateStageModel();
                    if (effect != 0) {
                        effect->flags = 1;
                        effect->type = 3;
                        effect->variant = 10;
                        effect->spawnFlags |= 2;
                        effect->position.components.x.parts.units = self->position.components.x.parts.units + *xOffset;
                        effect->position.components.y.parts.units = self->position.components.y.parts.units - 50;
                        effect->position.components.z.parts.units = self->position.components.z.parts.units + *zOffset;
                        effect->spawn.settings.spawnSetting = 0;
                        effect->spawn.settings.spawnSetting2 = 0;
                        effect->spawn.values.spawnValue2 = 10;
                    }
                    ++zOffset;
                    ++value;
                    ++xOffset;
                } while (value < 3);
                self->phase = 2;
                data->extra.timer = 16;
                SetPrimaryMotionModeBits(self, 1, 0);
                PlaySoundAt(SOUND_MIROC_VANISH, &self->position.coordinates);
            }
            break;
        case 2:
            data->extra.timer--;
            value = data->extra.timer;
            if (value == 0) {
                RemoveActor(self);
            }
            self->tint = ((uint32_t)value | ((uint32_t)value << 5)) | ((uint32_t)value << 10);
            break;
    }
}

/* 0x800F597C */
void Miroc_FallAndRecover(Actor *self)
{
    int landed;
    MirocData *data = MIROC_DATA(self);
    if (((data->hit.flags & HIT_BODY) != 0) &&
        (self->rotation.heading = self->rotation.heading + ANGLE_180, 0 <= (short)self->life)) {
        self->life = -1;
        data->status |= MIROC_NO_HIT_SPHERE;
    }
    switch (self->subPhase) {
        case 0:
            self->subPhase++;
            data->extra.timer = 9;
            self->animation = 10;
        case 1:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->animation = 11;
                self->subPhase++;
            }
            break;
        case 2:
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_STATE(self, 0x101);
            }
            break;
    }
    landed = Sukaritt_FallAndBounce(self, (int)self->rotation.heading + ANGLE_180);
    if (landed != 0) {
        self->subPhase = 3;
        self->airborne = 0;
        self->velocity.y = 0;
        self->velocity.z = 0;
        self->animation = 12;
        data->status &= ~MIROC_BOUNCES;
    }
    Miroc_MoveWithCollision(self);
}

/* 0x800F4E38 */
void Miroc_LeapAtPlayer(Actor *self)
{
    int landed;
    MirocData *data = MIROC_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            ENTITY_START_PHASE(self, 1);
            self->animation = 6;
            return;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 2);
                self->airborne = 1;
                self->animation = 7;
                self->velocity.x = 0;
                self->velocity.y = -384;
                self->velocity.z = -512;
                self->acceleration.y = 64;
                data->status |= MIROC_BOUNCES;
                PlaySoundAt(SOUND_MIROC_JUMP, &self->position.coordinates);
            }
            TurnEntityToward((struct EntityBody *)self, (int)data->targetHeading, 64);
            return;
        case 2:
            landed = Sukaritt_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                ENTITY_START_PHASE(self, 3);
                self->airborne = 0;
                self->animation = 12;
                self->velocity.y = 0;
                self->velocity.z = 0;
                data->status &= ~MIROC_BOUNCES;
                return;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_STATE(self, 0x101);
                data->attackCooldown = -106;
            }
    }
}

/* 0x800F5B54 */
uint32_t Miroc_MoveWithCollision(Actor *self)
{
    int floorHeight;
    uint32_t collision;
    MirocData *data = MIROC_DATA(self);
    collision = 0;
    data->contact = 0;
    floorHeight = TestEntityMapCollision(self);
    if (floorHeight < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        self->mapCollision = collision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= 1;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= 2;
        }
        if ((data->status & MIROC_BOUNCES) != 0) {
            floorHeight = ReflectAnglesOnCollision(&self->rotation, collision);
            if (floorHeight != 0) {
                data->contact |= 4;
            }
        }
    }
    floorHeight = GetEntityFloorHeight(self);
    if ((signed char)self->airborne == 0) {
        if (16 < floorHeight - self->position.components.y.parts.units) {
            data->contact |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)floorHeight;
        return 0;
    }
    if (((data->status & MIROC_BOUNCES) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)floorHeight;
        data->contact |= 4;
    }
    return 0;
}

/* 0x800F5188 */
void Miroc_TurnAfterWallHit(Actor *self)
{
    int random;
    uint32_t coinFlip;
    MirocData *data = MIROC_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        ENTITY_START_PHASE(self, 1);
        self->animation = 1;
        random = rand();
        data->extra.timer = ((uint16_t)random & 7) + 4;
        self->headPitchData.turnStep = 256;
        coinFlip = rand();
        if ((coinFlip & 1) != 0) {
            self->headPitchData.turnStep = -256;
        }
    }
    data->extra.timer--;
    if (data->extra.timer == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    self->rotation.heading += self->headPitchData.turnStep;
}

/* 0x800F4968 */
void Miroc_RunStep(Actor *self)
{
    int result;
    uint32_t lifted;
    int playerDistance;
    MirocData *data = MIROC_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    if (self->variant == 0) {
        if ((self->step != 0) && ((signed char)self->spawn.settings.spawnSetting == 0)) {
            data->wanderTimer--;
        }
    } else {
        if (data->attackCooldown != 0) {
            data->attackCooldown--;
        }
        if (self->step != 0) {
            playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
            if (playerDistance < 1500) {
                data->wanderTimer--;
            }
            result = IsOffScreenAndFar(&self->position.coordinates, 512);
            if (result != 0) {
                data->restTimer--;
            }
        } else {
            data->wanderTimer = 120;
            data->restTimer = 150;
        }
    }
    g_mirocSteps[self->step](self);
    if ((data->status & MIROC_IGNORES_HITS) == 0) {
        Miroc_TakeDamage(self);
    }
    result = Miroc_MoveWithCollision(self);
    if (result != 0) {
        if ((data->status & MIROC_NO_FALL) == 0) {
            self->step = 2;
            self->airborne = 1;
            ENTITY_RESET_PHASE(self);
        }
    } else {
        if ((data->status & MIROC_IGNORES_WALLS) == 0 && (signed char)self->airborne == 0 && (data->contact & 3) != 0) {
            self->step = 7;
            ENTITY_RESET_PHASE(self);
        }
    }
    lifted = TryPlayerLiftEntity(self, 0);
    if (lifted != 0) {
        ENTITY_START_STATE(self, 2);
        data->status |= MIROC_NO_HIT_SPHERE;
        self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    }
}

/* 0x800F585C */
/* The release helper fills one complete vector on the stack. */
void Miroc_Carried(Actor *self)
{
    uint32_t release;
    LongVector throwVelocity;
    Player *player = &g_player;
    MirocData *data = MIROC_DATA(self);
    if (self->phase == 0) {
        data->status = 0x41;
        self->animation = 9;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -256, -1024);
            self->animation = 3;
            self->velocity.x = 0;
            self->velocity.y = (short)throwVelocity.y;
            self->velocity.z = (short)throwVelocity.z;
            data->status = 0x50;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->status = 0x40;
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading + ANGLE_180;
        self->airborne = 1;
        self->life = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Miroc_FallAndRecover(self);
    }
}

/* 0x800F5AC0 */
int Miroc_TakeDamage(Actor *self)
{
    MirocData *data = MIROC_DATA(self);
    uint32_t hit;
    uint32_t damage;
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if (++data->hitCount > 5 || (hit & (HIT_STRENGTH_RESULT | HIT_HEAVY | HIT_KNOCKDOWN)) != 0) {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
            data->targetHeading = data->collisionData.collision.hitHeading;
        }
        if (AddEntityLife(self, -damage) != 0) {
            return -1;
        }
    }
    return 0;
}

/* JP 0x800F545C; US 0x800F5484 */
void Miroc_Die(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MirocData *data = MIROC_DATA(self);
    Model *explosion;
    short timer;
    EntityStats *stats;
    self->tint = ENTITY_TINT_FLASH;
    if (self->step == 0) {
        data->status = 0xe;
        self->step = 1;
        data->extra.timer = 20;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        } else {
            data->extra.timer = 8;
        }
        self->acceleration.y = 64;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x30;
            explosion->spawn.values.spawnValue2 = data->extra.timer;
        }
    }
    if ((data->extra.timer & 1) != 0) {
        self->tint = 0x4214;
    }
    timer = data->extra.timer - 1;
    data->extra.timer = timer;
    if (timer == 0) {
        stats = g_entityStats[self->type];
        stats += self->variant;
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    if (timer == 10) {
        data->status |= MIROC_NO_LOCK_ON;
    }
    MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y, (int)self->velocity.z);
    if ((signed char)self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Miroc_MoveWithCollision(self);
    if (((signed char)self->wasAirborne != 0) && ((signed char)self->airborne == 0)) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800F4618 */
void UpdateMiroc(Actor *self)
{
    MirocData *data;
    int hitState;
    uint32_t noLockOn;
    PartPosition *partPosition;
    EntityStats *stats;
    self->previousAnimation = self->animation;
    data = MIROC_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_mirocStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        hitState = (signed char)data->status;
        stats = &g_entityStats[self->type][self->variant];
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((hitState & MIROC_NO_HIT_SPHERE) == 0) {
            partPosition = GetModelPartPosition(self, 0);
            if ((hitState & MIROC_HURTS_ON_TOUCH) == 0) {
                noLockOn = ((hitState & MIROC_NO_LOCK_ON) != 0) << 19;
                AddHitSphere(&partPosition->x, &data->hit,
                             (uint32_t)self->index << 24 | ((noLockOn | 0x500000) & 0x00ffffffu) |
                                 ((stats->hitStrength << 9 | HIT_RECORD_ATTACKER_DIRECTION) & 0x00ffffffu) |
                                 stats->stunDamage >> 2,
                             stats->contactDamage | HIT_BODY);
            } else {
                AddHitSphere(&partPosition->x, &data->hit,
                             (uint32_t)self->index << 24 |
                                 ((stats->hitRadiusData.hitRadius >> 2 | 0x288000) & 0x00ffffffu),
                             stats->shotDamage | HIT_FROM_PLAYER);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            if (self->variant == 0) {
                AddShadow((struct EntityBody *)self, 48, 352, 0);
            } else {
                AddShadow((struct EntityBody *)self, 128, 352, 0);
            }
        }
    }
}

/* 0x800F4C0C */
void Miroc_Wander(Actor *self)
{
    uint32_t randomRoll;
    int turn;
    uint16_t heading;
    int playerDistance;
    int angle;
    MirocData *data = MIROC_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        ENTITY_START_PHASE(self, 1);
        self->animation = 2;
        data->extra.timer = 20;
        data->targetHeading = self->rotation.heading;
        self->headTurnData.wavePhase = 0;
    }
    if ((data->wanderTimer < 0) || (data->restTimer < 0)) {
        if (self->variant == 0) {
            ENTITY_START_STATE(self, 4);
        } else {
            self->step = 0;
            ENTITY_RESET_PHASE(self);
        }
        return;
    }
    --data->extra.timer;
    if (data->extra.timer == 0) {
        data->extra.timer = 20;
        randomRoll = rand();
        switch (randomRoll & 3) {
            case 2:
                turn = rand();
                heading = self->rotation.heading + ANGLE_45;
                data->targetHeading = heading + (turn & 0x7f);
                break;
            case 3:
                turn = rand();
                heading = self->rotation.heading - ANGLE_45;
                data->targetHeading = heading - (turn & 0x7f);
                break;
        }
    }
    playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if ((playerDistance < 600) && ((self->variant == 0 || (data->attackCooldown == 0)))) {
        angle = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        turn = ShortestAngleDelta12(self->rotation.heading, angle);
        if ((-512 < turn) && (turn < 512)) {
            self->step = 4;
            ENTITY_RESET_PHASE(self);
            data->targetHeading = angle;
        }
    }
    TurnEntityToward(self, data->targetHeading, 256);
    angle = self->headTurnData.wavePhase;
    self->headTurnData.wavePhase += 256;
    angle = *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1) * 3 >> 9;
    turn = (*(rcossin_tbl + (self->headTurnData.wavePhase & ANGLE_MASK) * 2 + 1) * 3 >> 9) - angle;
    MoveEntityLocal(self, turn * 16, 0, -640);
}

extern ActorFunc g_mirocLiftedSteps[];

/* 0x800F5820 */
void Miroc_RunLiftedSteps(Actor *self)
{
    ENTITY_HANDLER(self, g_mirocLiftedSteps, step)(self);
}

/* 0x800F4828 */
void Miroc_Init(Actor *self)
{
    MirocData *data = MIROC_DATA(self);
    int variant;
    int life;

    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveActor(self);
        return;
    }
    variant = self->variant;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    life = g_entityStats[self->type][variant].life;
    self->collisionShape = &g_mirocCollisionShapes[self->variant];
    self->airborne = 0;
    self->onEntity = 0;
    self->headTurnData.wavePhase = 0;
    self->extraCollisionShapes = &g_mirocExtraCollisionShapes[self->variant];
    self->extraCollisionShapeCount = 2;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->wanderTimer = 300;
    data->attackCooldown = -106;
    data->route = g_mirocRoutes[(signed char)self->spawn.settings.spawnSetting2];
    ENTITY_START_STATE(self, 1);
}

/* 0x800F4F88 */
void Miroc_FollowRoute(Actor *self)
{
    short *route;
    MirocData *data;
    short routeHeading;
    int previousSway;
    data = MIROC_DATA(self);
    switch (self->phase) {
        case 0:
            if (g_eventSceneFlags != 0) {
                return;
            }
            data->status = 0x4a;
            ENTITY_START_PHASE(self, 1);
            self->animation = 2;
            self->headTurnData.wavePhase = 0;
            route = data->route;
            routeHeading = *route++;
            data->targetHeading = routeHeading;
            switch (routeHeading) {
                case 1:
                    self->step = 0;
                    data->wanderTimer = 90;
                    ENTITY_RESET_PHASE(self);
                    self->spawn.settings.spawnSetting = 0;
                    return;
                case -1:
                    ENTITY_START_STATE(self, 5);
                    return;
            }
            self->headPitchData.routeCoordinate = *route++;
            data->route = route;
            break;
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->targetHeading, 256) == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            switch (data->targetHeading) {
                case 0:
                    if (self->position.components.z.parts.units <= self->headPitchData.routeCoordinate) {
                        self->phase = 0;
                    }
                    break;
                case ANGLE_90:
                    if (self->position.components.x.parts.units <= self->headPitchData.routeCoordinate) {
                        self->phase = 0;
                    }
                    break;
                case ANGLE_180:
                    if (self->position.components.z.parts.units >= self->headPitchData.routeCoordinate) {
                        self->phase = 0;
                    }
                    break;
                case ANGLE_270:
                    if (self->position.components.x.parts.units >= self->headPitchData.routeCoordinate) {
                        self->phase = 0;
                    }
                    break;
            }
            break;
    }
    self->position.components.y.parts.units = GetEntityFloorHeight(self);
    previousSway = self->headTurnData.wavePhase;
    self->headTurnData.wavePhase += 128;
    previousSway = *(rcossin_tbl + (previousSway & ANGLE_MASK) * 2 + 1) * 3 >> 9;
    MoveEntityLocal(
        (struct EntityBody *)self,
        ((*(rcossin_tbl + (self->headTurnData.wavePhase & ANGLE_MASK) * 2 + 1) * 3 >> 9) - previousSway) * 16, 0, -640);
}

/* JP 0x800F1538; US 0x800F1560 */
void Roll_AbandonedMine_TurnAlongPath(Actor *self, RollTalkerData *data)
{
    RollPathPoint *path;
    int turnLeft;
    switch (self->phase) {
        case 0:
            self->spawn.settings.spawnSetting2 = 0;
            self->velocity.z = 0;
            self->phase++;
        case 1:
            if (self->spawn.settings.spawnSetting == 1) {
                path = g_rollAbandonedMineArea0Path;
            } else {
                path = g_rollAbandonedMineArea1Path;
            }
            if (path[data->pathPoint].command >= 0) {
                self->step = 2;
                self->phase = 0;
                break;
            }
            turnLeft = TurnEntityToward((struct EntityBody *)self, path[data->pathPoint].heading, 128);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 56) {
                self->phase++;
            }
            break;
        case 2:
            break;
    }
    if ((data->behavior & ROLL_IGNORES_EXAMINE) == 0) {
        if ((IsPlayerExaminingEntity(self) != 0) && (g_dialogueEvent.active == 0)) {
            BeginDialogueWithEntity((EntityBody *)self, self->spawn.settings.spawnSetting3 & 0x80 ? 0x12 : 2, 0,
                                    self->spawn.settings.spawnSetting4);
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
}
