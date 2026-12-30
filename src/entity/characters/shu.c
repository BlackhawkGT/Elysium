#include "actor_animation_status.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "main_tables.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shu_callbacks.h"
#include "shu_initialization.h"
#include "shu_wander_spots.h"
#include "small_actors.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

void Shu_FallAfterHit(Actor *self);

/* 0x80103818 */
uint8_t g_shuFreeAnimations[4] = {
    32,
    38,
    0,
    0,
};

/* 0x80103810 */
uint8_t g_shuScriptedAnimations[8] = {
    6, 9, 16, 1, 22, 0, 0, 0,
};

/* 0x800F7974 */
void Shu_WalkInUntilCue(Actor *self)
{
    if (self->step == 0) {
        MoveEntityLocal((EntityBody *)self, 0, 0, -160);
        if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
            self->animation = 21;
            self->step++;
            self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
        }
    }
}

/* 0x800F7294 */
void Shu_FallToFloor(Actor *self)
{
    ShuData *data = SHU_DATA(self);
    int landed;
    switch (self->phase) {
        case 0:
            data->status = SHU_STAYS_ON_LEDGES | SHU_BOUNCES | SHU_NO_HIT_SPHERE;
            self->phase = 1;
            self->velocity.y = 0;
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

/* 0x800F6FD4 */
void Shu_KnockedBackWhileStaying(Actor *self)
{
    ShuData *data = SHU_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = SHU_STAYS_ON_LEDGES | SHU_BOUNCES | SHU_IGNORES_HITS | SHU_NO_HIT_SPHERE;
            self->phase = 1;
            self->animation = 33;
            self->rotation.heading = data->savedHeading + ANGLE_180;
            data->timer = 2;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            break;
        case 1:
            if (--data->timer == 0) {
                self->phase++;
                self->velocity.x = 0;
                self->velocity.z = 320;
                self->velocity.y = -320;
                self->acceleration.y = 64;
            }
            break;
        case 2:
            if (Sukaritt_FallAndBounce(self, self->rotation.heading) != 0) {
                self->animation = 34;
                self->airborne = 0;
                self->phase++;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 35;
                self->phase++;
            }
            break;
        case 4:
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_STATE(self, 1);
            }
            break;
    }
}

/* 0x800F7318 */
void Shu_KnockedBackWhileWandering(Actor *self)
{
    ShuData *data = SHU_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = SHU_STAYS_ON_LEDGES | SHU_BOUNCES | SHU_IGNORES_HITS | SHU_NO_HIT_SPHERE;
            self->phase = 1;
            self->animation = 39;
            self->rotation.heading = data->savedHeading + ANGLE_180;
            data->timer = 2;
            PlaySoundAt((rand() & 1) != 0 ? SOUND_SHU_CRY : SOUND_SHU_CRY_2, &self->position.coordinates);
            break;
        case 1:
            if (--data->timer == 0) {
                self->velocity.x = 0;
                self->velocity.z = 320;
                self->velocity.y = -320;
                self->acceleration.y = 64;
                self->phase++;
            }
            break;
        case 2:
            if (Sukaritt_FallAndBounce(self, self->rotation.heading) != 0) {
                self->animation = 40;
                self->airborne = 0;
                self->phase++;
                PlaySoundAt(SOUND_SHU_LAND, &self->position.coordinates);
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 41;
                self->phase++;
            }
            break;
        case 4:
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_STATE(self, 1);
            }
            break;
    }
}

/* 0x800F7698 */
void Shu_StepForwardOnCues(Actor *self)
{
    uint8_t *motion = self->data.bytes;
    switch (self->step) {
        case 0:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step++;
                self->animation = 10;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                SetEyeAnimation(motion, 4, 0);
                SetMouthAnimation(motion, 3, 0);
            }
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->animation = 11;
                self->step++;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                return;
            }
            break;
        case 2:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->animation = 12;
                self->step++;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                return;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                self->step++;
                self->animation = 13;
                MoveEntityLocal((EntityBody *)self, 0, 0, -384);
                return;
            }
            break;
        case 4:
            MoveEntityLocal((EntityBody *)self, 0, 0, -48);
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->animation = 14;
                self->step++;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                return;
            }
            break;
        case 5:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->animation = 15;
                self->step++;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                SetEyeAnimation(motion, 4, 0);
                SetMouthAnimation(motion, 3, 0);
            }
    }
}

/* 0x800F79DC */
void Shu_HoldPropAndReactToPlayer(Actor *self)
{
    int frame;
    Player *player;
    ShuData *data = SHU_DATA(self);
    switch (self->step) {
        case 0:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step++;
                self->animation = 23;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                return;
            }
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->animation = 24;
                self->step++;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                self->parts[12].display &= ~PART_HIDDEN;
                self->parts[3].display |= PART_HIDDEN;
                SetMouthAnimation(data, 4, 0);
                SetEyeAnimation(data, 5, 0);
                return;
            }
            break;
        case 2:
            player = &g_player;
            if ((player->animation == 0x93) && ((signed char)player->animationPose == 4)) {
                self->step++;
                data->timer = 4;
                self->animation = 25;
                return;
            }
            break;
        case 3:
            frame = data->timer--;
            if (frame == 2) {
                self->step++;
            }
            self->previousAnimation = ANIMATION_NONE;
            data->animationFrame = frame;
            return;
        case 4:
            data->animationFrame = 0x80;
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                data->animationFrame = 0;
                self->step++;
                self->animation = 25;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                return;
            }
            break;
        case 5:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step++;
                self->animation = 26;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                return;
            }
            break;
        case 6:
            if ((signed char)self->animationStatus < 0) {
                self->step++;
                self->parts[12].display |= PART_HIDDEN;
                self->parts[3].display &= ~PART_HIDDEN;
                return;
            }
            break;
        case 7:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->animation = 27;
                self->step++;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
            }
    }
}

/* 0x800F7E3C */
void Shu_Carried(Actor *self)
{
    ShuData *data;
    uint32_t release;
    LongVector velocity;
    data = SHU_DATA(self);
    if (self->phase == 0) {
        data->status = SHU_NO_HIT_SPHERE;
        if ((self->variant & 0x7f) == 0) {
            self->animation = 36;
        } else {
            self->animation = 42;
        }
        ENTITY_START_PHASE(self, 1);
        data->timer = 0;
        PlaySoundAt(SOUND_SHU_PICKED_UP, &self->position.coordinates);
    }
    PlaceLiftedEntity((EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&velocity, 0, -128, -512);
            if ((self->variant & 0x7f) == 0) {
                self->animation = 37;
            } else {
                self->animation = 43;
            }
            self->position.components.y.parts.units -= 40;
            self->velocity.x = 0;
            self->velocity.y = (short)velocity.y;
            self->velocity.z = (short)velocity.z;
            data->status = SHU_BOUNCES | SHU_THROWN;
        } else {
            self->velocity.y = -128;
            self->velocity.z = -64;
            data->status = SHU_BOUNCES;
        }
        self->acceleration.y = 64;
        self->airborne = 1;
        self->entityCollision = 0;
        data->contact = 0;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        ENTITY_RESET_PHASE(self);
        self->step++;
        Shu_FallAfterHit(self);
        return;
    }
    if (--data->timer == -1) {
        data->timer = (rand() & 0x3f) + 45;
        PlaySoundAt(SOUND_SHU_CARRIED_GIGGLE, &self->position.coordinates);
    }
}

/* 0x800F7BE8 */
void Shu_WalkToSpotAndTalkOnCues(Actor *self)
{
    void *track;
    track = &self->data;
    switch (self->step) {
        case 0:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->animation = 1;
                self->step++;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                return;
            }
            break;
        case 1:
            MoveEntityLocal((EntityBody *)self, 0, 0, -144);
            if (160 < self->position.components.z.parts.units) {
                self->animation = 2;
                self->step++;
                self->position.components.z.parts.units = 160;
                return;
            }
            break;
        case 2:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step++;
                self->animation = 3;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                SetEyeAnimation(track, 1, 0);
                SetMouthAnimation(track, 1, 0);
                return;
            }
            break;
        case 3:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step++;
                self->animation = 4;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                SetEyeAnimation(track, 1, 0);
                SetMouthAnimation(track, 0, 0);
                return;
            }
            break;
        case 4:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step++;
                self->animation = 5;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                self->spawn.settings.spawnSetting4 = 1;
                SetEyeAnimation(track, 2, 0);
            }
    }
}

/* 0x800F7594 */
void Shu_TalkThenTurnOnCues(Actor *self)
{
    uint8_t *motion = self->data.bytes;
    switch (self->step) {
        case 0:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step = 1;
                self->animation = 7;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
            }
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step = 2;
                self->animation = 8;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                SetEyeAnimation(motion, 3, 0);
                SetMouthAnimation(motion, 2, 0);
                return;
            }
            break;
        case 2:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step = 3;
                self->animation = 7;
                self->rotation.heading = 352;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                return;
            }
            break;
    }
}

/* 0x800F781C */
void Shu_TalkThenWalkAwayOnCues(Actor *self)
{
    void *track;
    track = &self->data;
    switch (self->step) {
        case 0:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->animation = 17;
                self->step++;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                SetEyeAnimation(track, 4, 0);
                SetMouthAnimation(track, 3, 0);
                return;
            }
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->animation = 18;
                self->step++;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                return;
            }
            break;
        case 2:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->animation = 19;
                self->step++;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                return;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 20;
                self->step++;
                return;
            }
            break;
        case 4:
            MoveEntityLocal((EntityBody *)self, 0, 0, -160);
    }
}

/* 0x800F6E2C */
void Shu_RunStayingSteps(Actor *self)
{
    int wasHit;
    uint32_t lifted;
    ShuData *data = SHU_DATA(self);
    g_shuStayingSteps[self->step](self);
    if ((data->status & SHU_IGNORES_HITS) == 0) {
        wasHit = CheckShuHit(self);
        if (wasHit != 0) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
    Shu_MoveWithCollision(self);
    lifted = TryPlayerLiftEntity(self, 0);
    if (lifted != 0) {
        ENTITY_START_STATE(self, 2);
        data->status |= SHU_NO_HIT_SPHERE;
        self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    }
}

/* 0x800F7108 */
void Shu_RunWanderingSteps(Actor *self)
{
    int result;
    uint32_t lifted;
    ShuData *data = SHU_DATA(self);
    g_shuWanderingSteps[self->step](self);
    if ((data->status & SHU_IGNORES_HITS) == 0) {
        result = CheckShuHit(self);
        if (result != 0) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
    result = Shu_MoveWithCollision(self);
    if ((result != 0) && ((data->status & SHU_STAYS_ON_LEDGES) == 0)) {
        self->step = 1;
        self->airborne = 1;
        ENTITY_RESET_PHASE(self);
    }
    lifted = TryPlayerLiftEntity(self, 0);
    if (lifted != 0) {
        ENTITY_START_STATE(self, 2);
        data->status |= SHU_NO_HIT_SPHERE;
        self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    }
}

/* 0x800F81AC */
uint32_t Shu_MoveWithCollision(Actor *self)
{
    int floorY;
    uint32_t collision;
    ShuData *data = SHU_DATA(self);
    collision = 0;
    data->contact = 0;
    floorY = TestEntityMapCollision((EntityBody *)self);
    if (floorY < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        self->mapCollision = collision;
        collision |= self->entityCollision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((data->status & SHU_BOUNCES) != 0) {
            floorY = ReflectAnglesOnCollision(&self->rotation, collision);
            if (floorY != 0) {
                data->contact |= SHU_CONTACT_LANDED;
            }
        }
    }
    floorY = GetEntityFloorHeight((EntityBody *)self);
    if ((self->airborne == 0) && (self->onEntity == 0)) {
        if (16 < floorY - self->position.components.y.parts.units) {
            data->contact |= SHU_CONTACT_LEDGE;
            return 1;
        }
        self->position.components.y.parts.units = (short)floorY;
        return 0;
    }
    if (((data->status & SHU_BOUNCES) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)floorY;
        data->contact |= SHU_CONTACT_LANDED;
    }
    return 0;
}

/* 0x800F840C */
uint32_t IsShuAwayFromTarget(Actor *self)
{
    ShuData *data = SHU_DATA(self);
    if (((uint16_t)((data->targetX - self->position.components.x.parts.units) + 32U) < 64) &&
        ((uint16_t)((data->targetZ - self->position.components.z.parts.units) + 32U) < 64)) {
        return 0;
    }
    return 1;
}

/* 0x800F6EE4 */
void Shu_IdleInPlace(Actor *self)
{
    uint16_t soundTimer;
    ShuData *data = SHU_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = SHU_STAYS_ON_LEDGES;
            self->phase = 1;
            self->animation = 32;
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                self->phase = 2;
                data->timer = (rand() & 0x7f) + 32;
            }
            break;
        case 2:
            if (--data->timer == 0) {
                self->phase = 1;
                self->previousAnimation = ANIMATION_NONE;
            }
            break;
    }
    soundTimer = data->soundTimer;
    data->soundTimer = soundTimer + 1;
    if (300 <= soundTimer) {
        data->soundTimer = 0;
        PlaySoundAt(SOUND_SHU_IDLE_VOICE, &self->position.coordinates);
    }
}

/* 0x800F71E8 */
void Shu_StandAtTarget(Actor *self)
{
    uint16_t soundTimer;
    uint32_t awayFromTarget;
    ShuData *data = SHU_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = SHU_STAYS_ON_LEDGES;
            self->phase = 1;
            self->animation = 38;
            break;
        case 1:
            awayFromTarget = IsShuAwayFromTarget(self);
            if (awayFromTarget != 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    soundTimer = data->soundTimer;
    data->soundTimer = soundTimer + 1;
    if (300 <= soundTimer) {
        data->soundTimer = 0;
        PlaySoundAt(SOUND_SHU_IDLE_VOICE, &self->position.coordinates);
    }
}

/* 0x800F2778 */
void Shu_Init(Actor *self)
{
    uint8_t *data;
    int variant;
    int attached;
    data = self->data.bytes;
    ZeroWordRange(data, &self->data.words[7]);
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    variant = self->variant;
    self->flags |= ENTITY_VISIBLE;
    self->previousAnimation = ANIMATION_NONE;
    if ((variant & 0x80) != 0) {
        self->collisionShape = &g_shuCollisionShape;
        self->extraCollisionShapes = g_shuExtraCollisionShapes;
        self->extraCollisionShapeCount = 2;
        self->animation = g_shuFreeAnimations[variant & 0x7f];
    } else {
        self->collisionShape = &g_shuCollisionShape;
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
        self->animation = g_shuScriptedAnimations[variant];
        InitializeDualMotionTrack(data, g_shuEyeAnimations, g_shuMouthAnimations);
        SetEyeAnimation(data, 0, 0);
        SetMouthAnimation(data, 0, 0);
    }
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ENTITY_START_STATE(self, 1);
    Shu_RunVariantBehavior(self);
}

/* 0x800F2F60 */
void Shu_WalkToRandomSpot(Actor *self)
{
    uint32_t spotIndex;
    int heading;
    EntityPosition target = {0}; /* original stack */
    ShuData *data = SHU_DATA(self);

    switch (self->phase) {
        case 0:
            data->status = 0;
            self->phase = 1;
            self->animation = 1;
            do {
                spotIndex = rand();
                spotIndex &= 6;
            } while (spotIndex == data->spotIndex);
            data->spotIndex = (char)spotIndex;
            data->targetX = g_shuWanderSpots.coordinates[spotIndex];
            data->targetZ = g_shuWanderSpots.coordinates[++spotIndex];
            data->targetX += (rand() & 0xff) - 128;
            data->targetZ += (rand() & 0xff) - 128;
            break;
        case 1:
            break;
        default:
            return;
    }
    /* The target's fractional halves stay unwritten. */
    target.x.parts.units = data->targetX;
    target.y.parts.units = self->position.components.y.parts.units;
    target.z.parts.units = data->targetZ;
    heading = GetHeadingTo(&target, &self->position.coordinates);
    self->rotation.heading = (short)heading;
    MoveEntityLocal((EntityBody *)self, 0, 0, -192);
    if (IsShuAwayFromTarget(self) == 0) {
        ENTITY_START_STATE(self, 1);
    }
}

/* 0x800F6A5C */
void UpdateShu(Actor *self)
{
    ShuData *data;
    EntityStats *stats;
    uint32_t status;
    void *partPosition;
    self->previousAnimation = self->animation;
    data = SHU_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_shuStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((self->variant & 0x80) == 0) {
            AdvanceFaceAnimation(self, &data->faceData.face);
        }
        if (self->animation == self->previousAnimation) {
            if (((data->animationFrame) & 0x80) == 0) {
                StepPrimaryAnimation(self);
                data->animationFrame = 0;
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
            data->animationFrame = 0;
        }
        if ((self->variant & 0x80) != 0) {
            stats = g_entityStats[self->type];
            status = data->status;
            data->faceData.collision.hit.flags = 0;
            data->faceData.collision.hit.x = self->previousPosition.x.parts.units;
            data->faceData.collision.hit.z = self->previousPosition.z.parts.units;
            if ((status & SHU_NO_HIT_SPHERE) == 0) {
                partPosition = GetModelPartPosition(self, 0);
                if ((status & SHU_THROWN) == 0) {
                    AddHitSphere(partPosition, &data->faceData.collision.hit,
                                 ((uint32_t)self->index << 24 | (HIT_COMPARE_STRENGTH | HIT_NO_LOCK_ON |
                                                                 HIT_RECORD_ATTACKER_DIRECTION | HIT_CLASS_OBJECT)) |
                                     (uint32_t)(stats->hitRadiusData.hitRadius >> 2),
                                 (HIT_NO_DANGER_WARNING | HIT_BODY | HIT_TOUCH));
                } else {
                    AddHitSphere(partPosition, &data->faceData.collision.hit,
                                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200000)) |
                                     (uint32_t)(stats->hitRadiusData.hitRadius >> 2),
                                 stats->contactDamage | HIT_FROM_PLAYER);
                }
            }
        }
        /* Reads state and step together: no shadow in state 2, step 0. */
        if ((signed char)self->spawn.settings.spawnSetting4 == 0 && *(uint16_t *)&self->state != 2) {
            AddShadow((EntityBody *)self, 48, 256, 0);
        }
    }
    QueueCollisionBody(self);
}

/* 0x80103858 */
ShuWanderSpots g_shuWanderSpots = {
    {
        { 512, -1024 },
        { 512, 0 },
        { 512, 1024 },
        { 0, 2560 },
    },
};

/* 0x80103840 */
ActorFunc g_shuStayingSteps[2] = {
    Shu_IdleInPlace,
    Shu_KnockedBackWhileStaying,
};

/* 0x80103848 */
ActorFunc g_shuWanderingSteps[4] = {
    Shu_StandAtTarget,
    Shu_FallToFloor,
    Shu_KnockedBackWhileWandering,
    Shu_WalkToRandomSpot,
};

void Shu_RunCarrySteps(Actor *self);

/* 0x80103804 */
ActorFunc g_shuStates[3] = {
    Shu_Init,
    Shu_RunVariantBehavior,
    Shu_RunCarrySteps,
};

/* 0x800F7D98 */
void Shu_WalkForwardOnFloor(Actor *self)
{
    switch (self->step) {
        case 0:
            self->step++;
            self->animation = 1;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -240);
            self->position.components.y.parts.units = GetEntityFloorHeight((struct EntityBody *)self);
            break;
    }
}

/* 0x800F80A0 */
void Shu_GetUpAfterLanding(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    ShuData *data = SHU_DATA(self);
    if (self->phase == 0) {
        data->status = SHU_IGNORES_HITS | SHU_NO_HIT_SPHERE;
        if ((self->variant & 0x7f) == 0) {
            self->animation = 35;
        } else {
            self->animation = 41;
        }
        ENTITY_START_PHASE(self, 1);
    } else if ((signed char)self->animationStatus < 0) {
        ENTITY_START_STATE(self, 1);
    }
}

extern ActorFunc g_shuCarrySteps[];

/* 0x800F7E00 */
void Shu_RunCarrySteps(Actor *self)
{
    ENTITY_HANDLER(self, g_shuCarrySteps, step)(self);
}

/* 0x800F6DB4 */
void Shu_RunVariantBehavior(Actor *self)
{
    int variant;
    ShuData *data = SHU_DATA(self);
    variant = self->variant;
    if (variant & 0x80) {
        if (60 <= data->damageTaken)
            self->tint = ENTITY_TINT_HALF;
        else
            self->tint = ENTITY_TINT_NORMAL;
        g_shuModes[variant & 0x7f](self);
    } else {
        g_shuScriptedSteps[variant](self);
    }
}

/* 0x800F7FDC */
void Shu_FallAfterHit(Actor *self)
{
    int landed;
    ShuData *data = SHU_DATA(self);
    if ((data->faceData.collision.hit.flags & HIT_BODY) != 0) {
        data->status |= SHU_NO_HIT_SPHERE;
        AdjustReputation((uint32_t)(-g_entityStats[self->type]->reputationCost) << 2);
    }
    landed = Sukaritt_FallAndBounce(self, (int)self->rotation.heading);
    if (landed != 0) {
        ENTITY_RESET_PHASE(self);
        self->step++;
        self->velocity.y = 0;
        self->velocity.z = 0;
        self->airborne = 0;
        data->status &= ~SHU_THROWN;
        PlaySoundAt(SOUND_SHU_LAND, &self->position.coordinates);
    }
    Shu_MoveWithCollision(self);
}

/* 0x8010381C */
ActorFunc g_shuModes[2] = {
    Shu_RunStayingSteps,
    Shu_RunWanderingSteps,
};
