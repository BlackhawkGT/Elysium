#include "angles.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "damaged_ship_smoke_work.h"
#include "data_ending_scene.h"
#include "data_flutter_fire.h"
#include "data_flutter_fire_arena.h"
#include "data_flutter_fire_data.h"
#include "data_flutter_fire_motion.h"
#include "data_flutter_fire_steps.h"
#include "data_flutter_work.h"
#include "data_scene_data.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_fire.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "player.h"
#include "player_struct.h"
#include "race_state.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "ps1_libgte.h"
#include "stage_data.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800E7120 */
uint32_t g_dataFlutterFireEyeFrames[6] = {
    0, 0, 1, 1, 2, 2,
};

extern Handler g_dataEndingSteps[];

/* 0x800E87BC */
void Data_FlutterFire_RunAlongRandomPath(Actor *self)
{
    switch (self->phase) {
        case 0:
            g_dataFlutterFireData->path = NEXT_RANDOM2() & 3;
            g_dataFlutterFireData->point = 0;
            g_dataFlutterFireData->waitTimer = NEXT_RANDOM2() & 3;
            self->phase++;
        case 1:
            g_dataPathMoves[(g_dataPathPoints[g_dataFlutterFireData->path][g_dataFlutterFireData->point].link &
                             0x3000) >>
                            12](self);
            break;
        case 2:
            if ((g_dataFlutterFireData->flagData.flagsWord & 2) == 0) {
                self->rotation.pitch = 0;
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                break;
            }
            if ((short)g_dataPathPoints[g_dataFlutterFireData->path][g_dataFlutterFireData->point].link < 0) {
                g_dataFlutterFireData->point =
                    g_dataPathPoints[g_dataFlutterFireData->path][g_dataFlutterFireData->point].link & 0xf;
                if (g_dataFlutterFireData->waitTimer != 0) {
                    g_dataFlutterFireData->waitTimer--;
                    self->phase = 1;
                    break;
                }
                self->rotation.pitch = 0;
                self->step = 6;
                ENTITY_RESET_PHASE(self);
                break;
            }
            g_dataFlutterFireData->point++;
            self->phase = 1;
            break;
    }
    PlayDataIdleSound(self);
}

/* 0x800E8EF8 */
void Data_FlutterFire_JumpAtPlayer(Actor *self)
{
    EntityPosition target;
    int chatterSounds[16] = { 0x156, 0x159, 0x15b, 0x156, 0x159, 0x15b, 0x156, 0x159,
                              0x15b, 0x156, 0x159, 0x15b, 0x156, 0x159, 0x15b, 0x159 };
    int stickResult;

    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            PlaySoundAt(chatterSounds[NEXT_RANDOM2() & 0xf], &self->position.coordinates);
            self->phase++;
        case 1:
            self->rotation.heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 256) {
                self->velocity.y = -400;
                self->airborne = 1;
                self->phase++;
            }
            Data_FlutterFire_StickToFloor(self, 2);
            break;
        case 2:
            if (g_dataFlutterFireData->hit.flags & HIT_TOUCH) {
                self->rotation.heading += ANGLE_180;
                self->phase++;
            } else {
                self->velocity.y += self->acceleration.y;
                MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                stickResult = Data_FlutterFire_StickToFloor(self, 2);
                if (self->airborne == 0) {
                    self->velocity.y = 0;
                    self->phase += 2;
                } else if (stickResult == 2) {
                    ReflectAnglesOnCollision(&self->rotation, self->mapCollision);
                    self->phase++;
                }
            }
            break;
        case 3:
            self->velocity.y += self->acceleration.y;
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            Data_FlutterFire_StickToFloor(self, 2);
            if (self->airborne == 0) {
                self->velocity.y = 0;
                self->phase++;
            }
            break;
        case 4:
            g_dataOrbitOffset = BuildScaledAngleVector(ANGLE_180, 1792);
            target.x.value = g_dataOrbitOffset.x + (g_dataHomeSpot[0] << 16);
            target.y.value = 0;
            target.z.value = g_dataOrbitOffset.z + (g_dataHomeSpot[2] << 16);
            if (Data_MoveTowardTarget(self, &target, 1) != 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            } else {
                Data_FlutterFire_StickToFloor(self, 2);
                if (self->airborne != 0) {
                    self->phase = 3;
                }
            }
            break;
    }
    if ((g_dataFlutterFireData->flagData.flagsWord & 2) == 0 && self->airborne == 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E9CF8 */
void Data_FlutterFire_Variant1_Smolder(Actor *self)
{
    Unit *smoke;
    uint32_t random;
    self->tint = ENTITY_TINT_HALF;
    if ((g_frameCounter & 7) == 0) {
        smoke = CreateStageUnit();
        if (smoke != 0) {
            smoke->flags = 1;
            smoke->type = 0x12;
            smoke->subtype = 1;
            smoke->variant = 3;
            random = NEXT_RANDOM2();
            smoke->position.x = self->position.components.x.parts.units - ((random & 0x1f) - 16);
            smoke->position.y = self->position.components.y.parts.units - ((random >> 5) & 7);
            smoke->position.z = self->position.components.z.parts.units - (((random >> 8) & 0x1f) - 16);
        }
    }
}

/* 0x800E8C0C */
void Data_FlutterFire_ClimbToPathPoint(Actor *self)
{
    DataPathPoint *points = g_dataPathPoints[0];
    EntityPosition target;
    target.x.value = DATA_PATH_POINT(g_dataFlutterFireData, points)->x * 0x10000;
    target.y.value = DATA_PATH_POINT(g_dataFlutterFireData, points)->y * 0x10000;
    target.z.value = DATA_PATH_POINT(g_dataFlutterFireData, points)->z * 0x10000;
    switch (self->subPhase) {
        case 0:
            if (target.y.value < self->position.components.y.value) {
                self->rotation.heading = 1024;
                self->rotation.pitch = -1024;
            } else {
                self->rotation.heading = -1024;
                self->rotation.pitch = 1024;
            }
            self->subPhase++;
            break;
        case 1:
            if (Data_MoveTowardTarget(self, &target, 0) != 0) {
                self->subPhase = 0;
                self->phase++;
                return;
            }
            break;
    }
}

/* 0x800E9B6C */
void Data_FlutterFire_HopAroundPlayer(Actor *self)
{
    EntityPosition *position;
    int playerDistance;

    switch (self->phase) {
        case 0:
            self->airborne = 1;
            self->velocity.y = -256;
            self->phase++;
        case 1:
            if (self->airborne != 0) {
                self->velocity.y += self->acceleration.y;
            }
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            position = &self->position.coordinates;
            self->rotation.heading = GetHeadingTo(position, &g_player.position.coordinates) - ANGLE_90;
            playerDistance = GetDistanceXZ(&g_player.position.coordinates, position);
            if (playerDistance > 128) {
                g_dataOrbitOffset.x =
                    self->position.coordinates.x.parts.units - g_player.position.coordinates.x.parts.units;
                g_dataOrbitOffset.y = 0;
                g_dataOrbitOffset.z =
                    self->position.coordinates.z.parts.units - g_player.position.coordinates.z.parts.units;
                VectorNormal(&g_dataOrbitOffset, &g_dataOrbitDirection);
                position->x.value = ((uint32_t)g_player.position.coordinates.x.parts.units << 16) +
                                    ((uint32_t)g_dataOrbitDirection.x << 11);
                self->position.coordinates.z.value = ((uint32_t)g_player.position.coordinates.z.parts.units << 16) +
                                                     ((uint32_t)g_dataOrbitDirection.z << 11);
            }
            if (self->airborne == 0) {
                self->velocity.y = -256;
                self->airborne = 1;
                return;
            }
            if (self->position.coordinates.y.value >= 0) {
                self->position.coordinates.y.value = 0;
                self->velocity.y = 0;
                self->airborne = 0;
            }
    }
}

/* 0x800E7DB8 */
void Data_FlutterFire_RunStep(Actor *self)
{
    uint16_t status;
    short fullLife;
    Unit *heldUnit;
    int hurt;
    int damageResult;
    Unit *unit;
    short healedLife;
    ResidualVector partPoint;
    status = (uint16_t)g_dataFlutterFireData->flagData.flagsWord;
    hurt = 0;
    if ((status & 1) == 0) {
        if ((status & 2) != 0) {
            damageResult = Data_FlutterFire_TakeDamage(self);
            if (damageResult == -1) {
                g_dataFlutterFireData->flagData.flagsWord &= ~2;
                g_dataFlutterFireData->stageUnit->state = 2;
                g_dataFlutterFireData->stageUnit = 0;
                g_dataFireStatus->firesBurning--;
            } else if (damageResult == 1) {
                hurt = 1;
            } else {
                if ((short)self->maxLife > self->life) {
                    self->life += 16;
                    if ((short)self->maxLife < self->life) {
                        self->life = self->maxLife;
                    }
                }
            }
        } else {
            if ((g_dataFlutterFireData->hit.flags & HIT_ATTACK) != 0) {
                g_dataFlutterFireData->flagData.flagsWord = status | 2;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
        }
        if (g_dataFireStatus->firesBurning == 0 && self->step == 8) {
            g_dataFlutterFireData->flagData.flagsWord |= 1;
            self->step = 8;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_dataFlutterFireSteps[self->step](self);
    if ((g_dataFlutterFireData->flagData.flagsWord & 1) == 0) {
        Data_FlutterFire_SetHitSphere(self);
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetEyesFrame(self, g_dataFlutterFireEyeFrames[self->animation]);
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    GetPointAlongModelPart(self, 6, -32, &partPoint);
    if (hurt) {
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = 1;
            unit->type = 0x12;
            unit->subtype = 1;
            /* The last halfword is copied even though the point helper leaves it untouched. */
            *(ResidualVector *)&unit->position = partPoint;
        }
    }
    if ((g_dataFlutterFireData->flagData.flagsWord & 2) != 0 && (heldUnit = g_dataFlutterFireData->stageUnit) != 0) {
        *(ResidualVector *)&heldUnit->position = partPoint;
        g_dataFlutterFireData->stageUnit->spawn.values.spawnValue = self->life >> 6;
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 24, 256, 0);
    }
}

/* 0x800E80BC */
void Data_FlutterFire_WanderAndChatter(Actor *self)
{
    uint32_t collision;
    int chirpSounds[4] = { 0x157, 0x15a, 0x15c, 0x15d };
    FlutterFireState *fire = &g_stageSharedValues.flutterFire;
    switch (self->phase) {
        case 0: {
            uint32_t seed;
            self->velocity.z = -192;
            self->animation = 1;
            seed = NEXT_RANDOM2();
            g_dataFlutterFireData->idleSoundTimer = (seed & 0x1f) + 120;
            self->phase++;
        }
        case 1: {
            uint32_t seed;
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            collision = Data_FlutterFire_ClampToArena(self);
            ReflectAnglesOnCollision(&self->rotation, collision);
            seed = NEXT_RANDOM2();
            self->rotation.heading += 128 - (seed & 0xff);
            if ((fire->dataFlags & 1) == 0) {
                if (g_dataFlutterFireData->idleSoundTimer == 0) {
                    g_dataFlutterFireData->idleSoundTimer = ((seed >> 8) & 0x1f) + 120;
                    PlaySoundAt(chirpSounds[seed >> 13 & 3], &self->position.coordinates);
                    return;
                }
                g_dataFlutterFireData->idleSoundTimer--;
            }
        }
    }
}

/* 0x800E9AC4 */
void Data_FlutterFire_Variant1_RunVariantStep(Actor *self)
{
    g_dataFlutterFireVariantSteps[self->variant][self->step](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 24, 256, 0);
    }
}

/* 0x800E9574 */
void Data_FlutterFire_SetHitSphere(Actor *self)
{
    uint32_t attackKind;
    uint32_t damage;
    uint32_t hitClass;
    uint32_t noLockOn;
    g_dataFlutterFireData->hit.x = self->previousPosition.x.parts.units;
    g_dataFlutterFireData->hit.z = self->previousPosition.z.parts.units;
    g_dataFlutterFireData->hit.flags = 0;
    dataHitSphereOffset = RotateVectorYXZ(&self->rotation, 0, -512, 0);
    dataHitSpherePosition.x = (short)(dataHitSphereOffset.x >> 16) + self->position.components.x.parts.units;
    dataHitSpherePosition.y = (short)(dataHitSphereOffset.y >> 16) + self->position.components.y.parts.units;
    dataHitSpherePosition.z = (short)(dataHitSphereOffset.z >> 16) + self->position.components.z.parts.units;
    if ((g_dataFlutterFireData->flagData.flagsWord & 2) != 0) {
        damage = 16;
        hitClass = HIT_CLASS_ENEMY;
        noLockOn = 0;
        attackKind = HIT_KNOCKDOWN | HIT_BODY;
    } else {
        damage = 0;
        hitClass = 0x200000;
        noLockOn = HIT_NO_LOCK_ON;
        attackKind = 0x40000;
    }
    AddHitSphere(&dataHitSpherePosition.x, &g_dataFlutterFireData->hit,
                 (uint32_t)self->index << 24 | hitClass | noLockOn | 8, attackKind | HIT_NO_DANGER_WARNING | damage);
}

/* 0x800E909C */
void UpdateData_Ending(Actor *self)
{
    DataSceneData *data = DATA_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_dataEndingStates[self->state](self, &g_eventScene);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
    }
    UpdateAnimationRootTransform(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 48, 192, 0);
    }
    AdvanceFaceAnimation(self, &data->face);
}

/* 0x800E92C0 */
void Data_Ending_RunStep(Actor *self, void *scene)
{
    g_dataEndingSteps[self->step](self, &g_eventScene);
}
