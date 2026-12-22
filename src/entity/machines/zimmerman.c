#include "actor_animation_status.h"
#include "angles.h"
#include "boss_functions.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_helpers.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "machine_functions.h"
#include "machine_master_callbacks.h"
#include "main_resource_bits.h"
#include "mammoo.h"
#include "menu_data.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"
#include "zimmerman_variant1_states.h"
#include "zimmerman_variant1_steps.h"

typedef struct {
    int x, y, z;
} SavedPosition;

typedef struct {
    uint32_t a, b;
} RotationCopy;

/* 0x800F2A20 */
uint32_t Zimmerman_FlyTowardPoint(Actor *self, EntityPosition *target, int topSpeed)
{
    EntityPosition *position;
    uint32_t pitch;
    uint32_t result;
    int distance;
    uint32_t heading;
    EntityRotation angles;
    result = 0;
    switch (self->subPhase) {
        case 0:
            self->animation = 0;
            self->subPhase = 1;
        case 1:
            self->velocity.z += self->acceleration.z;
            if (self->velocity.z <= topSpeed) {
                self->velocity.z = topSpeed;
            }
            distance = GetDistance3D(&self->position.coordinates, target);
            if ((uint32_t)distance < (uint32_t)(int)ZIMMERMAN_DATA(self)->moveHeading) {
                self->subPhase = 2;
                result = 1;
            }
            break;
        case 2:
            self->velocity.z -= self->acceleration.z;
            if (self->velocity.z >= 0) {
                self->velocity.z = 0;
                result = 2;
            }
            break;
    }
    position = &self->position.coordinates;
    heading = GetHeadingTo(target, position);
    TurnEntityToward((struct EntityBody *)self, heading, self->turnSpeed);
    angles.heading = self->rotation.heading;
    pitch = GetPitchTo(position, target);
    angles.pitch = (short)pitch + ANGLE_180;
    angles.roll = 0;
    MovePositionByRotation(position, &angles, 0, 0, self->velocity.z);
    return result;
}

/* 0x800F2B7C */
int Zimmerman_MoveTowardPoint(Actor *self, EntityPosition *target, int speed)
{
    EntityPosition *position;
    int result;
    int heading;
    EntityRotation angle;
    result = 0;
    position = &self->position.coordinates;
    if ((uint32_t)(GetDistance3D(position, target) * 16 + speed) <= (uint32_t)(speed * 2)) {
        result = 1;
        position->x.value = target->x.value;
        self->position.components.y.value = target->y.value;
        self->position.components.z.value = target->z.value;
        self->velocity.z = 0;
    }
    heading = GetHeadingTo(target, position);
    TurnEntityToward((struct EntityBody *)self, heading, self->turnSpeed);
    angle.heading = self->rotation.heading;
    angle.pitch = GetPitchTo(position, target) + ANGLE_180;
    angle.roll = 0;
    MovePositionByRotation(position, &angle, 0, 0, -speed);
    return result;
}

/* 0x800F28E0 */
uint32_t Zimmerman_WalkToPoint(Actor *self, EntityPosition *target, int topSpeed)
{
    uint32_t result;
    int targetZ;
    uint32_t heading;
    result = 0;
    switch (self->subPhase) {
        case 0:
            self->animation = 0;
            self->subPhase = 1;
        case 1:
            self->velocity.z += self->acceleration.z;
            if (self->velocity.z <= topSpeed) {
                self->velocity.z = (short)topSpeed;
            }
            if (GetDistanceXZ(&self->position.coordinates, target) <= ZIMMERMAN_DATA(self)->moveHeading) {
                self->subPhase = 2;
                result = 1;
            }
            break;
        case 2:
            self->velocity.z -= self->acceleration.z;
            if (self->velocity.z >= 0) {
                self->position.components.x.value = target->x.value;
                targetZ = target->z.value;
                self->position.components.z.value = targetZ;
                self->velocity.z = 0;
                result = 2;
            }
            break;
    }
    heading = (uint32_t)GetHeadingTo(target, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, self->turnSpeed);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    return result;
}

/* 0x800F1D34 */
void Zimmerman_ReactToMiss(Actor *self)
{
    ZimmermanData *data = ZIMMERMAN_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 6;
        PlaySoundAt(SOUND_ZIMMERMAN_MISS, &self->position.coordinates);
        self->velocity.y = 0;
        ENTITY_START_PHASE(self, 1);
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Zimmerman_PickClosestWaypoint(self, data);
        self->animation = 0;
    }
}

/* 0x800F2F3C */
uint32_t Zimmerman_IsCrateUnavailable(Model *self)
{
    if ((self->flags & 1) != 0 && self->type == 0x25 && (uint16_t)self->spawn.values.spawnValue == 0) {
        return 0;
    }
    return 0xffffffff;
}

/* 0x800F36C0 */
void Zimmerman_SpawnSmoke(Actor *self, short dx, short dz, uint16_t riseSpeed)
{
    Model *smoke;
    smoke = CreateStageModel();
    if (smoke != 0) {
        smoke->flags = 1;
        smoke->type = 0x26;
        smoke->subtype = 0;
        smoke->variant = 1;
        smoke->position.components.x.parts.units = self->position.components.x.parts.units + dx;
        smoke->position.components.y.parts.units = self->position.components.y.parts.units;
        smoke->position.components.z.parts.units = self->position.components.x.parts.units + dz;
        smoke->velocity.y = riseSpeed;
        smoke->velocity.z = 0;
        smoke->rotation.heading = self->rotation.heading;
    }
}

/* 0x800F1880 */
void Zimmerman_ReleasePilots(Actor *self)
{
    ZimmermanData *data = ZIMMERMAN_DATA(self);
    if (self->phase == 0) {
        data->status = 1;
        self->animation = 1;
        self->velocity.y = 0;
        ENTITY_START_PHASE(self, 1);
        return;
    }
    if ((signed char)self->animationPose == 10 && (data->status & 1) != 0) {
        Zimmerman_ReleaseChildActors(self, data);
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Zimmerman_PickClosestWaypoint(self, data);
    }
}

/* 0x800F22B0 */
void Zimmerman_GrabPlayer(Actor *self)
{
    ZimmermanData *data = ZIMMERMAN_DATA(self);
    EntityPosition *position;
    uint32_t r;
    int velocity;
    RaiseAreaSignal(data->areaSignal, 2);
    switch (self->phase) {
        case 0:
            data->status = 8;
            self->animation = 5;
            r = NEXT_RANDOM2();
            self->spawn.settings.spawnSetting3 = ((0x77777777 >> (r & 0x1f)) & 1) + 1;
            ENTITY_START_PHASE(self, 1);
            PlaySoundAt(SOUND_ZIMMERMAN_GRAB, &self->position.coordinates);
            PlaySoundAt(0x113, &self->position.coordinates);
            SetGameFlag(FLAG_ZIMMERMAN_SCENE_REQUESTED);
            data->turnTimer = 15;
            break;
        case 1:
            velocity = (uint16_t)self->velocity.y;
            self->previousAnimation = ANIMATION_NONE;
            velocity -= 32;
            self->velocity.y = velocity;
            if ((int16_t)velocity < -256) {
                self->velocity.y = -256;
            }
            self->position.components.y.value += self->velocity.y * 4096;
            if (--data->turnTimer == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (self->animationFrame == 17) {
                PlaySoundAt(0x115, &self->position.coordinates);
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->status &= ~8;
                self->animation = 4;
                self->spawn.settings.spawnSetting3 = 0;
                ENTITY_START_PHASE(self, 3);
            }
            break;
        case 3:
            position = &self->position.coordinates;
            r = GetHeadingTo(&g_player.position.coordinates, position);
            MovePositionAtHeading(position, r, 0, 0, 384);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                Zimmerman_PickClosestWaypoint(self, data);
            }
            break;
    }
}

/* 0x800F2588 */
void Zimmerman_StaggerFromHit(Actor *self)
{
    int holding;
    ZimmermanData *data = ZIMMERMAN_DATA(self);
    if (self->phase == 0) {
        holding = data->status;
        if ((holding & 2) != 0) {
            ReleaseHeldModel(self, data);
        }
        if ((holding & 1) != 0) {
            Zimmerman_ReleaseChildActors(self, data);
        }
        data->status = 4;
        self->animation = 7;
        data->damageTaken = 0;
        ENTITY_START_PHASE(self, 1);
    } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Zimmerman_PickClosestWaypoint(self, data);
    }
    self->velocity.z += 24;
    if ((short)self->velocity.z >= 0) {
        self->velocity.z = 0;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800F34C0 */
void Zimmerman_Variant1_Die(Actor *self)
{
    Model *spawned;
    EntityPosition *position;
    ZimmermanData *data = ZIMMERMAN_DATA(self);
    if (self->step == 0) {
        data->status = 4;
        self->previousAnimation = ANIMATION_NONE;
        self->animation = 7;
        data->moveHeading = self->rotation.heading;
        self->step = 1;
        self->collisionShape = &g_zimmermanVariant1DownedCollisionShape;
        CountEnemyDefeat();
    } else if ((signed char)self->animationPose > 21 || (data->contact & 2) != 0) {
        spawned = CreateCommonModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 7;
            spawned->spawnFlags |= 2;
            spawned->variant = 0;
            spawned->position = self->position;
            spawned->spawn.values.spawnValue = 192;
            spawned->spawn.values.spawnValue2 = 4;
        }
        Zimmerman_SpawnSmoke(self, 0, 0, 48);
        Zimmerman_SpawnSmoke(self, 160, 128, 64);
        Zimmerman_SpawnSmoke(self, -128, 64, 48);
        RemoveActor(self);
        return;
    }
    self->velocity.y += 16;
    self->rotation.heading += 24;
    self->rotation.roll += 24;
    position = &self->position.coordinates;
    MovePositionAtHeading(position, data->moveHeading, 0, self->velocity.y, self->velocity.z);
    if ((data->turnTimer & 3) == 0) {
        spawned = CreateStageModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 3;
            spawned->spawnFlags |= 2;
            spawned->variant = 0;
            spawned->position.coordinates = *position;
            spawned->spawn.settings.spawnSetting = 0;
            spawned->spawn.settings.spawnSetting2 = 0;
            spawned->spawn.values.spawnValue2 = 4;
        }
    }
    data->turnTimer++;
    Zimmerman_MoveWithCollision(self);
}

/* 0x800F17BC */
void Zimmerman_MoveToReleasePoint(Actor *actor)
{
    int result;
    EntityPosition home = {0}; /* original stack */
    ZimmermanData *data = ZIMMERMAN_DATA(actor);
    home.x.parts.units = actor->headPitchData.homeX;
    home.z.parts.units = actor->headTurnData.homeZ;
    ReadDefensePlatformFractions(&home, 0x1F800368); /* original stack */
    if (actor->phase == 0) {
        data->status = 1;
        actor->turnSpeed = 48;
        actor->velocity.y = 0;
        actor->acceleration.z = -24;
        result = ComputeFixedPointProjectionTerm(-384, 24);
        data->moveHeading = result >> 16;
        ENTITY_START_PHASE(actor, 1);
    }
    result = Zimmerman_WalkToPoint(actor, &home, -384);
    if (result == 2) {
        actor->step = 1;
        ENTITY_RESET_PHASE(actor);
        if (*(uint16_t *)data->pilotIndices == 0) {
            Zimmerman_PickClosestWaypoint(actor, data);
        }
    }
}

/* 0x800F119C */
void UpdateZimmerman(Actor *self)
{
    ZimmermanData *data;
    int holding;
    PartPoint point;
    EntityStats *stats;
    self->previousAnimation = self->animation;
    data = ZIMMERMAN_DATA(self);
    *(SavedPosition *)&self->previousPosition = *(SavedPosition *)&self->position;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_zimmermanStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        SetOriginalStackRootTransformCaller(0x1F800388, OriginalActorAddress(self) + 0x14C, 0); /* original stack */
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        if ((g_frameCounter & 1) && data->damageTaken != 0) {
            data->damageTaken--;
        }
        if (self->animation == 0) {
            if (data->soundTimer == 0) {
                PlaySoundAt(0x128, &self->position.coordinates);
                data->soundTimer = 21;
            } else {
                data->soundTimer--;
            }
        }
        holding = data->status;
        if (holding & 1) {
            int i;
            int previousIndex;
            int handle;
            Actor *pilot;
            i = 1;
            do {
                handle = data->pilotIndices[i];
                if (handle != 0) {
                    pilot = &g_actors[handle - ACTOR_FIRST_INDEX];
                    if (pilot->flags & ENTITY_ACTIVE) {
                        point = g_zimmermanHoldPoints[i];
                        TransformPointByModelPart(self, point.part, &point, &point);
                        pilot->position.components.x.parts.units = point.x;
                        pilot->position.components.y.parts.units = point.y;
                        pilot->position.components.z.parts.units = point.z;
                        pilot->rotation.heading = self->rotation.heading;
                    } else {
                        data->pilotIndices[i] = 0;
                    }
                }
                previousIndex = i;
                i--;
            } while (previousIndex != 0);
        }
        if (holding & 2) {
            Model *held = &g_models[data->crate];
            if (held->flags & ENTITY_ACTIVE) {
                Zimmerman_PlaceObjectBetweenParts(self, held, &g_zimmermanHoldPoints[2]);
            }
        }
        if (holding & 8) {
            Zimmerman_PlaceObjectBetweenParts(
                self, (uint8_t *)&g_player,
                &g_zimmermanHoldPoints[2 + (signed char)self->spawn.settings.spawnSetting3]);
        }
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        stats = g_entityStats[self->type];
        point.x = self->position.components.x.parts.units;
        point.y = self->position.components.y.parts.units;
        point.z = self->position.components.z.parts.units;
        AddHitSphere(&point.x, &data->hit, ((uint32_t)self->index << 24) | (HIT_RECORD_ATTACKER_DIRECTION | 0x400010),
                     stats->contactDamage | HIT_BODY);
        WriteOriginalStackBeforeShadow(self, 64, 256, 0, 64); /* original stack */
        AddShadow((struct EntityBody *)self, 64, 256, 0);
    }
}

/* 0x800F24B8 */
uint32_t Zimmerman_TurnAwayIfAgainstWall(Actor *self)
{
    if ((ZIMMERMAN_DATA(self)->contact & 1) != 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
        return 1;
    }
    return 0;
}

/* 0x800F3064 */
uint32_t Zimmerman_MoveWithCollision(Actor *self)
{
    uint32_t collision;
    ZimmermanData *data = ZIMMERMAN_DATA(self);
    data->contact = 0;
    collision = TestEntityMapCollision((EntityBody *)self);
    if ((collision & COLLISION_OFF_MAP) != 0) {
        data->contact |= 8;
    }
    if ((int)collision < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        self->mapCollision = collision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact |= 1;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->contact |= 2;
        }
    }
    return 0;
}

/* 0x800F2E10 */
void Zimmerman_PlaceObjectBetweenParts(Actor *self, EntityBody *carried, const PartPoint *point)
{
    PartPoint ends[2];
    ends[0] = *point;
    TransformPointByModelPart(self, 1, &ends[0], &ends[0]);
    ends[1] = *point;
    TransformPointByModelPart(self, 3, &ends[1], &ends[1]);
    *(SavedPosition *)&carried->previousPosition = *(SavedPosition *)&carried->position;
    SAVE_PREVIOUS_FACING(carried);
    carried->position.components.x.parts.units = (ends[0].x + ends[1].x) >> 1;
    carried->position.components.y.parts.units = (ends[0].y + ends[1].y) >> 1;
    carried->position.components.z.parts.units = (ends[0].z + ends[1].z) >> 1;
    carried->rotation.pitch =
        (GetPitchTo(&carried->position.coordinates, &self->position.coordinates) + ANGLE_180) & 0x3ff;
}

/* 0x800F312C */
int Zimmerman_TakeDamage(Actor *self)
{
    int value;
    uint32_t hit;
    uint32_t damage;
    int hitResult;
    ZimmermanData *data = (ZimmermanData *)&self->data;
    hitResult = 0;
    hit = ZIMMERMAN_DATA(self)->hit.flags;
    damage = hit & 0xfff;
    if (((data->status & ZIMMERMAN_IGNORES_HITS) != 0) || (g_eventSceneFlags != 0)) {
        return 0;
    }
    if (damage != 0) {
        value = 0x8d;
        if (data->damageTaken + damage >= 72) {
            hitResult = 1;
        } else {
            data->damageTaken += (char)damage;
        }
        if ((hit & HIT_HEAVY) != 0) {
            hitResult = 1;
            value = 0x8e;
        }
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(value, &self->position.coordinates);
        value = AddEntityLife(self, -damage);
        if (value != 0) {
            hitResult = 2;
        }
    }
    return hitResult;
}

/* 0x800F1728 */
void Zimmerman_RunStep(Actor *self)
{
    int hit;
    hit = Zimmerman_TakeDamage(self);
    switch (hit) {
        case 1:
            self->step = 8;
            ENTITY_RESET_PHASE(self);
            break;
        case 2:
            ENTITY_START_STATE(self, 2);
            Zimmerman_Die(self);
            return;
    }
    g_zimmermanSteps[(uint8_t)self->step](self);
    Zimmerman_MoveWithCollision(self);
}

/* 0x800F33E0 */
void Zimmerman_Variant1_RunStep(Actor *self)
{
    g_zimmermanVariant1Steps[self->step](self);
    Zimmerman_MoveWithCollision(self);
}

/* 0x800F2268 */
uint32_t Zimmerman_CanTargetPlayer(void)
{
    int action;
    action = g_playerAction;
    if (g_player.life >= 0 && g_playerInvincibleSigned == 0 && action != 14 && action != 15) {
        return 1;
    }
    return 0;
}

/* 0x800F1DAC */
void Zimmerman_TurnAwayFromWall(Actor *self)
{
    uint32_t collision;
    int turn;
    uint32_t heading;
    EntityPosition awayPoint;
    ZimmermanData *data;
    data = ZIMMERMAN_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        collision = self->mapCollision;
        awayPoint.z.value = 0;
        awayPoint.x.value = 0;
        if ((collision & COLLISION_WALL_PLUS_X) != 0) {
            awayPoint.x.value = -0x1000000;
        }
        if ((collision & COLLISION_WALL_MINUS_X) != 0) {
            awayPoint.x.value = 0x1000000;
        }
        if ((collision & COLLISION_WALL_PLUS_Z) != 0) {
            awayPoint.z.value = -0x1000000;
        }
        if ((collision & COLLISION_WALL_MINUS_Z) != 0) {
            awayPoint.z.value = 0x1000000;
        }
        awayPoint.x.value += self->position.components.x.value;
        awayPoint.z.value += self->position.components.z.value;
        heading = GetHeadingTo(&awayPoint, &self->position.coordinates);
        turn = ShortestAngleDelta12(self->rotation.heading, heading);
        self->turnSpeed = turn < 0 ? -48 : 48;
        self->velocity.y = 0;
        ENTITY_START_PHASE(self, 1);
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    self->rotation.heading += self->turnSpeed;
    if ((data->contact & 1) == 0) {
        Zimmerman_PickClosestWaypoint(self, data);
    }
}

/* 0x800F1500 */
void Zimmerman_Init(Actor *self)
{
    ZimmermanData *data;
    EntityStats *stats;
    Actor *pilot;
    PilotSetup *setup;
    unsigned int i;
    int flag;
    int life;
    data = ZIMMERMAN_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    *(int *)&self->velocity = 0;
    *(int *)&self->velocity.z = 0;
    *(int *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_zimmermanCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->homeX = self->position.components.x.parts.units;
    data->homeZ = self->position.components.z.parts.units;
    data->areaSignal = FindAreaSignalForEntity(self, 0);
    setup = &g_zimmermanPilotSetups[(signed char)self->spawn.settings.spawnSetting];
    for (i = 2; i-- > 0;) {
        data->pilotIndices[i] = 0;
        flag = setup->stageFlag + i;
        if (IsStageFlagSet(flag) != 0) {
            pilot = CreateActor();
            if (pilot != 0) {
                pilot->flags = 1;
                pilot->spawnFlags |= 2;
                pilot->type = 0x2d;
                pilot->subtype = 1;
                pilot->variant = 3;
                pilot->spawn.settings.spawnSetting = 0;
                pilot->position.coordinates = self->position.coordinates;
                COPY_FACING(pilot->rotation, self->rotation);
                pilot->spawn.settings.spawnSetting = setup->spawnSetting;
                pilot->spawn.settings.spawnSetting2 = setup->spawnSetting2;
                pilot->spawn.settings.spawnSetting3 = self->index;
                pilot->spawn.settings.spawnSetting4 = flag;
                pilot->headPitchData.homeX = setup->x;
                pilot->headTurnData.homeZ = setup->z;
                TrackCountingSpawn(pilot, flag);
                ClearStageFlag(flag);
                data->pilotIndices[i] = pilot->index;
            }
        }
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800F3204 */
void UpdateZimmerman_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousAnimation = self->animation;
    *(SavedPosition *)&self->previousPosition = *(SavedPosition *)&self->position;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_zimmermanVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        AddShadow((struct EntityBody *)self, 64, 256, 0);
    }
}

/* 0x801058B0 */
PilotSetup g_zimmermanPilotSetups[6] = {
    /* 0 */ { 2, 1, 16, -2048, 1536 },
    /* 1 */ { 2, 2, 16, -2048, -1536 },
    /* 2 */ { 0, 0, 16, 0, 0 },
    /* 3 */ { 2, 0, 16, 1600, 512 },
    /* 4 */ { 0, 0, 18, 0, 0 },
    /* 5 */ { 2, 0, 18, 1600, 512 },
};

/* 0x801058E0 */
CollisionShape g_zimmermanCollisionShape = { -80, 80, -64, 160, -80, 80 };

/* 0x80105950 */
ActorFunc g_zimmermanStates[] = {
    Zimmerman_Init,
    Zimmerman_RunStep,
    Zimmerman_Die,
    RemoveActorState,
};

/* 0x80105990 */
CollisionShape g_zimmermanVariant1DownedCollisionShape = { -80, 80, -64, 16, -80, 80 };

/* 0x8010599C */
int16_t g_unusedZimmermanDownedData[20] = {
    24, 72, 0, 2, -24, 72, 0, 4, 0, 450, 0, 0, 0, 380, 0, 0, 0, 300, 0, 0,
};

/* 0x801059C4 */
ActorFunc g_zimmermanVariant1States[] = {
    Zimmerman_Variant1_Init,
    Zimmerman_Variant1_RunStep,
    Zimmerman_Variant1_Die,
    RemoveActorState,
};

/* Dead code - home is filled in but never used. */
/* 0x800F342C */
void Zimmerman_Variant1_FlyForwardUntilFlag690(Actor *self)
{
    int flagSet;
    EntityPosition home;
    ZimmermanData *data = ZIMMERMAN_DATA(self);
    home.x.parts.units = self->headPitchData.homeX;
    home.z.parts.units = self->headTurnData.homeZ;
    if (self->phase == 0) {
        data->status = 1;
        self->turnSpeed = 48;
        self->velocity.y = 0;
        self->acceleration.z = -24;
        ENTITY_START_PHASE(self, 1);
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -384);
    flagSet = IsGameFlagSet(0x690);
    if (flagSet != 0) {
        ENTITY_START_STATE(self, 2);
    }
}

/* Only the whole units of home are set; the walk helper reads the fractions as they are. */
/* 0x800F24E4 */
void Zimmerman_ReturnHomeAndRemove(Actor *self)
{
    int result;
    EntityPosition home = {0}; /* original stack */
    ZimmermanData *data = ZIMMERMAN_DATA(self);
    home.x.parts.units = data->homeX;
    home.z.parts.units = data->homeZ;
    ReadDefensePlatformFractions(&home, 0x1F800368); /* original stack */
    if (self->phase == 0) {
        data->status = 0;
        self->turnSpeed = 48;
        self->velocity.y = 0;
        self->acceleration.z = -24;
        data->moveHeading = ComputeFixedPointProjectionTerm(-384, 24) >> 16;
        ENTITY_START_PHASE(self, 1);
    }
    result = Zimmerman_WalkToPoint(self, &home, -384);
    if (result != 0) {
        ENTITY_START_STATE(self, 3);
    }
}

/* 0x800F1ECC */
void Zimmerman_HuntPlayer(Actor *self)
{
    EntityPosition target;
    EntityPosition lookFrom;
    ZimmermanData *data;
    int distance; /* The height gap in phase 2, then the ground distance to the target. */
    data = ZIMMERMAN_DATA(self);
    target = g_player.position.coordinates;
    if (self->variant == 1) {
        target.y.value -= 0x2580000;
    } else {
        target.y.value -= 0x1900000;
    }
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 0;
            self->turnSpeed = g_zimmermanTurnSpeeds[NEXT_RANDOM2() & 0xf];
            data->turnTimer = g_zimmermanTurnTimes[NEXT_RANDOM2() & 0xf];
            self->acceleration.z = -24;
            self->velocity.y = 0;
            data->moveHeading = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (!(ReadAreaSignal(data->areaSignal, 0) & 2) && self->variant != 1) {
                if (GetDistanceXZ(&self->position.coordinates, &target) < 512) {
                    lookFrom = self->position.coordinates;
                    lookFrom.y.value += 0x1900000;
                    if (IsOffScreenAndFar(&lookFrom, 0) == 0 && Zimmerman_CanTargetPlayer() != 0) {
                        self->animation = 2;
                        self->phase = 2;
                        RaiseAreaSignal(data->areaSignal, 2);
                        PlaySoundAt(SOUND_ZIMMERMAN_GRAB_ATTEMPT, &self->position.coordinates);
                    }
                }
            }
            break;
        case 2:
            RaiseAreaSignal(data->areaSignal, 2);
            if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                distance = self->position.components.y.parts.units - target.y.parts.units;
                if (GetDistanceXZ(&self->position.coordinates, &target) < 160 && (uint32_t)(distance + 96) < 192) {
                    if (Zimmerman_CanTargetPlayer() != 0) {
                        self->step = 6;
                        ENTITY_RESET_PHASE(self);
                        return;
                    }
                } else {
                    self->phase = 3;
                }
            }
            break;
        case 3:
            self->animation = 6;
            self->phase = 4;
            PlaySoundAt(SOUND_ZIMMERMAN_MISS, &self->position.coordinates);
            break;
        case 4:
            if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                self->animation = 0;
                self->phase = 1;
            }
            break;
    }
    distance = GetDistanceXZ(&self->position.coordinates, &target);
    if (distance != 0) {
        if (Zimmerman_FlyTowardPoint(self, &target, -384) != 0) {
            self->subPhase = 1;
        }
    } else if (Zimmerman_WalkToPoint(self, &target, -384) != 0) {
        self->subPhase = 1;
    }
    if (--data->turnTimer == 0) {
        self->turnSpeed = g_zimmermanTurnSpeeds[NEXT_RANDOM2() & 0xf];
        data->turnTimer = g_zimmermanTurnTimes[NEXT_RANDOM2() & 0xf];
        if (self->animation == 0) {
            Zimmerman_PickClosestWaypoint(self, data);
        }
    }
    Zimmerman_TurnAwayIfAgainstWall(self);
}

/* 0x800F2664 */
void Zimmerman_Die(Actor *self)
{
    ZimmermanData *data;
    Actor *spawnedActor;
    Model *spawnedModel;
    EntityPosition *position;
    uint32_t oldStatus;
    data = ZIMMERMAN_DATA(self);
    if (self->step == 0) {
        oldStatus = data->status;
        if ((oldStatus & 2) != 0) {
            ReleaseHeldModel(self, data);
        }
        if ((oldStatus & 1) != 0) {
            Zimmerman_ReleaseChildActors(self, data);
        }
        data->status = 4;
        self->previousAnimation = ANIMATION_NONE;
        self->animation = 7;
        data->moveHeading = self->rotation.heading;
        self->step = 1;
        self->collisionShape = &g_zimmermanDownedCollisionShape;
        CountEnemyDefeat();
    } else if ((signed char)self->animationPose > 21 || (data->contact & 2) != 0) {
        spawnedModel = CreateCommonModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->type = 7;
            spawnedModel->spawnFlags |= 2;
            spawnedModel->variant = 0;
            spawnedModel->position.coordinates = self->position.coordinates;
            spawnedModel->spawn.values.spawnValue = 192;
            spawnedModel->spawn.values.spawnValue2 = 4;
        }
        spawnedActor = CreateActor();
        if (spawnedActor != 0) {
            spawnedActor->flags = 1;
            spawnedActor->spawnFlags |= 2;
            spawnedActor->type = 0x2d;
            spawnedActor->subtype = 0;
            spawnedActor->variant = 0x80;
            spawnedActor->spawn.settings.spawnSetting = 0;
            spawnedActor->position.coordinates = self->position.coordinates;
            spawnedActor->rotation.heading = self->rotation.heading;
        }
        RemoveActor(self);
        return;
    }
    self->velocity.y += 16;
    self->rotation.heading += 24;
    self->rotation.roll += 24;
    position = &self->position.coordinates;
    MovePositionAtHeading(position, data->moveHeading, 0, self->velocity.y, self->velocity.z);
    if ((data->turnTimer & 3) == 0) {
        spawnedModel = CreateStageModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->type = 3;
            spawnedModel->spawnFlags |= 2;
            spawnedModel->variant = 0;
            spawnedModel->position.coordinates = *position;
            spawnedModel->spawn.settings.spawnSetting = 0;
            spawnedModel->spawn.settings.spawnSetting2 = 0;
            spawnedModel->spawn.values.spawnValue2 = 4;
        }
    }
    data->turnTimer++;
    Zimmerman_MoveWithCollision(self);
}

/* 0x800F32FC */
void Zimmerman_Variant1_Init(Actor *self)
{
    EntityStats *stats;

    int life;
    int attached;
    ZimmermanData *data = ZIMMERMAN_DATA(self);
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_zimmermanVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->homeX = self->position.components.x.parts.units;
    data->homeZ = self->position.components.z.parts.units;
    data->areaSignal = FindAreaSignalForEntity(self, 0);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F191C */
void Zimmerman_LiftAndThrowCrate(Actor *self)
{
    EntityPosition target;
    ZimmermanData *data;
    Model *crate;
    int result;
    data = ZIMMERMAN_DATA(self);
    crate = &g_models[data->crate];
    target.x.value = crate->position.components.x.value;
    target.y.value = crate->position.components.y.value;
    target.z.value = crate->position.components.z.value;
    RaiseAreaSignal(data->areaSignal, 1);
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->turnSpeed = 48;
            self->velocity.y = 0;
            self->acceleration.z = -16;
            data->moveHeading = ComputeFixedPointProjectionTerm(-256, 16) >> 16;
            ENTITY_START_PHASE(self, 1);
        case 1:
            result = Zimmerman_WalkToPoint(self, &target, -256);
            if (self->variant != 2) {
                if (result == 2) {
                    ENTITY_START_PHASE(self, result);
                }
            } else if (result != 0) {
                self->subPhase = 1;
            }
            Zimmerman_TurnAwayIfAgainstWall(self);
            if (Zimmerman_IsCrateUnavailable(crate) != 0) {
                Zimmerman_PickClosestWaypoint(self, data);
                return;
            }
            break;
        case 2:
            target.y.value -= 0x1e00000;
            if (Zimmerman_FlyTowardPoint(self, &target, -256) == 2) {
                if (target.y.parts.units == self->position.components.y.parts.units) {
                    ENTITY_START_PHASE(self, 4);
                } else {
                    ENTITY_START_PHASE(self, 3);
                }
            }
            if ((data->contact & 2) || Zimmerman_IsCrateUnavailable(crate) != 0) {
                Zimmerman_PickClosestWaypoint(self, data);
                return;
            }
            break;
        case 3:
            target.y.value -= 0x1e00000;
            if (Zimmerman_MoveTowardPoint(self, &target, 128) != 0) {
                ENTITY_START_PHASE(self, 4);
            }
        case 4:
            result = ShortestAngleDelta12(self->rotation.heading & 0x3ff, crate->rotation.heading & 0x3ff);
            if ((unsigned)(result + 48) >= 96) {
                self->rotation.heading += result > 0 ? 48 : -48;
            } else {
                self->rotation.heading += result;
                ACTOR_PHASE_PAIR(self)++;
            }
            if (Zimmerman_IsCrateUnavailable(crate) != 0) {
                Zimmerman_PickClosestWaypoint(self, data);
                return;
            }
            break;
        case 5:
            self->animation = 2;
            ENTITY_START_PHASE(self, 6);
            PlaySoundAt(SOUND_ZIMMERMAN_GRAB_ATTEMPT, &self->position.coordinates);
            return;
        case 6:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                if (Zimmerman_IsCrateUnavailable(crate) == 0) {
                    result = crate->position.components.y.parts.units - self->position.components.y.parts.units;
                    if (result > 310 && result < 512) {
                        crate->spawn.settings.spawnSetting = 1;
                        crate->rotation.heading = self->rotation.heading;
                        data->status |= ZIMMERMAN_CARRYING_CRATE;
                        self->velocity.y = 0;
                        self->animation = 3;
                        ENTITY_START_PHASE(self, 7);
                        PlaySoundAt(SOUND_ZIMMERMAN_GRAB, &self->position.coordinates);
                        return;
                    }
                }
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 7:
            if ((signed char)self->animationPose >= 5) {
                self->velocity.y -= 32;
                if (self->velocity.y < -512) {
                    self->velocity.y = -512;
                }
                self->position.components.y.value += self->velocity.y << 12;
            }
            if (self->animationFrame == 17) {
                PlaySoundAt(0x115, &self->position.coordinates);
            }
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                if ((crate->flags & 1) && crate->type == 0x25 &&
                    (signed char)crate->spawn.settings.spawnSetting2 == 0) {
                    crate->spawn.settings.spawnSetting = 2;
                    crate->velocity.y = -1152;
                    crate->velocity.z = 512;
                    crate->rotation.heading = self->rotation.heading;
                }
                self->animation = 4;
                data->status &= ~ZIMMERMAN_CARRYING_CRATE;
                ENTITY_START_PHASE(self, 8);
                return;
            }
            break;
        case 8:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                Zimmerman_PickClosestWaypoint(self, data);
                self->animation = 0;
            }
            break;
    }
}

/* 0x80105984 */
CollisionShape g_zimmermanVariant1CollisionShape = { -80, 80, -64, 160, -80, 80 };

/* 0x800F2C6C */
void Zimmerman_PickClosestWaypoint(Actor *self, ZimmermanData *data)
{
    Model *entityModel;
    SmallEntity *entitySmallEntity;
    short *members;
    int bestDistance;
    int distance;
    uint32_t closest;
    int remaining;
    int again;
    if ((signed char)self->spawn.settings.spawnSetting2 != 0 || self->variant == 3) {
        self->step = 7;
        ENTITY_RESET_PHASE(self);
        return;
    }
    if ((ReadAreaSignal(data->areaSignal, 0) & 1) == 0 && self->variant != 2) {
        if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
            entitySmallEntity = &g_smallEntities[self->spawn.settings.spawnSetting4 - SMALL_ENTITY_FIRST_INDEX];
            members = (short *)&entitySmallEntity->position;
            if ((signed char)entitySmallEntity->spawn.settings.spawnSetting != 0) {
                closest = 0;
                bestDistance = 0x7fffffff;
                remaining = 3;
                do {
                    if (*members > 0) {
                        entityModel = &g_models[(*members & 0xff) - MODEL_FIRST_INDEX];
                        if ((entityModel->flags & ENTITY_ACTIVE) != 0 &&
                            entityModel->spawn.settings.spawnSetting == 0 &&
                            entityModel->spawn.settings.spawnSetting2 == 0 &&
                            entityModel->position.components.y.parts.units > self->position.components.y.parts.units) {
                            distance = GetDistance3D(&self->position.coordinates, &entityModel->position.coordinates);
                            if (bestDistance > distance) {
                                bestDistance = distance;
                                closest = entityModel->index;
                            }
                        }
                    }
                    members++;
                    again = remaining;
                    remaining--;
                } while (again != 0);
                if (closest != 0) {
                    data->crate = closest - MODEL_FIRST_INDEX;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
            }
        }
    }
    self->step = 5;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F2FE8 */
void Zimmerman_ReleaseChildActors(Actor *self, ZimmermanData *data)
{
    uint32_t i;
    uint32_t index;
    Actor *pilot;
    i = 2;
    while (i-- > 0) {
        index = data->pilotIndices[i];
        if (index != 0) {
            pilot = g_actors + (index - ACTOR_FIRST_INDEX);
            if ((pilot->flags & ENTITY_ACTIVE) != 0) {
                pilot->spawn.settings.spawnSetting3 = 0;
            }
            data->pilotIndices[i] = 0;
        }
    }
    data->status &= ~ZIMMERMAN_HOLDING_PILOTS;
}
