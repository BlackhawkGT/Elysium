#include "angles.h"
#include "attached_flame_work.h"
#include "boss_functions.h"
#include "boss_scene_variants.h"
#include "carryable_actor_data.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hangekal.h"
#include "hover_gustaff.h"
#include "hover_gustaff_calls.h"
#include "hover_gustaff_placement.h"
#include "hover_gustaff_state_calls.h"
#include "hover_gustaff_steps.h"
#include "life_and_energy.h"
#include "machine_master_callbacks.h"
#include "main_tables.h"
#include "mammoo.h"
#include "menu_data.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "servbot_mole.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F2A5C */
void HoverGustaff_FireFlameSpray(Actor *self, short pitchChange, short headingChange, uint8_t shotSetting)
{
    SceneObject *shot;
    ShortVector localMuzzle;
    ShortVector muzzle;

    localMuzzle.x = 0;
    localMuzzle.y = 240;
    localMuzzle.z = 0;
    TransformPointByModelPart(self, 4, &localMuzzle, &muzzle);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 5;
        shot->variant = 0;
        shot->spawnFlags |= 2;
        shot->position.components.x.parts.units = (uint16_t)muzzle.x;
        shot->position.components.y.parts.units = (uint16_t)muzzle.y;
        shot->position.components.z.parts.units = (uint16_t)muzzle.z;
        shot->rotation.pitch = self->rotation.pitch + pitchChange;
        shot->rotation.heading = self->rotation.heading + headingChange;
        shot->rotation.roll = self->rotation.roll;
        shot->spawn.values.spawnValue = (uint16_t)g_entityStats[self->type][self->variant].shotDamage;
        shot->spawn.settings.spawnSetting3 = shotSetting;
        shot->spawn.settings.spawnSetting4 = 0x18;
        shot->velocity.z = -1152;
        shot->sizeGrowthData.sizeGrowth = 4;
        shot->moveHeading = 48;
    }
}

/* 0x800F2B90 */
void HoverGustaff_FireMissile(Actor *self)
{
    SceneObject *shot;
    ShortVector localMuzzle;
    ShortVector muzzle;

    shot = CreateStageObject();
    if (shot != 0) {
        shot->spawnFlags |= 2;
        shot->flags = 1;
        shot->type = 0x18;
        shot->variant = 0;
        shot->spawn.values.spawnValue = (uint16_t)g_entityStats[self->type][self->variant].stunDamage;
        localMuzzle.x = 0;
        localMuzzle.y = 208;
        localMuzzle.z = -16;
        TransformPointByModelPart(self, 6, &localMuzzle, &muzzle);
        shot->position.components.x.value = (int)muzzle.x << 16;
        shot->position.components.y.value = (int)muzzle.y << 16;
        shot->position.components.z.value = (int)muzzle.z << 16;
        shot->velocity.x = 0;
        shot->velocity.y = 0;
        shot->velocity.z = -768;
        shot->rotation.pitch = self->rotation.pitch;
        shot->rotation.heading = self->rotation.heading;
        shot->rotation.roll = self->rotation.roll;
        shot->acceleration.y = 48;
    }
}

/* 0x800EDB78 */
void HoverGustaff_SaulKadaRuinsB_Variant2_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 29;
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE;
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    HOVER_GUSTAFF_DATA(self)->hit.flags = 0;
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EDC08 */
void HoverGustaff_SaulKadaRuinsB_Variant2_RunVariant(Actor *self, EventScene *scene)
{
    g_hoverGustaffSaulKadaRuinsBVariant2Variants[self->variant](self, &g_eventScene);
}

/* 0x800EDC48 */
void HoverGustaff_SaulKadaRuinsB_Variant2_UpdateMotion(Actor *self, EventScene *scene)
{
    HoverGustaffSaulKadaRuinsBVariant2Data *data = (HoverGustaffSaulKadaRuinsBVariant2Data *)&self->data;
    switch (scene->cue) {
        case 4:
            if (scene->cueTime >= 6 && scene->cueTime < 18) {
                self->rotation.heading -= 128;
            }
            break;
        case 7:
            switch (self->step) {
                case 0:
                    if (scene->cueTime == 5) {
                        self->animation = 30;
                        self->step++;
                        return;
                    }
                    return;
                case 1:
                    if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                        self->animation = 31;
                        data->timer = 0;
                        self->step++;
                        return;
                    }
                    break;
                case 2:
                    if (++data->timer >= 101) {
                        if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                            self->animation = 32;
                            data->timer = 0;
                            self->step++;
                            return;
                        }
                    }
                    break;
                case 3:
                    if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                        self->animation = 33;
                        self->step = 0;
                        return;
                    }
                    break;
            }
            break;
        case 8:
            switch (self->step) {
                case 0:
                    if (scene->cueTime == 10) {
                        self->animation = 34;
                        self->step++;
                        return;
                    }
                    break;
                case 1:
                    if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                        self->animation = 35;
                        self->step = 0;
                        return;
                    }
                    break;
            }
            break;
        case 10:
            switch (self->step) {
                case 0:
                    if (scene->cueTime == 10) {
                        self->animation = 36;
                        self->step++;
                        return;
                    }
                    break;
                case 1:
                    if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                        self->animation = 29;
                        self->step++;
                        return;
                    }
                    break;
                case 2:
                    if (scene->cueTime >= 641 && scene->cueTime < 664) {
                        self->rotation.heading += 64;
                    }
                    break;
            }
            break;
    }
}

/* 0x800EDEA4 */
void HoverGustaff_SaulKadaRuinsB_Variant2_UpdateMovement(Actor *self, EventScene *scene)
{
    switch (scene->cue) {
        case 2:
            if (scene->cueTime >= 341 && scene->cueTime < 350) {
                self->rotation.heading += 64;
            }
            break;
        case 4:
            if (scene->cueTime >= 6 && scene->cueTime < 18) {
                self->rotation.heading += 64;
            }
            break;
        case 6:
            if (scene->cueTime == 1) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.coordinates.x.parts.units = -1024;
                self->rotation.heading = 2048;
                FIObjectPlaced(self); /* frame interpolation */
                self->position.coordinates.z.parts.units = 0;
                self->velocity.z = -256;
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            break;
        case 7:
            self->state = 2;
            break;
    }
}

/* 0x800EDF8C */
void HoverGustaff_SaulKadaRuinsB_Variant2_UpdateEntrance(Actor *self, EventScene *scene)
{
    switch (scene->cue) {
        case 0:
            if (scene->cueTime >= 11 && scene->cueTime < 22) {
                self->rotation.heading -= 128;
            }
            break;
        case 1:
            if (self->step == 0) {
                if (scene->cueTime == 1) {
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.coordinates.x.parts.units = -1024;
                    self->position.coordinates.z.parts.units = 768;
                    self->rotation.heading = 2048;
                    self->step++;
                }
            }
            break;
    }
}

/* 0x800F1668 */
void HoverGustaff_AdvanceOnPlayer(Actor *self)
{
    switch (self->phase) {
        case 0:
            self->animation = 1;
            self->velocity.z = 0;
            self->acceleration.z = 32;
            self->phase = 1;
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 2;
                self->phase = 2;
            }
            break;
        case 2:
            if ((uint32_t)GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) < 1024) {
                self->animation = 3;
                self->acceleration.z = -32;
                self->phase = 3;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0 && self->velocity.z == 0) {
                self->animation = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
    HoverGustaff_AimAtPlayer(self, 0, 16);
    if (self->phase != 3) {
        if (self->velocity.z > -512) {
            self->velocity.z -= self->acceleration.z;
        } else {
            self->velocity.z = -512;
        }
    } else if (self->velocity.z < 0) {
        self->velocity.z -= self->acceleration.z;
    } else {
        self->velocity.z = 0;
    }
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
}

/* 0x800EC868 */
void HoverGustaff_SaulKadaRuinsB_Variant1_Init(Actor *self)
{
    HoverGustaffData *data;
    data = (HoverGustaffData *)&self->data;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    data->statusData.bytes.animationFrame = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = g_entityStats[self->type][self->subtype].life << 2;
    self->life = self->maxLife;
    self->collisionShape = &g_hoverGustaffSaulKadaRuinsBVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->acceleration.z = 320;
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    HOVER_GUSTAFF_DATA(self)->hit.flags = 0;
    data->secondHit.flags = 0;
    data->statusData.bytes.statusLow = 0;
    self->type = 0x64;
    data->areaSignal = FindAreaSignalForEntity(self, 0);
    self->type = 0x51;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    self->subPhase = 0;
}

/* 0x800F13F0 */
void HoverGustaff_Init(Actor *self)
{
    int status;
    int life;
    uint32_t result;
    HoverGustaffData *data = (HoverGustaffData *)&self->data;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    life = (uint16_t)g_entityStats[self->type][self->variant].life << 4;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_hoverGustaffCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->spawn.spawnSettings = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    status = data->hurt;
    data->defeated = 0;
    data->damageTaken = 0;
    data->hurt = (status | 0x1c) & 0xdf;
    ShowTopLifeGauge((struct EntityBody *)self, 0, 4, 0x2222aa);
    HoverGustaff_SpawnServbotGroup(self);
    PlaySoundAt(SOUND_HOVER_GUSTAFF_APPEAR, &self->position.coordinates);
    self->state = 1;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800ECD40 */
void HoverGustaff_SaulKadaRuinsB_Variant1_FlyIn(Actor *self)
{
    int isGameFlagSet;
    int distanceXZ;
    EntityPosition target = {0}; /* original stack */

    isGameFlagSet = IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_HELPING_TRON);
    if (isGameFlagSet != 0) {
        target.x.parts.units = self->position.components.x.parts.units;
        target.y.parts.units = 0;
        target.z.parts.units = 0;
        distanceXZ = GetDistanceXZ(&target, &self->position.coordinates);
        if ((int)distanceXZ <= 20) {
            self->phase++;
        }
        MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading + ANGLE_180, 0, 0,
                              (int)self->velocity.z);
        if (self->phase == 0) {
            if (self->velocity.z > -320) {
                self->velocity.z -= self->acceleration.z;
            } else {
                self->velocity.z = -320;
            }
        } else if (self->velocity.z < 0) {
            self->velocity.z += self->acceleration.z;
        } else {
            self->velocity.z = 0;
            self->step = 1;
            self->phase = 0;
        }
    } else {
        self->position.components.x.parts.units = g_playerPosX.parts.units;
    }
}

#define g_hoverGustaffHome (g_hoverGustaffPlacementData.home)

/* 0x800F17E0 */
void HoverGustaff_ReturnHome(Actor *self)
{
    int turn;
    uint32_t heading;
    int distance;
    switch (self->phase) {
        case 0:
            distance = GetDistanceXZ(&self->position.coordinates, &g_hoverGustaffHome);
            if ((uint32_t)distance < 64) {
                self->phase = 3;
                self->subPhase = 0;
                return;
            }
            self->animation = 4;
            self->velocity.z = 0;
            self->acceleration.z = 32;
            self->rotation.pitch = 0;
            self->phase = 1;
            self->subPhase = 1;
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 5;
                self->phase = 2;
            }
            break;
        case 2:
            distance = GetDistanceXZ(&self->position.coordinates, &g_hoverGustaffHome);
            if ((uint32_t)distance < 64) {
                self->animation = 6;
                self->acceleration.z = -32;
                self->phase = 3;
            }
            break;
        case 3:
            if (((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) && (self->velocity.z == 0)) {
                distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
                if (1536 > (uint32_t)distance) {
                    self->step = 6;
                } else {
                    self->step = 5;
                }
                ENTITY_RESET_PHASE(self);
                return;
            }
    }
    if (self->subPhase != 0) {
        heading = GetHeadingTo(&g_hoverGustaffHome, &self->position.coordinates);
        turn = ShortestAngleDelta12(self->rotation.heading, (int)(short)heading);
        heading = (uint16_t)self->rotation.heading + ANGLE_180;
        self->rotation.heading = heading + (short)turn;
        if (self->phase != 3) {
            self->velocity.z = 512;
        } else {
            if (self->velocity.z < 0) {
                self->velocity.z -= self->acceleration.z;
            } else {
                self->velocity.z = 0;
            }
        }
        MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, 0, (int)self->velocity.z);
    }
}

/* 0x800F1EC8 */
void HoverGustaff_FireMissiles(Actor *self)
{
    short aimPoint[4];
    HoverGustaffData *data = (HoverGustaffData *)&self->data;
    aimPoint[0] = 0;
    aimPoint[1] = 208;
    aimPoint[2] = 0;
    AimHoverGustaffPartAtPlayer(self, aimPoint, 6, 1);
    switch (self->phase) {
        case 0:
            self->animation = 19;
            self->phase = 1;
            data->timer = 0;
            return;
        case 1:
            data->timer++;
            if (*(signed char *)&data->timer > 48) {
                PlaySoundAt(0x213, &self->position.coordinates);
                self->phase = 2;
                data->timer = 0;
                return;
            }
            break;
        case 2:
            if (*(signed char *)&data->timer == 3) {
                if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                    self->animation = 21;
                    self->phase = 3;
                    return;
                }
            } else if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                HoverGustaff_FireMissile(self);
                PlaySoundAt(SOUND_HOVER_GUSTAFF_MISSILE_LAUNCH, &self->position.coordinates);
                data->timer++;
                self->animation = 20;
                self->previousAnimation = ANIMATION_NONE;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->hurt &= ~HOVER_GUSTAFF_FLINCHING;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                self->animation = 0;
            }
    }
}

/* 0x800ED140 */
void HoverGustaff_SaulKadaRuinsB_Variant1_Flinch(Actor *self)
{
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);

    switch (self->phase) {
        case 0:
            self->animation = 7;
            self->phase++;
            break;
        case 1:
        case 2:
            if (*(signed char *)&self->animationStatus < 0) {
                if (self->phase < 2) {
                    self->animation = 8;
                    self->phase++;
                    return;
                }
                data->statusData.bytes.statusLow &= 0xfd;
                self->step = 1;
                self->phase = 0;
                self->animation = 2;
            }
            break;
    }
}

/* 0x800F2C9C */
void HoverGustaff_SpawnLockOn(Actor *self, uint32_t variant)
{
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    SceneObject *arm;
    struct {
        PaddedShortVector localPoint;
        PaddedShortVector armPoint;
    } points;

    arm = CreateStageObject();
    if (arm != 0) {
        arm->flags = 1;
        arm->type = 0x19;
        arm->variant = variant;
        arm->spawnFlags |= 2;
        points.localPoint.x = 0;
        points.localPoint.y = 0;
        points.localPoint.z = -64;
        TransformPointByModelPart(self, 2, &points.localPoint, &points.armPoint);
        arm->position.components.x.value = (int)points.armPoint.x * 0x10000;
        arm->position.components.y.value = (int)points.armPoint.y * 0x10000;
        arm->position.components.z.value = (int)points.armPoint.z * 0x10000;
        arm->rotation.pitch = self->rotation.pitch;
        arm->rotation.heading = self->rotation.heading;
        arm->rotation.roll = self->rotation.roll;
        HOVER_GUSTAFF_LOCK_ON_DATA(arm)->owner = (EntityBody *)self;
        data->savedHeadingData.carried = arm;
    }
}

/* 0x800F2598 */
void HoverGustaff_AimAtPlayer(Actor *self, int pitchStep, int turnStep)
{
    short pitch;
    int delta;
    short heading;
    EntityPosition playerPosition;
    playerPosition.x.value = g_player.position.components.x.value;
    playerPosition.y.value = g_player.position.components.y.value;
    playerPosition.z.value = g_player.position.components.z.value;
    if (pitchStep != 0) {
        pitch = ANGLE_180 - GetPitchTo(&playerPosition, &self->position.coordinates);
        delta = ShortestAngleDelta12(self->rotation.pitch, pitch);
        if (delta >= pitchStep) {
            self->rotation.pitch += pitchStep;
        } else {
            if (delta <= -pitchStep) {
                self->rotation.pitch -= pitchStep;
            } else {
                self->rotation.pitch += delta;
            }
        }
    }
    if (turnStep != 0) {
        heading = GetHeadingTo(&playerPosition, &self->position.coordinates);
        delta = ShortestAngleDelta12(self->rotation.heading, heading);
        if (delta >= turnStep) {
            self->rotation.heading += turnStep;
            return;
        }
        if (delta <= -turnStep) {
            self->rotation.heading -= turnStep;
            return;
        }
        self->rotation.heading += delta;
    }
}

/* 0x800F2E84 */
void UpdateHoverGustaff_Variant1(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_hoverGustaffVariant1States[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 128, 192, 0);
    }
}

/* 0x800F20F4 */
void HoverGustaff_FinishDefeat(Actor *actor)
{
    Actor *self = actor;
    SetGameFlag(FLAG_HOVER_GUSTAFF_DEFEATED);
    RemoveActor(self);
}

/* 0x800F1518 */
void HoverGustaff_RunStep(Actor *self)
{
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    if ((0 <= self->life) && ((data->hurt & HOVER_GUSTAFF_TAKES_DAMAGE) != 0)) {
        HoverGustaff_TakeDamage(self);
    }
    g_hoverGustaffSteps[self->step](self);
    HoverGustaff_MoveWithMapCollision(self);
}

/* 0x800F2058 */
void HoverGustaff_StartDefeat(Actor *self)
{
    int timer;
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    switch (self->phase) {
        case 0:
            CountEnemyDefeat();
            data->defeated = 1;
            data->timer = 1;
            self->phase++;
            break;
        case 1:
            if (timer = data->timer - 1, data->timer = timer, (signed char)timer == 0) {
                self->state = 2;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F2520 */
uint32_t HoverGustaff_MoveWithMapCollision(Actor *self)
{
    int mapHit;
    uint32_t collision;
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    data->wallHit = 0;
    mapHit = TestEntityMapCollision(self);
    if (mapHit < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->wallHit = 1;
        }
    }
    return 0;
}

/* 0x800F3030 */
void HoverGustaff_Variant1_MoveForwardOnCue(Actor *self, EventScene *scene)
{
    if ((scene->cue == 1) && ((uint32_t)scene->cueTime - 6 < 70)) {
        MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    }
    StepPrimaryAnimation(self);
}

/* 0x800F3088 */
void HoverGustaff_Variant1_FlashUntilCue(Actor *self, EventScene *scene)
{
    self->tint = ENTITY_TINT_FLASH;
    if (scene->cue == 1) {
        self->state = 2;
    }
}

/* 0x800F2F4C */
void HoverGustaff_Variant1_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 29;
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = -256;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    HOVER_GUSTAFF_DATA(self)->hit.flags = 0;
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F19D0 */
void HoverGustaff_FireGuns(Actor *self)
{
    signed char value;
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    short aimPoint[4];
    aimPoint[0] = 0;
    aimPoint[1] = 208;
    aimPoint[2] = 0;
    AimHoverGustaffPartAtPlayer(self, aimPoint, 6, 0);
    value = self->phase;
    /* These states use the signed view of the shared timer byte. */
    switch ((uint8_t)value) {
        case 0:
            self->animation = 9;
            *(signed char *)&data->timer = 120;
            data->count = 0;
            PlaySoundAt(SOUND_HOVER_GUSTAFF_GUNS_START, &self->position.coordinates);
            self->phase = 1;
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                value = data->count + 1;
                data->count = value;
                HoverGustaff_FireGunShot(self, (signed char)((int)value % 3));
                self->animation = 10;
                self->previousAnimation = ANIMATION_NONE;
            }
            value = *(signed char *)&data->timer - 1;
            *(signed char *)&data->timer = value;
            if (value == 0) {
                self->animation = 11;
                self->phase = 2;
                return;
            }
            break;
        case 2:
            if ((((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0))) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                self->animation = 0;
                data->count = 0;
                return;
            }
            break;
    }
}

/* 0x800F1CD4 */
void HoverGustaff_AttackWithLockOn(Actor *self)
{
    signed char value;
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    short aimPoint[4];
    /* These states use the signed view of the shared timer byte. */
    switch (self->phase) {
        case 0:
            self->animation = 0xf;
            *(signed char *)&data->timer = (signed char)150;
            self->phase = 1;
            return;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0x10;
                HoverGustaff_SpawnLockOn(self, 0);
                self->phase = 2;
                return;
            }
            break;
        case 2:
            aimPoint[0] = 0;
            aimPoint[1] = -128;
            aimPoint[2] = 0;
            AimHoverGustaffPartAtPlayer(self, aimPoint, 2, 2);
            value = *(signed char *)&data->timer - 1;
            *(signed char *)&data->timer = value;
            if (value == 0) {
                self->animation = 0x12;
                data->savedHeadingData.carried->state = 2;
                self->phase = 5;
                return;
            }
            if (*(signed char *)&data->savedHeadingData.carried->spawn.settings.spawnSetting != 0) {
                HoverGustaff_SpawnLockOn(self, 1);
                PlaySoundAt(SOUND_HOVER_GUSTAFF_LOCK_ON, &self->position.coordinates);
                PlaySoundAt((*(signed char *)&data->timer & 1) + 0x215, &self->position.coordinates);
                self->animation = 0x11;
                self->phase = 3;
                return;
            }
            break;
        case 3:
            value = *(signed char *)&data->savedHeadingData.carried->spawn.settings.spawnSetting;
            if (value == 1) {
                self->phase = 4;
                return;
            }
            if (value == 2) {
                self->spawn.settings.spawnSetting = 1;
                self->phase = 4;
                return;
            }
            break;
        case 4:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->spawn.settings.spawnSetting = 0;
                self->animation = 0x12;
                self->phase = 5;
                return;
            }
            break;
        case 5:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->hurt &= ~HOVER_GUSTAFF_FLINCHING;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                self->animation = 0;
            }
    }
}

/* 0x800EC624 */
void UpdateHoverGustaff_SaulKadaRuinsB_Variant1(Actor *self)
{
    PaddedShortVector localPoint;
    PaddedShortVector handPoint;
    HoverGustaffData *data;

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    data = HOVER_GUSTAFF_DATA(self);
    g_hoverGustaffSaulKadaRuinsBVariant1States[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->statusData.bytes.statusLow & 1) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, (uint32_t)data->statusData.bytes.animationFrame);
    }
    UpdateAnimationRootTransform(self);
    if ((data->statusData.bytes.statusLow & HOVER_GUSTAFF_CARRYING_TARGET) != 0) {
        localPoint.x = 2;
        localPoint.y = 291;
        localPoint.z = -23;
        TransformPointByModelPart(self, 4, &localPoint, &handPoint);
        g_actors[data->target].position.components.x.value = (int)handPoint.x << 16;
        g_actors[data->target].position.components.y.value = (int)handPoint.y << 16;
        g_actors[data->target].position.components.z.value = (int)handPoint.z << 16;
        g_actors[data->target].rotation.heading = self->rotation.heading;
        g_actors[data->target].spawn.settings.spawnSetting4 = 4;
    }
}

/* 0x800F12E0 */
void UpdateHoverGustaff(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_hoverGustaffStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        HoverGustaff_SetHitSpheres(self);
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((struct EntityBody *)self, 256, 192, 0);
        }
    }
}

/* 0x80106BE8 */
CollisionShape g_hoverGustaffCollisionShape = { -196, 196, -180, 224, -196, 196 };

/* 0x8010091C */
CollisionShape g_hoverGustaffSaulKadaRuinsBVariant1CollisionShape = { -80, 80, -180, 224, -80, 80 };

/* 0x80100928 in DAT/ST27T.BIN */
CollisionCylinder g_hoverGustaffSaulKadaRuinsBVariant1ExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x80106C0C */
ActorFunc g_hoverGustaffStates[] = {
    HoverGustaff_Init,
    HoverGustaff_RunStep,
    HoverGustaff_FinishDefeat,
};

/* 0x800F1590 */
void HoverGustaff_ChooseNextMove(Actor *self)
{
    signed char waited;
    uint32_t distanceXZ;
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);

    HoverGustaff_AimAtPlayer(self, 0, 16);
    if (self->subPhase == 0) {
        data->timer = 0;
        self->subPhase++;
    } else {
        waited = ++data->timer;
        if (waited < 30) {
            return;
        }
    }
    distanceXZ = GetDistanceXZ(&self->position.coordinates, &g_playerEntity.position.coordinates);
    if ((data->hurt & HOVER_GUSTAFF_FLINCHING) == 0) {
        if (distanceXZ < 1024) {
            self->step = 4;
        } else if (distanceXZ < 1536) {
            self->step = 3;
        } else {
            self->step = 1;
        }
    } else {
        self->step = 2;
    }
    ENTITY_RESET_PHASE(self);
    data->timer = 0;
}

/* 0x800F23D0 */
uint32_t HoverGustaff_TakeDamage(Actor *self)
{
    int damage;
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        NEXT_RANDOM2();
        if ((g_randomSeed & 0xf) == 0) {
            PlaySoundAt(SOUND_HOVER_GUSTAFF_HURT, &self->position.coordinates);
        }
        if (AddEntityLife(self, -damage) != 0) {
            if ((data->hurt & HOVER_GUSTAFF_DEFEATED) == 0) {
                self->step = 8;
                ENTITY_RESET_PHASE(self);
                data->hurt |= HOVER_GUSTAFF_DEFEATED;
                return 0xffffffff;
            }
        } else {
            data->damageTaken += damage;
            if (data->damageTaken > (short)self->maxLife >> 2) {
                data->hurt |= HOVER_GUSTAFF_FLINCHING;
                data->damageTaken -= (short)self->maxLife >> 2;
                return 0;
            }
        }
    }
    return 0;
}

/* 0x800F2D84 */
void HoverGustaff_SpawnServbotGroup(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Actor *servbot;
    HoverGustaffServbotSpot *spot;
    signed char i;

    for (i = 0; i < 2; i++) {
        servbot = CreateActor();
        if (servbot != 0) {
            servbot->flags = 3;
            servbot->type = 0xb;
            servbot->subtype = 1;
            servbot->variant = 1;
            servbot->spawnFlags |= 2;
            servbot->spawn.settings.spawnSetting = i;
            spot = &g_hoverGustaffPlacementData.servbotSpots[i];
            servbot->position.components.x.value = self->position.components.x.value + spot->x * 0x10000;
            servbot->position.components.y.value = 0x100000;
            servbot->position.components.z.value = self->position.components.z.value + spot->z * 0x10000;
            servbot->rotation.pitch = self->rotation.pitch;
            servbot->rotation.heading = self->rotation.heading;
            servbot->rotation.roll = self->rotation.roll;
            PIG_DATA(servbot)->parentData.shooter.parent = (EntityBody *)self;
        }
    }
}

/* 0x800ED638 */
uint8_t HoverGustaff_PickTarget(Actor *self)
{
    uint32_t fallbackDistance;
    uint32_t bestDistance;
    DrillBonData *partnerData;
    uint8_t fallbackKoni;
    Actor *partner;
    uint8_t bestKoni;
    uint8_t i;
    HoverGustaffData *data;
    uint32_t distance;
    fallbackDistance = 0;
    bestDistance = 0;
    fallbackKoni = 0xff;
    bestKoni = 0xff;
    data = HOVER_GUSTAFF_DATA(self);
    partner = (Actor *)self->spawn.owner;
    partnerData = DRILL_BON_DATA(partner);
    for (i = 0; i < 16; i++) {
        if ((signed char)g_actors[i].flags != 0 && g_actors[i].type == 0x64 &&
            (g_actors[i].spawn.settings.spawnSetting4 & 0xd) == 0) {
            distance = GetDistanceXZ(&self->position.coordinates, &g_actors[i].position.coordinates);
            if ((g_actors[i].spawn.settings.spawnSetting4 & 2) != 0 && bestDistance < distance) {
                if ((ReadAreaSignal(data->areaSignal, 0) & (1 << i)) == 0 || data->target == i) {
                    if ((partnerData->heightData.target.flyFlags & DRILL_BON_PREFERRED_TARGET) != 0) {
                        bestDistance = distance;
                        bestKoni = i;
                    } else if (distance <
                               GetDistanceXZ(&partner->position.coordinates, &g_actors[i].position.coordinates)) {
                        bestDistance = distance;
                        bestKoni = i;
                    }
                }
            }
            if (fallbackDistance < distance) {
                if ((ReadAreaSignal(data->areaSignal, 0) & (1 << i)) == 0 || data->target == i) {
                    fallbackDistance = distance;
                    fallbackKoni = i;
                }
            }
        }
    }
    if (bestKoni != 0xff) {
        data->statusData.bytes.statusLow |= 4;
        return bestKoni;
    } else {
        data->statusData.bytes.statusLow &= 0xfb;
        return fallbackKoni;
    }
}

extern Handler g_hoverGustaffSaulKadaRuinsBVariant2States[];

/* 0x800EDA6C */
void UpdateHoverGustaff_SaulKadaRuinsB_Variant2(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_hoverGustaffSaulKadaRuinsBVariant2States[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 128, 192, 0);
    }
}

/* 0x800F26C8 */
void AimHoverGustaffPartAtPlayer(Actor *self, short *localPoint, int part, int aimMode)
{
    struct {
        union {
            EntityPosition coordinates;
            LongVector value;
        } pos;
        union {
            EntityPosition coordinates;
            LongVector value;
        } vec;
        short out[4];
    } points;
    int delta;
    int step;
    int angle;
    points.pos.coordinates = g_player.position.coordinates;
    points.pos.coordinates.y.parts.units -= 90;
    TransformPointByModelPart(self, part, localPoint, points.out);
    points.vec.coordinates.x.value = points.out[0] << 16;
    points.vec.coordinates.y.value = points.out[1] << 16;
    points.vec.coordinates.z.value = points.out[2] << 16;
    if (aimMode != 1) {
        delta = ShortestAngleDelta12(self->rotation.pitch,
                                     (short)(ANGLE_180 - GetPitchTo(&points.pos.coordinates, &points.vec.coordinates)));
        if (delta >= 16) {
            self->rotation.pitch += 16;
        } else if (delta <= -16) {
            self->rotation.pitch -= 16;
        } else {
            self->rotation.pitch += (short)delta;
        }
    }
    step = 64;
    if (aimMode == 2)
        step = 24;
    angle = (int)GetHeadingTo(&points.pos.coordinates, &points.vec.coordinates);
    delta = ShortestAngleDelta12(self->rotation.heading, (short)angle);
    if (delta >= step) {
        self->rotation.heading += (short)step;
    } else if (delta <= -step) {
        self->rotation.heading -= (short)step;
    } else {
        self->rotation.heading += (short)delta;
    }
}

/* 0x800ED8AC */
signed char HoverGustaff_ApproachTarget(Actor *self)
{
    int heading;
    HoverGustaffData *data = (HoverGustaffData *)&self->data;
    if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_actors[data->target].position.coordinates, 64) != 0) {
        self->rotation.heading =
            GetHeadingTo(&g_actors[data->target].position.coordinates, &self->position.coordinates);
        if (GetDistanceXZ(&self->position.coordinates, &g_actors[data->target].position.coordinates) < 224) {
            self->step = 3;
            self->phase = 0;
            self->animation = 25;
            g_actors[data->target].spawn.settings.spawnSetting4 = 8;
            data->savedHeadingData.heading.savedHeading = self->rotation.heading;
        }
        return 0;
    }
    heading = GetHeadingTo(&g_actors[data->target].position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 32);
    if (self->velocity.z < -160) {
        self->velocity.z += 4;
        MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
        MoveEntityWithMapCollision((struct EntityBody *)self);
    } else {
        self->velocity.z = -160;
    }
    return 1;
}

/* 0x800F2124 */
void HoverGustaff_SetHitSpheres(Actor *self)
{
    HoverGustaffData *data;
    EntityStats *stats;
    struct {
        PaddedShortVector local;
        PaddedShortVector world;
    } points;
    data = (HoverGustaffData *)&self->data;
    stats = g_entityStats[self->type] + self->variant;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    data->secondHit.x = self->previousPosition.x.parts.units;
    data->secondHit.z = self->previousPosition.z.parts.units;
    data->secondHit.flags = 0;
    points.local.x = 0;
    points.local.y = 0;
    points.local.z = 0;
    TransformPointByModelPart(self, 0, &points.local, &points.world);
    AddHitSphere(
        &points.world.x, &data->hit,
        (((uint32_t)self->index << 24) | ((((uint32_t)stats->hitStrength << 9) | HIT_CLASS_ENEMY) & 0x00FFFFFF)) | 0x28,
        stats->contactDamage | HIT_BODY);
    points.local.x = 0;
    points.local.y = 128;
    points.local.z = 0;
    TransformPointByModelPart(self, 4, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 (((uint32_t)self->index << 24) |
                  ((((uint32_t)stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF)) |
                     0x18,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 80;
    points.local.y = 96;
    points.local.z = 0;
    TransformPointByModelPart(self, 6, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->secondHit,
                 (((uint32_t)self->index << 24) |
                  ((((uint32_t)stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF)) |
                     0x20,
                 stats->contactDamage | HIT_ARMOR);
    points.local.x = -96;
    points.local.y = 16;
    points.local.z = 0;
    TransformPointByModelPart(self, 7, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 (((uint32_t)self->index << 24) |
                  ((((uint32_t)stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF)) |
                     0x18,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 96;
    points.local.y = 16;
    points.local.z = 0;
    TransformPointByModelPart(self, 7, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 (((uint32_t)self->index << 24) |
                  ((((uint32_t)stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF)) |
                     0x18,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 0;
    points.local.y = 0;
    points.local.z = 0;
    TransformPointByModelPart(self, 8, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 (((uint32_t)self->index << 24) |
                  ((((uint32_t)stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF)) |
                     0x18,
                 stats->contactDamage | HIT_BODY);
}

/* 0x800EC980 */
void HoverGustaff_SaulKadaRuinsB_Variant1_RunStep(Actor *self)
{
    HoverGustaffData *data;
    EntityStats *stats;
    struct {
        PaddedShortVector local;
        PaddedShortVector world;
    } points;
    data = (HoverGustaffData *)&self->data;
    stats = g_entityStats[self->type] + self->subtype;
    if (self->life <= 0) {
        data->statusData.bytes.statusLow |= HOVER_GUSTAFF_CHASES_PLAYER;
    }
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0 && (data->statusData.bytes.statusLow & 2) == 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (AddEntityLife(self, -(int)(data->hit.flags & HIT_DAMAGE)) == 0) {
            if (self->step == 3) {
                g_actors[data->target].spawn.settings.spawnSetting4 &= 0xf3;
                data->statusData.bytes.statusLow &= ~HOVER_GUSTAFF_CARRYING_TARGET;
            }
            data->statusData.bytes.statusLow |= 2;
            self->step = 2;
            self->phase = 0;
            if (IsCurrentStreamStopped() != 0) {
                PlayVoiceClip(0x8039);
            }
        }
    }
    g_hoverGustaffSaulKadaRuinsBVariant1Steps[self->step](self);
    data->hit.x = data->secondHit.x = self->previousPosition.x.parts.units;
    data->hit.z = data->secondHit.z = self->previousPosition.z.parts.units;
    data->hit.flags = data->secondHit.flags = 0;
    points.local.x = 0;
    points.local.y = 0;
    points.local.z = 0;
    TransformPointByModelPart(self, 0, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 ((uint32_t)self->index << 24) |
                     (((uint32_t)stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) & 0x00FFFFFFu) | 0x28,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 0;
    points.local.y = 128;
    points.local.z = 0;
    TransformPointByModelPart(self, 4, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 ((uint32_t)self->index << 24) |
                     (((uint32_t)stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) & 0x00FFFFFFu) | 0x18,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 80;
    points.local.y = 96;
    points.local.z = 0;
    TransformPointByModelPart(self, 6, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->secondHit,
                 ((uint32_t)self->index << 24) |
                     (((uint32_t)stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) & 0x00FFFFFFu) | 0x20,
                 stats->contactDamage | HIT_ARMOR);
    points.local.x = -96;
    points.local.y = 16;
    points.local.z = 0;
    TransformPointByModelPart(self, 7, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 ((uint32_t)self->index << 24) |
                     (((uint32_t)stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) & 0x00FFFFFFu) | 0x18,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 96;
    points.local.y = 16;
    points.local.z = 0;
    TransformPointByModelPart(self, 7, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 ((uint32_t)self->index << 24) |
                     (((uint32_t)stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) & 0x00FFFFFFu) | 0x18,
                 stats->contactDamage | HIT_BODY);
    points.local.x = 0;
    points.local.y = 0;
    points.local.z = 0;
    TransformPointByModelPart(self, 8, &points.local, &points.world);
    AddHitSphere(&points.world.x, &data->hit,
                 ((uint32_t)self->index << 24) |
                     (((uint32_t)stats->hitStrength << 9 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) & 0x00FFFFFFu) | 0x18,
                 stats->contactDamage | HIT_BODY);
}

/* 0x800ECE50 */
void HoverGustaff_SaulKadaRuinsB_Variant1_HeadForTarget(Actor *self)
{
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    uint16_t savedHeading;
    uint8_t targetIndex;
    uint32_t facingTarget;
    uint32_t collision;
    int distanceXZ;
    uint32_t result;
    switch (self->phase) {
        case 0:
            data->target = HoverGustaff_PickTarget(self);
            if (data->target == 0xff)
                break;
            self->phase++;
            break;
        case 1:
            targetIndex = data->target;
            if ((signed char)g_actors[targetIndex].flags != 0) {
                targetIndex = HoverGustaff_PickTarget(self);
                if (targetIndex == 0xff)
                    break;
                if (data->target != targetIndex) {
                    facingTarget =
                        IsInFacingArc((struct EntityBody *)self, &g_actors[targetIndex].position.coordinates, 256);
                    if ((((signed char)facingTarget != 0) || ((data->statusData.bytes.statusLow & 4) != 0)) ||
                        ((g_actors[data->target].spawn.settings.spawnSetting4 & 1) != 0)) {
                        data->target = targetIndex;
                    }
                }
                distanceXZ = GetDistanceXZ(&self->position.coordinates, &g_actors[data->target].position.coordinates);
                if (((int)distanceXZ < 512) && ((g_actors[data->target].spawn.settings.spawnSetting4 & 2) != 0)) {
                    result = HoverGustaff_ApproachTarget(self);
                    if ((signed char)result != 0)
                        break;
                }
                result = GetHeadingTo(&g_actors[data->target].position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, (int)(short)result, 32);
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -320);
                collision = MoveEntityWithMapCollision((struct EntityBody *)self);
                if ((collision & COLLISION_WALL) == 0)
                    break;
                savedHeading = self->rotation.heading;
                ReflectAnglesOnCollision(&self->rotation, collision);
                data->savedHeadingData.heading.targetHeading = self->rotation.heading;
                self->rotation.heading = savedHeading;
                self->phase++;
                break;
            }
            self->phase = 0;
            break;
        case 2:
            if (TurnEntityToward((struct EntityBody *)self, data->savedHeadingData.heading.targetHeading, 32) == 0)
                self->phase = 0;
            break;
    }
    RaiseAreaSignal(data->areaSignal, 1 << data->target);
}

/* 0x800F1B3C */
void HoverGustaff_SprayFlames(Actor *self)
{
    uint32_t shotSetting;
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    uint32_t random;
    uint32_t nextRandom;
    int firstSpread;
    int secondSpread;
    signed char *spreads;
    short aimPoint[4];
    aimPoint[0] = 0;
    aimPoint[1] = 240;
    aimPoint[2] = 0;
    AimHoverGustaffPartAtPlayer(self, aimPoint, 4, 0);
    switch (self->phase) {
        case 0:
            self->animation = 12;
            data->timer = 60;
            self->phase = 1;
            return;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 13;
                self->phase = 2;
                return;
            }
            break;
        case 2:
            spreads = g_hoverGustaffShotSpreads;
            random = NEXT_RANDOM2();
            firstSpread = spreads[random & 3];
            nextRandom = NEXT_RANDOM_SEED2(random);
            g_randomSeed = nextRandom;
            secondSpread = spreads[nextRandom & 3];
            if ((g_frameCounter & 1) != 0) {
                shotSetting = g_frameCounter & 2;
                HoverGustaff_FireFlameSpray(self, firstSpread, secondSpread, shotSetting != 0);
            }
            data->timer--;
            if (*(signed char *)&data->timer == 0) {
                self->animation = 14;
                self->phase = 3;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                self->animation = 0;
            }
    }
}

signed char g_hoverGustaffShotSpreads[4] = {
    0,
    -32,
    0,
    32,
};

extern ActorSceneFunc g_hoverGustaffVariant1SceneVariants[];

/* 0x800F2FF0 */
void HoverGustaff_Variant1_RunVariant(Actor *self, EventScene *scene)
{
    g_hoverGustaffVariant1SceneVariants[self->variant](self, &g_eventScene);
}

/* 0x800EE020 */
void HoverGustaff_RemoveActorState(Actor *self)
{
    RemoveActor(self);
}
