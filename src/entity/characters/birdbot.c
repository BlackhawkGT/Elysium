#include "angles.h"
#include "birdbot.h"
#include "bola_calls.h"
#include "bola_shared_fade.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_helpers.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "giwan_kuruguru.h"
#include "hit_record.h"
#include "jagd_krabbe.h"
#include "life_and_energy.h"
#include "main_tables.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_input_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "spawn_track.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "unit_spatial_views.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

void Birdbot_Variant3_Update(Actor *self);
void Birdbot_TurnAfterWallHit(Actor *self);

/* 0x800FD5B0 */
CollisionCylinder g_birdbotCalincaTundraExtraShapes[1] = {
    /* 0 */ { 0, 0, 0, 64, -160, 64 },
};

/* 0x800FFBE8 */
CollisionShape g_birdbotDefensePlatformCCollisionShape = { -24, 24, -64, 0, -24, 24 };

/* 0x800FFBFC */
uint8_t g_birdbotDefensePlatformCModels[8] = {
    0, 0, 1, 2, 3, 0, 0, 0,
};

/* 0x800FFC04 */
uint8_t g_birdbotDefensePlatformCAnimations[8] = {
    0, 0, 4, 2, 3, 0, 0, 0,
};

/* 0x801070E4 */
CollisionShape g_birdbotFlyingShipDockSceneCollisionShape = { -24, 24, -64, 0, -24, 24 };

/* 0x801070F8 */
uint8_t g_birdbotFlyingShipDockSceneModels[8] = {
    0, 0, 1, 2, 3, 0, 0, 0,
};

/* 0x80107100 */
uint8_t g_birdbotFlyingShipDockSceneAnimations[8] = {
    0, 3, 2, 2, 2, 0, 0, 0,
};

/* 0x80104910 */
CollisionCylinder g_birdbotExtraShapes[1] = {
    /* 0 */ { 0, 0, 0, 64, -160, 64 },
};

/* 0x80102360 */
CollisionShape g_birdbotGlydesBaseACollisionShape = { -24, 24, -64, 0, -24, 24 };

/* 0x80102374 */
uint8_t g_birdbotGlydesBaseAModels[8] = {
    2, 3, 1, 0, 2, 3, 1, 0,
};

/* 0x800EE928 */
CollisionShape g_birdbotTrainScenesCollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x80102310 */
CollisionShape g_birdbotVariant3CollisionShape = { -24, 24, -64, 0, -24, 24 };

/* 0x80107404 */
PaddedShortVector g_birdbotCarryParts = { 0, 48, 0, 0 };

/* 0x800FA058 */
uint8_t g_birdbotGlydesBaseBAnimations[4] = {
    58,
    59,
    62,
    66,
};

/* 0x8010499C */
CollisionShape g_birdbotBesideParentCollisionShape = { -24, 24, -64, 0, -24, 24 };

/* 0x801073EC */
CollisionShape g_birdbotNinoRoofVariant1CollisionShape = { -24, 24, -64, 0, -24, 24 };

extern void (*g_birdbotGlydesBaseAStates[2])(Actor *self);

extern void (*g_birdbotNinoRoofSceneVariant3States[2])(Actor *self);
extern void (*g_stage1802BirdbotNinoRoofSceneVariant3States[2])(Actor *self);

extern void (*g_birdbotNinoRoofSceneVariant2States[2])(Actor *self);

extern ActorFunc g_birdbotGlydesBaseBVariants[];

extern ActorFunc g_birdbotGlydesBaseAVariants[];

extern Handler g_birdbotDefensePlatformCVariants[];

extern ActorFunc g_birdbotNinoRoofSceneVariant2RunVariants[];

extern ActorFunc g_birdbotNinoRoofSceneVariant3RunVariants[];
extern ActorFunc g_stage1802BirdbotNinoRoofSceneVariant3RunVariants[];

extern ActorFunc g_birdbotCalincaTundraCarrySteps[];

extern ActorFunc g_birdbotCarrySteps[];

extern ActorFunc g_birdbotVariant1CarrySteps[];

extern void (*g_birdbotDefensePlatformCStates[])(Actor *self);

extern ActorFunc g_birdbotCalincaTundraSteps[];

extern Handler g_birdbotNinoRoofSceneVariant2Cues[];

extern Handler g_birdbotNinoRoofSceneVariant3Cues[];

extern Handler g_birdbotNinoRoofSceneVariant4Cues[];

extern Handler g_birdbotFlyingShipDockSceneVariants[];

extern void (*g_birdbotCalincaTundraStates[])(struct Actor *);

/* 0x800FA000, 0x801022D0, 0x80104A30, 0x801055FC, 0x801070A4, 0x801070C8 */
uint8_t g_birdbotVariant1CryDelays[64] = {
    45, 0, 0, 0, 30, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 30, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 60, 0, 0, 0,
    60, 0, 0, 0, 30, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 30, 0, 0, 0, 45, 0, 0, 0, 90, 0, 0, 0, 60, 0, 0, 0,
};

/* 0x8010740C */
ActorFunc g_birdbotNinoRoofVariant1States[3] = {
    Birdbot_NinoRoof_InitVariant1,
    Birdbot_NinoRoof_Variant1_RunStep,
    Birdbot_NinoRoof_DieAndSpawnPilot,
};

extern uint8_t g_birdbotNinoRoofSceneVariant3Models[8];
extern uint8_t g_birdbotNinoRoofSceneVariant3Animations[4];
extern CollisionShape g_birdbotNinoRoofSceneVariant3CollisionShape;
extern int16_t *g_birdbotNinoRoofSceneTurnLists[2];

/* 0x800EE204 */
void Birdbot_RollAndBounce(Actor *self)
{
    uint32_t landed;
    BirdbotData *data = BIRDBOT_DATA(self);
    if ((BIRDBOT_DATA(self)->hitData.hit.flags & HIT_BODY) != 0) {
        if (0 <= self->life) {
            data->headingData.heading += ANGLE_180;
            self->life = 65535;
            data->moveFlags |= BIRDBOT_KNOCKED_OVER;
        }
    } else if (self->entityCollision != 0) {
        Birdbot_UpdateCollisionFlags(self);
        self->life = 65535;
    }
    self->rotation.pitch += 256;
    landed = Birdbot_FallAndBounce(self, (int)self->rotation.heading);
    if (landed != 0) {
        if ((self->phase == 0) && ((data->contact & BIRDBOT_CONTACT_BUMPED) == 0)) {
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            self->airborne = 1;
            ENTITY_START_PHASE(self, 1);
        } else {
            self->airborne = 0;
            ENTITY_START_STATE(self, 0x301);
        }
    }
    Birdbot_MoveWithCollision(self);
}

/* 0x800EE328 */
uint32_t Birdbot_FallAndBounce(Actor *self, uint32_t heading)
{
    if ((BIRDBOT_DATA(self)->contact & (BIRDBOT_CONTACT_BOUNCE | BIRDBOT_CONTACT_BUMPED)) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z >>= 2;
        self->rotation.pitch = 0;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800EA36C */
void Birdbot_DropWithSound(Actor *self)
{
    int landed;
    BirdbotData *data = BIRDBOT_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 15;
            self->acceleration.y = 24;
            self->velocity.y = 0;
            data->nextAction = 1;
            data->moveFlags = 9;
            self->airborne = 1;
            PlaySoundAt(0x193, &self->position.coordinates);
            ENTITY_START_PHASE(self, 1);
        case 1:
            landed = Birdbot_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                MarkEntityCell((uint32_t)self->index, 0);
                self->step = 12;
                ENTITY_RESET_PHASE(self);
                self->airborne = 0;
            }
            break;
    }
    if ((data->contact & BIRDBOT_CONTACT_BOUNCE) != 0) {
        MarkEntityCell((uint32_t)self->index, 0);
        self->step = 12;
        ENTITY_RESET_PHASE(self);
        self->airborne = 0;
    }
}

/* 0x800EB87C */
void Birdbot_NinoRoofScene_Variant0_Talk(Actor *self, EventScene *scene)
{
    if (scene->cueTime == 60) {
        BIRDBOT_DATA(self)->heldModelData.damage.damageTaken = 1;
        self->animation = 1;
    }
    BirdbotPilot_BlinkPartsDuringCue(self, BIRDBOT_DATA(self), 60, 120);
}

/* 0x800EB908 */
void Birdbot_NinoRoofScene_Variant2_TalkTwice(Actor *self, EventScene *scene)
{
    switch (scene->cueTime) {
        case 220:
            BIRDBOT_DATA(self)->heldModelData.damage.damageTaken = 1;
            self->animation = 5;
            self->previousAnimation = ANIMATION_NONE;
            break;
        case 271:
        case 396:
            Birdbot_ShowSecondBlinkPart(self, BIRDBOT_DATA(self));
            break;
        case 430:
            self->animation = 6;
    }
    BirdbotPilot_BlinkPartsDuringCue(self, BIRDBOT_DATA(self), 220, 270);
    BirdbotPilot_BlinkPartsDuringCue(self, BIRDBOT_DATA(self), 295, 395);
}

/* 0x800EBA1C */
void Birdbot_NinoRoofScene_Variant3_Talk(Actor *self, EventScene *scene)
{
    int cueTime;
    cueTime = scene->cueTime;
    switch (cueTime) {
        case 140:
            BIRDBOT_DATA(self)->heldModelData.damage.damageTaken = 1;
            self->animation = 2;
            self->previousAnimation = ANIMATION_NONE;
            break;
        case 201:
            Birdbot_ShowFirstBlinkPart(self, BIRDBOT_DATA(self));
            break;
        case 444:
            self->animation = 3;
            break;
    }
    BirdbotPilot_BlinkPartsDuringCue(self, BIRDBOT_DATA(self), 140, 200);
}

/* 0x800EA454 */
void Birdbot_DescendHoverAndLand(Actor *self)
{
    int timer;
    uint32_t landed;
    BirdbotData *data = BIRDBOT_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 13;
            self->acceleration.y = 24;
            self->velocity.y = 512;
            data->nextAction = 1;
            data->moveFlags = 9;
            PlaySoundAt(0x193, &self->position.coordinates);
            self->airborne = 1;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 14;
                ENTITY_START_PHASE(self, 2);
            }
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            break;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            if (data->floorHeightData.floorHeight - 94 < (int)self->position.components.y.parts.units) {
                self->animation = 15;
                ENTITY_START_PHASE(self, 3);
            }
            break;
        case 3:
            self->animation = 15;
            data->timer = 15;
            ENTITY_START_PHASE(self, 4);
        case 4:
            self->velocity.y -= 128;
            if (self->velocity.y < -64) {
                self->velocity.y = -64;
            }
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            if ((self->velocity.y <= 0) && (timer = data->timer - 1, data->timer = timer, (uint8_t)timer == 0)) {
                ENTITY_START_PHASE(self, 5);
            }
            break;
        case 5:
            self->acceleration.y = 64;
            ENTITY_START_PHASE(self, 6);
        case 6:
            landed = Birdbot_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                MarkEntityCell((uint32_t)self->index, 0);
                self->step = 12;
                ENTITY_RESET_PHASE(self);
                self->airborne = 0;
            }
    }
    if ((data->contact & BIRDBOT_CONTACT_BOUNCE) != 0) {
        MarkEntityCell((uint32_t)self->index, 0);
        self->step = 12;
        ENTITY_RESET_PHASE(self);
        self->airborne = 0;
    }
}

/* 0x800EBB08 */
void Birdbot_NinoRoofScene_Variant4_Talk(Actor *self, EventScene *scene)
{
    if (scene->cueTime != 395) {
        if (scene->cueTime == 430) {
            BIRDBOT_DATA(self)->heldModelData.damage.damageTaken = 1;
            self->animation = 4;
            self->previousAnimation = ANIMATION_NONE;
        }
    }
    BirdbotPilot_BlinkPartsDuringCue(self, BIRDBOT_DATA(self), 395, 500);
}

/* 0x800EAB48 */
void Birdbot_CarryGlydeBomb(Actor *self)
{
    uint8_t phase;
    int distance;
    EntityPosition center;

    phase = self->phase;
    switch (phase) {
        case 0:
            BIRDBOT_DATA(self)->moveFlags = 0x42;
            self->animation = 30;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 31;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            center.x.value = 0;
            center.y.value = self->position.components.y.value;
            center.z.value = 0;
            MoveEntityLocal((EntityBody *)self, 0, 0, -48);
            distance = GetDistanceXZ(&self->position.coordinates, &center);
            if ((int)distance < 1152) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if (BIRDBOT_DATA(self)->heldModelData.heldModel != 0) {
        PlaceAtModelPartMidpoint(self, BIRDBOT_DATA(self)->heldModelData.heldModel, &g_birdbotCarryParts);
    }
}

/* 0x800EB818 */
void Birdbot_DefensePlatformC_TalkAtCueTime60(Actor *self)
{
    EventScene *scene = &g_eventScene;
    BirdbotData *data;
    data = BIRDBOT_DATA(self);
    BirdbotPilot_BlinkPartsDuringCue(self, data, 60, 110);
    BirdbotPilot_BlinkPartsDuringCue(self, data, 126, 198);
    switch (scene->cueTime) {
        case 60:
            BIRDBOT_DATA(self)->heldModelData.damage.damageTaken = 1;
            self->animation = 1;
            break;
        case 111:
        case 199:
            Birdbot_ShowSecondBlinkPart(self, data);
            break;
    }
}

/* 0x800EBAA8 */
void Birdbot_DefensePlatformC_TalkAtCueTime306(Actor *self)
{
    EventScene *scene = &g_eventScene;
    BirdbotData *data;
    data = BIRDBOT_DATA(self);
    BirdbotPilot_BlinkPartsDuringCue(self, data, 306, 400);
    switch (scene->cueTime) {
        case 306:
            BIRDBOT_DATA(self)->heldModelData.damage.damageTaken = 1;
            self->animation = 3;
            self->previousAnimation = ANIMATION_NONE;
            break;
        case 400:
            Birdbot_ShowSecondBlinkPart(self, data);
            return;
        case 514:
            self->animation = 7;
            Birdbot_ShowFirstBlinkPart(self, data);
            return;
    }
}

/* 0x800ED68C */
void Birdbot_GlydesBaseA_TalkAtCueTime65(Actor *self)
{
    EventScene *scene = &g_eventScene;
    BirdbotPilot_GlydesBaseA_BlinkPartsDuringCue(self, BIRDBOT_DATA(self), 65, 130);
    switch (scene->cueTime) {
        case 65:
            BIRDBOT_DATA(self)->sceneTimer = 1;
            break;
        case 130:
            BirdbotPilot_ShowSecondBlinkPart(self, BIRDBOT_DATA(self));
            break;
    }
    if ((self->step == 0) &&
        ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2)) {
        self->step = 1;
        self->animation = 72;
        self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
    }
}

/* 0x800EB9C8 */
void Birdbot_DefensePlatformC_TalkAtCueTime206(Actor *self)
{
    BirdbotData *data;
    EventScene *scene = &g_eventScene;
    data = BIRDBOT_DATA(self);
    BirdbotPilot_BlinkPartsDuringCue(self, data, 206, 215);
    BirdbotPilot_BlinkPartsDuringCue(self, data, 232, 300);
    switch (scene->cueTime) {
        case 206:
            BIRDBOT_DATA(self)->heldModelData.damage.damageTaken = 1;
            self->animation = 2;
            self->previousAnimation = ANIMATION_NONE;
            break;
        case 215:
        case 300:
            Birdbot_ShowSecondBlinkPart(self, BIRDBOT_DATA(self));
            break;
        case 514:
            self->animation = 6;
            Birdbot_ShowFirstBlinkPart(self, data);
            break;
    }
}

/* 0x800EAB1C */
int Birdbot_CheckTargetInRange(Actor *self, EntityPosition *target, int *angleOut, int *distanceOut)
{
    int angleDifference;
    int distance;
    uint32_t mode;
    uint32_t heading;
    int distanceXZ;
    if ((((self->spawn.settings.spawnSetting & 0xf) == 0) || (BIRDBOT_DATA(self)->heldModelData.damage.partSet != 0)) ||
        ((self->spawn.settings.spawnSetting & 0x40) == 0)) {
        heading = GetHeadingTo(target, &self->position.coordinates);
        angleDifference = ShortestAngleDelta12((int)self->rotation.heading, (int)heading);
        distanceXZ = GetDistanceXZ(&self->position.coordinates, target);
        distance = (int)distanceXZ;
        mode = self->spawn.settings.spawnSetting & 0xf;
        *angleOut = angleDifference;
        *distanceOut = distance;
        if ((angleDifference + 256U <= ANGLE_45) && (distance <= g_birdbotAttackRanges[mode])) {
            if (g_birdbotCloseRanges[mode] < distance) {
                return 1;
            }
            return 2;
        }
    }
    return 0;
}

/* 0x800EC1C8 */
void Birdbot_GlydesBaseB_Variant1(Actor *self)
{
    switch (self->step) {
        case 0:
            if (*(signed char *)&self->spawn.settings.spawnSetting !=
                *(signed char *)&self->spawn.settings.spawnSetting2) {
                self->step = 1;
                self->animation = 60;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
            }
            break;
        case 1:
            if (*(signed char *)&self->animationStatus < 0) {
                self->step = 2;
                self->animation = 61;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                self->spawn.settings.spawnSetting3 = 12;
                return;
            }
            break;
        case 2:
            if (--*(signed char *)&self->spawn.settings.spawnSetting3 == 0) {
                self->step++;
                self->parts[6].display &= ~PART_HIDDEN;
                self->parts[8].display |= PART_HIDDEN;
                return;
            }
            break;
    }
}

/* 0x800EB4C0 */
int Birdbot_NinoRoof_TakeDamage(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    uint32_t hit;
    int damage;
    int hurtSound;
    int hitResult;
    hitResult = 0;
    hit = data->hitData.hit.flags;
    damage = hit & HIT_DAMAGE;
    if ((data->moveFlags & BIRDBOT_INVULNERABLE) != 0) {
        return 0;
    }
    data->hitReactionData.reaction.hitReaction = 0;
    if (damage != 0) {
        hurtSound = SOUND_ENEMY_HIT;
        if (self->airborne == 0) {
            if ((hit & 0x2082000) != 0) {
                hitResult = 1;
                data->hitReactionData.reaction.hitReaction = 1;
            }
            if ((hit & 0x4400000) != 0) {
                hitResult = 1;
                data->hitReactionData.reaction.hitReaction = 2;
                hurtSound = SOUND_ENEMY_HIT_HARD;
            }
        }
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(hurtSound, &self->position.coordinates);
        if (AddEntityLife(self, -damage) != 0) {
            hitResult = 2;
        }
    }
    return hitResult;
}

/* 0x800EAF94 */
void Birdbot_FlyThenLand(Actor *self)
{
    uint8_t phase;
    BirdbotData *data = BIRDBOT_DATA(self);
    int hitWall;
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 15;
            self->acceleration.y = 24;
            data->moveFlags = 0xc9;
            ENTITY_START_PHASE(self, 1);
        case 1:
            hitWall = Birdbot_FlyUntilWallHit(self, (int)self->rotation.heading);
            if (hitWall != 0) {
                self->animation = 16;
                ENTITY_START_PHASE(self, 2);
                self->airborne = 0;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            self->step = 6;
            ENTITY_RESET_PHASE(self);
            return;
    }
}

/* 0x800EDE50 */
void Birdbot_Fall(Actor *self)
{
    uint8_t phase;
    BirdbotData *data = BIRDBOT_DATA(self);
    int landed;
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 15;
            self->acceleration.y = 24;
            self->velocity.y = 0;
            data->moveFlags = 9;
            ENTITY_START_PHASE(self, 1);
        case 1:
            landed = Birdbot_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->animation = 16;
                ENTITY_START_PHASE(self, 2);
                self->airborne = 0;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
    }
}

/* 0x800ED448 */
void Birdbot_GlydesBaseA_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelVariant(self, g_birdbotGlydesBaseAModels + self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 69;
    self->previousAnimation = ANIMATION_NONE;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_birdbotGlydesBaseACollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->parts[2].display &= ~PART_HIDDEN;
    *(signed char *)&self->parts[6].display |= PART_HIDDEN;
    *(signed char *)&self->parts[7].display |= PART_HIDDEN;
    *(signed char *)&self->parts[8].display |= PART_HIDDEN;
    ENTITY_START_STATE(self, 1);
    Birdbot_GlydesBaseA_Run(self);
}

/* 0x800EC12C */
void Birdbot_NinoRoofScene_Variant3_HopAndTurn(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    int16_t *turnsStart;
    int turn;
    switch (self->step) {
        case 0:
            self->airborne = 1;
            self->velocity.y = -256;
            self->step = 1;
        case 1:
            self->velocity.y += 64;
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, -64);
            if (self->airborne == 0) {
                turn = *data->hitData.route.nextTurn;
                data->hitData.route.nextTurn = data->hitData.route.nextTurn + 1;
                if (turn == 0) {
                    turnsStart = data->hitData.route.turns;
                    data->hitData.route.nextTurn = turnsStart;
                    turn = *turnsStart;
                    data->hitData.route.nextTurn = turnsStart + 1;
                }
                self->rotation.heading += turn;
                self->step = 0;
            }
            break;
    }
    Birdbot_NinoRoofScene_CollideWithMap(self);
}

/* 0x800EDF10 */
void Birdbot_HopAndFall(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    uint8_t phase;
    int landed;
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 14;
            self->acceleration.y = 24;
            self->velocity.y = -320;
            self->velocity.z = 0;
            self->airborne = 1;
            data->moveFlags = 9;
            ENTITY_START_PHASE(self, 1);
        case 1:
            landed = Birdbot_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->animation = 16;
                ENTITY_START_PHASE(self, 2);
                self->airborne = 0;
            }
            if ((0 <= self->velocity.y) && (self->velocity.z = self->velocity.z - 32, self->velocity.z < -320)) {
                self->velocity.z = -320;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
    }
}

/* 0x800E9218 */
void Birdbot_Variant1_RunStep(Actor *self)
{
    int result;
    uint32_t lifted;
    if ((self->spawn.settings.spawnSetting & 0xf) == 0) {
        self->headPitchData.targetX = g_player.position.components.x.parts.units;
        self->headTurnData.targetZ = g_player.position.components.z.parts.units;
    }
    if (self->entityCollision != 0) {
        BirdbotPilot_UpdateCollisionFlags(self);
    }
    if (((*(signed char *)&self->wasOnEntity != 0) && (self->onEntity == 0)) &&
        ((BIRDBOT_DATA(self)->moveFlags & 8) == 0)) {
        self->step = 9;
        ENTITY_RESET_PHASE(self);
    }
    result = Birdbot_TakeDamage(self);
    switch (result) {
        case 1:
            self->step = 7;
            ENTITY_RESET_PHASE(self);
            break;
        case 2:
            AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                     self->position.components.y.parts.units, self->position.components.z.parts.units);
            ENTITY_START_STATE(self, 3);
            BIRDBOT_DATA(self)->hitReactionData.reaction.pilotSetting = 0;
            Birdbot_DieAndSpawnPilot(self);
            return;
            break;
    }
    g_birdbotVariant1Steps[(uint8_t)self->step](self);
    result = BirdbotPilot_MoveWithCollision(self);
    if ((result != 0) && ((BIRDBOT_DATA(self)->moveFlags & 8) == 0)) {
        self->step = 9;
        ENTITY_RESET_PHASE(self);
    }
    lifted = TryPlayerLiftEntity(self, 0);
    if (lifted != 0) {
        ENTITY_START_STATE(self, 2);
        self->onEntity = 0;
        BIRDBOT_DATA(self)->moveFlags = BIRDBOT_DATA(self)->moveFlags | BIRDBOT_KNOCKED_OVER;
    }
}

/* 0x800EAFD4 */
void BirdbotPilot_FallAfterThrow(Actor *self)
{
    uint32_t landed;
    EntityStats *stats;
    BirdbotData *data;
    stats = g_entityStats[self->type] + 1;
    data = BIRDBOT_DATA(self);
    if ((data->hitData.hit.flags & HIT_BODY) != 0) {
        self->rotation.heading += ANGLE_180;
        if (0 <= (short)self->life) {
            AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                     self->position.components.y.parts.units, self->position.components.z.parts.units);
            self->life = 65535;
            PlaySoundAt(0x191, &self->position.coordinates);
            data->moveFlags |= BIRDBOT_KNOCKED_OVER;
        }
    } else {
        if (self->entityCollision != 0) {
            BirdbotPilot_UpdateCollisionFlags(self);
        }
    }
    self->rotation.pitch += 256;
    landed = Birdbot_FallAndBounce(self, (int)self->rotation.heading);
    if (landed != 0) {
        if ((self->phase == 0) && ((data->contact & BIRDBOT_CONTACT_BUMPED) == 0)) {
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            self->airborne = 1;
            if ((0 <= (short)self->life) && ((data->moveFlags & BIRDBOT_HURTS_ON_TOUCH) != 0)) {
                if (AddEntityLife(self, -(stats->stunDamage >> 1)) != 0) {
                    AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                             self->position.components.y.parts.units,
                                             self->position.components.z.parts.units);
                }
            }
            ENTITY_START_PHASE(self, 1);
            BirdbotPilot_MoveWithCollision(self);
            return;
        }
        self->airborne = 0;
        ENTITY_START_STATE(self, 0x801);
    }
    BirdbotPilot_MoveWithCollision(self);
}

/* 0x800EC208 */
void Birdbot_NinoRoofScene_Variant3_WalkTurnSlightlyThenSmoke(Actor *self)
{
    int timer;
    BirdbotData *data = BIRDBOT_DATA(self);
    switch (self->step) {
        case 0:
            data->sceneTimer = 25;
            self->step++;
        case 1:
            MoveEntityLocal((EntityBody *)self, 0, 0, -192);
            timer = data->sceneTimer - 1;
            data->sceneTimer = timer;
            if ((uint8_t)timer == 0) {
                data->sceneTimer = 4;
                self->step++;
                return;
            }
            break;
        case 2:
            self->rotation.heading += 64;
            timer = data->sceneTimer - 1;
            data->sceneTimer = timer;
            if ((uint8_t)timer == 0) {
                self->step++;
                return;
            }
            break;
        case 3:
            self->animation = 10;
            self->step++;
            ENTITY_RESET_PHASE(self);
            return;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->previousAnimation = ANIMATION_NONE;
            }
            if ((signed char)self->animationPose == 9) {
                SpawnUnitsAtModelPart(self);
            }
    }
}

/* 0x800EC4D4 */
void Birdbot_NinoRoofScene_Variant3_WalkTurnFartherThenSmoke(Actor *self)
{
    int timer;
    BirdbotData *data = BIRDBOT_DATA(self);
    switch (self->step) {
        case 0:
            data->sceneTimer = 21;
            self->step++;
        case 1:
            MoveEntityLocal((EntityBody *)self, 0, 0, -192);
            timer = data->sceneTimer - 1;
            data->sceneTimer = timer;
            if ((uint8_t)timer == 0) {
                data->sceneTimer = 7;
                self->step++;
                return;
            }
            break;
        case 2:
            self->rotation.heading -= 96;
            timer = data->sceneTimer - 1;
            data->sceneTimer = timer;
            if ((uint8_t)timer == 0) {
                self->step++;
                return;
            }
            break;
        case 3:
            self->animation = 10;
            self->step++;
            ENTITY_RESET_PHASE(self);
            return;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->previousAnimation = ANIMATION_NONE;
            }
            if ((signed char)self->animationPose == 9) {
                SpawnUnitsAtModelPart(self);
            }
    }
}

/* 0x800EA828 */
void Birdbot_JumpUpAndFlyOff(Actor *self)
{
    EntityPosition *from;
    int timer;
    uint32_t stopped;
    int distance;
    uint32_t heading;
    EntityPosition target;
    ResidualVector spot;
    short *speedY;
    BirdbotData *data = BIRDBOT_DATA(self);

    switch (self->phase) {
        case 0:
            self->animation = 13;
            self->acceleration.y = 24;
            self->velocity.y = 256;
            data->moveFlags = 0x49;
            self->airborne = 1;
            PlaySoundAt(0x193, &self->position.coordinates);
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 14;
                ENTITY_START_PHASE(self, 2);
            }
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            return;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            if (data->floorHeightData.floorHeight - 46 < (int)self->position.components.y.parts.units) {
                self->animation = 15;
                ENTITY_START_PHASE(self, 3);
            }
            from = &self->position.coordinates;
            target.x.value = 0;
            target.z.value = 0;
            distance = GetDistanceXZ(from, &target);
            spot = MakeHeadingVectorXZ((int16_t)(self->rotation.heading + ANGLE_180), distance);
            target.x.value = (short)spot.x << 16;
            target.z.value = (short)spot.z << 16;
            distance = GetDistanceXZ(from, &target);
            if ((int)distance != 0) {
                heading = GetHeadingTo(&target, from);
                MovePositionAtHeading(from, (uint32_t)heading, 0, 0, -16);
                return;
            }
            break;
        case 3:
            self->animation = 15;
            data->timer = 15;
            ENTITY_START_PHASE(self, 4);
        case 4:
            speedY = &self->velocity.y;
            *speedY = *speedY - 128;
            if (*speedY < -64) {
                *speedY = -64;
            }
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            if ((self->velocity.y <= 0) && (timer = data->timer - 1, data->timer = timer, (uint8_t)timer == 0)) {
                ENTITY_START_PHASE(self, 5);
                return;
            }
            break;
        case 5:
            self->acceleration.y = 64;
            ENTITY_START_PHASE(self, 6);
        case 6:
            stopped = Birdbot_FlyUntilWallHit(self, (int)self->rotation.heading);
            if (stopped != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                self->airborne = 0;
            }
    }
}

/* 0x800EDA68 */
void Birdbot_BackAwayZigzag(Actor *self)
{
    int value;
    uint32_t heading;
    BirdbotData *data = BIRDBOT_DATA(self);
    value = self->phase;
    switch ((uint8_t)value) {
        case 0:
            self->animation = 20;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = -320;
            data->moveFlags = 0;
            self->turnSpeed =
                ((0xaaaaaaaaU >>
                  ((g_randomSeed = (((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 0x1f)) &
                 1)
                    ? 1536
                    : -1536;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if ((data->contact != 0) || ((self->entityCollision & COLLISION_WALL) != 0)) {
                if ((self->variant & 0x80) == 0) {
                    self->rotation.heading += ANGLE_180;
                    data->nextAction = 30;
                    ENTITY_START_PHASE(self, 2);
                    break;
                }
                self->step = 5;
                ENTITY_RESET_PHASE(self);
                break;
            }
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityTowardNoSnap((EntityBody *)self, (int)heading + (int)self->turnSpeed, 32);
            break;
        case 2:
            if (value = data->nextAction - 1, data->nextAction = value, (signed char)value == 0) {
                ENTITY_START_PHASE(self, 1);
                self->turnSpeed = -self->turnSpeed;
                break;
            }
            break;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
}

/* 0x800ED85C */
void Birdbot_SpinningFall(Actor *self)
{
    int timer;
    int landed;
    BirdbotData *data = BIRDBOT_DATA(self);
    Model *trail;
    switch (self->phase) {
        case 0:
            data->moveFlags = 0x29;
            self->animation = 17;
            self->airborne = 1;
            self->acceleration.y = 64;
            self->turnSpeed = 65081;
            data->headingData.heading = self->rotation.heading;
            data->timer = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            self->rotation.heading += self->turnSpeed;
            landed = Birdbot_FallAndBounce(self, (int)data->headingData.heading);
            if (landed != 0) {
                self->animation = 18;
                ENTITY_START_PHASE(self, 2);
                self->airborne = 0;
            }
            if (((data->heldModelData.damage.damageTaken != 0) && ((data->timer & 1) == 0)) &&
                (trail = CreateStageModel(), trail != 0)) {
                trail->flags = 1;
                trail->type = 3;
                trail->variant = 6;
                trail->spawnFlags |= 2;
                trail->position.components.x.parts.units = self->position.components.x.parts.units;
                trail->position.components.y.parts.units = self->position.components.y.parts.units;
                trail->position.components.z.parts.units = self->position.components.z.parts.units;
                trail->spawn.settings.spawnSetting = 0;
                trail->spawn.settings.spawnSetting2 = 0;
                trail->spawn.values.spawnValue2 = 4;
            }
            data->timer++;
            return;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, (int)data->headingData.heading, 0, 0,
                                  (int)self->velocity.z);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->timer = 30;
                ENTITY_START_PHASE(self, 3);
                return;
            }
            break;
        case 3:
            if (((self->variant & 0x40) == 0) && (timer = data->timer - 1, data->timer = timer, (uint8_t)timer == 0)) {
                self->animation = 19;
                ENTITY_START_PHASE(self, 4);
                return;
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->heldModelData.damage.damageTaken = 0;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800ED744 */
void Birdbot_GlydesBaseA_Variant3(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    switch (self->step) {
        case 0:
            self->animation = 49;
            self->step++;
            data->hitData.animation.startFrame = 4;
            return;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -256);
            if (168 < self->position.components.z.parts.units) {
                self->position.components.z.parts.units = 168;
                self->animation = 50;
                self->step++;
            }
            return;
        case 2:
            if ((signed char)self->spawn.settings.spawnSetting == (signed char)self->spawn.settings.spawnSetting2)
                return;
            break;
        case 3:
            if ((signed char)self->spawn.settings.spawnSetting == (signed char)self->spawn.settings.spawnSetting2)
                return;
            self->animation = 51;
            break;
        case 4:
            if ((signed char)self->spawn.settings.spawnSetting == (signed char)self->spawn.settings.spawnSetting2)
                return;
            self->animation = 52;
            break;
        case 5:
            if ((signed char)self->spawn.settings.spawnSetting == (signed char)self->spawn.settings.spawnSetting2)
                return;
            self->position.components.x.parts.units = -2608;
            self->position.components.y.parts.units = -800;
            self->position.components.z.parts.units = 102;
            self->animation = 53;
            break;
        default:
            return;
    }
    self->step++;
    self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
}

/* 0x800EC788 */
void Birdbot_InitVariant3(Actor *self)
{
    uint32_t result;
    int life;
    BirdbotData *data = BIRDBOT_DATA(self);
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 28;
    self->previousAnimation = ANIMATION_NONE;
    life = g_entityStats[self->type][self->subtype].life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_birdbotVariant3CollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hitReactionData.homeHeading = self->rotation.heading;
    ENTITY_START_STATE(self, 1);
    self->parts[2].display &= ~PART_HIDDEN;
    *(signed char *)&self->parts[6].display |= PART_HIDDEN;
    *(signed char *)&self->parts[7].display |= PART_HIDDEN;
    *(signed char *)&self->parts[8].display |= PART_HIDDEN;
    self->position.components.y.parts.units -= 16;
    MoveEntityLocal((EntityBody *)self, 0, 0, 2240);
    *(signed char *)&self->parts[0].display |= PART_HIDDEN;
    *(signed char *)&self->parts[4].display |= PART_HIDDEN;
    *(signed char *)&self->parts[5].display |= PART_HIDDEN;
    Birdbot_Variant3_Update(self);
}

/* 0x800EC340 */
void SpawnUnitsAtModelPart(Actor *self)
{
    Model *spawnedModel;
    Unit *spawnedUnit;
    short spotZ;
    struct {
        ResidualVector partPoint;
        ResidualVector spot;
    } points;
    points.partPoint.x = 0;
    points.partPoint.y = 0;
    points.partPoint.z = -96;
    TransformPointByModelPart(self, 2, &points.partPoint, &points.spot);
    spawnedUnit = CreateCommonUnit();
    if (spawnedUnit != 0) {
        spawnedUnit->flags = 3;
        spawnedUnit->type = 0;
        spawnedUnit->variant = 0;
        spawnedUnit->spawnFlags |= 2;
        UNIT_SPATIAL_DATA(spawnedUnit)->motion.position = points.spot;
        spawnedUnit->spawn.values.spawnValue = 0x38;
    }
    if (++self->phase == 3) {
        spawnedModel = CreateCommonModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->type = 7;
            spawnedModel->subtype = 0;
            spawnedModel->variant = 0x10;
            spawnedModel->spawnFlags |= 2;
            spawnedModel->position.components.x.parts.units = points.spot.x << g_mapScaleShift;
            spawnedModel->position.components.y.parts.units = points.spot.y << g_mapScaleShift;
            spotZ = points.spot.z << g_mapScaleShift;
            spawnedModel->spawn.values.spawnValue = 0x30;
            spawnedModel->spawn.values.spawnValue2 = 0;
            spawnedModel->position.components.z.parts.units = spotZ;
        }
        spawnedModel = CreateStageModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->type = 3;
            spawnedModel->variant = 6;
            spawnedModel->spawnFlags |= 2;
            spawnedModel->position.components.x.parts.units = points.spot.x;
            spawnedModel->position.components.y.parts.units = points.spot.y;
            spawnedModel->position.components.z.parts.units = points.spot.z;
            spawnedModel->spawn.settings.spawnSetting = 0;
            spawnedModel->spawn.settings.spawnSetting2 = 0;
            spawnedModel->spawn.values.spawnValue2 = 0;
        }
    }
}

/* 0x800E8F3C */
void Birdbot_InitBesideParent(Actor *self)
{
    int variant;
    uint8_t areaSignal;
    int life;
    int heading;
    EntityStats *stats;
    BirdbotData *data = BIRDBOT_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE;
    stats = g_entityStats[self->type];
    life = stats[1].life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_birdbotBesideParentCollisionShape;
    self->extraCollisionShapes = g_birdbotBesideParentExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->wasOnEntity = 0;
    self->onEntity = 0;
    self->entityCollision = 0;
    self->mapCollision = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    areaSignal = FindAreaSignalForEntity(self, 1);
    data->areaSignal = areaSignal;
    data->heldModelData.damage.swayAngle = 64;
    variant = self->variant;
    ENTITY_START_STATE(self, 1);
    switch (variant & 0xf) {
        case 0:
            data->nextAction = 2;
            *(signed char *)&self->parts[2].display |= PART_HIDDEN;
            self->parts[6].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[8].display |= PART_HIDDEN;
            MarkEntityCell((uint32_t)self->index, 0);
            break;
        case 1:
            data->nextAction = 1;
            self->parts[2].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            self->step = 10;
            break;
        case 2:
            self->animation = 13;
            data->nextAction = 1;
            self->parts[2].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            self->step = 11;
            break;
        case 3:
            self->animation = 25;
            data->nextAction = 1;
            self->parts[2].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            data->moveFlags |= 0x40;
            self->step = 13;
            break;
        case 4:
            data->nextAction = 2;
            *(signed char *)&self->parts[2].display |= PART_HIDDEN;
            self->parts[6].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[8].display |= PART_HIDDEN;
            data->moveFlags |= 0x40;
            self->step = 14;
            MarkEntityCell((uint32_t)self->index, 0);
            heading = (uint16_t)self->rotation.heading;
            self->moveHeading = heading;
            PlaceNextToParentModel(self, 0, (int16_t)heading);
    }
    self->parts[1].display &= ~PART_HIDDEN;
    *(signed char *)&self->parts[9].display |= PART_HIDDEN;
    *(signed char *)&self->parts[10].display |= PART_HIDDEN;
    *(signed char *)&self->parts[11].display |= PART_HIDDEN;
}

/* 0x800EA65C */
void Birdbot_NinoRoof_InitVariant1(Actor *self)
{
    int variant;
    int life;
    EntityStats *stats;
    BirdbotData *data = BIRDBOT_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE;
    stats = g_entityStats[self->type];
    life = (uint16_t)stats[2].life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_birdbotNinoRoofVariant1CollisionShape;
    self->extraCollisionShapes = g_birdbotNinoRoofVariant1ExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->entityCollision = 0;
    self->mapCollision = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->moveFlags |= 0x40;
    variant = self->variant;
    ENTITY_START_STATE(self, 1);
    if (variant != 0) {
        self->step = 1;
    }
    data->nextAction = 0;
    self->parts[2].display &= ~PART_HIDDEN;
    *(signed char *)&self->parts[6].display |= PART_HIDDEN;
    *(signed char *)&self->parts[7].display |= PART_HIDDEN;
    *(signed char *)&self->parts[8].display |= PART_HIDDEN;
    self->parts[1].display &= ~PART_HIDDEN;
    *(signed char *)&self->parts[9].display |= PART_HIDDEN;
    *(signed char *)&self->parts[10].display |= PART_HIDDEN;
    *(signed char *)&self->parts[11].display |= PART_HIDDEN;
}

/* 0x800E9408 */
void Birdbot_ChaseTarget(Actor *self)
{
    BirdbotData *data;
    Player *player;
    short *forwardSpeed;
    EntityPosition *from;
    int r;
    int angleDifference;
    int distance;
    EntityPosition target;
    data = BIRDBOT_DATA(self);
    player = &g_player;
    Birdbot_GetTargetPosition(self, &target);
    ReadOriginalStackForBirdbotTarget(self, &target, 72); /* original stack */
    if (self->phase == 0) {
        self->animation = 2;
        data->timer = 0;
        ENTITY_START_PHASE(self, 1);
    }
    forwardSpeed = &self->velocity.z;
    if (ApproachMagnitude(forwardSpeed, -16, 320) != 0) {
        *forwardSpeed = -320;
    }
    from = &self->position.coordinates;
    r = GetHeadingTo(&target, from);
    TurnEntityToward((EntityBody *)self, r, (data->timer & 3) * 8 + 48);
    MoveEntityLocal((EntityBody *)self, 0, 0, *forwardSpeed);
    r = Birdbot_CheckTargetInRange(self, &target, &angleDifference, &distance);
    if (r != 0) {
        Birdbot_StartAttackForRange(self, r);
    }
    switch (r = self->spawn.settings.spawnSetting & 0xf) {
        case 3:
            if ((int)GetDistanceXZ(from, &player->position.coordinates) < 900) {
                data->heldModelData.damage.partSet = 0xf0;
            }
            break;
        case 4:
            if ((int)GetDistanceXZ(from, &player->position.coordinates) < 900) {
                self->spawn.settings.spawnSetting = 0;
            }
            break;
    }
    if (FindEntityInNearbyCells((EntityBody *)self, &data->headingData.nearbyLink, 0) != 0 &&
        ((signed char)self->spawn.settings.spawnSetting & 0x80) == 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    Birdbot_ReactToAreaSignal(self, data, distance, angleDifference);
    if ((data->contact & BIRDBOT_CONTACT_WALL) != 0) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        Birdbot_TurnAfterWallHit(self);
    }
}

/* 0x800EAC58 */
void Birdbot_ReactToAreaSignal(Actor *self, BirdbotData *data, int playerAngle, int playerDistance)
{
    int behavior;
    int inRange;
    EntityPosition target;
    PlayerInputData *player;
    int angleDifference;
    int distance;
    behavior = self->spawn.settings.spawnSetting & 0xf;
    player = PLAYER_INPUT_DATA(&g_player);
    if (data->heldModelData.damage.partSet != 0) {
        behavior = 0;
    }
    switch (behavior) {
        case 0:
            if (((unsigned)playerAngle + 512U) <= ANGLE_90 && playerDistance <= 1000 &&
                (player->state.stateAndAction == 0xf01 || (char)player->state.stateAndAction == 2)) {
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 1:
        case 2:
            if ((ReadAreaSignal(data->areaSignal, 0) & (0x100U << (signed char)self->spawn.settings.spawnSetting2)) !=
                0) {
                if (playerDistance < 1000) {
                    ENTITY_RESET_PHASE(self);
                    self->step = 6;
                    break;
                }
                if ((self->spawn.settings.spawnSetting & 0xf) != 0 && data->heldModelData.damage.partSet == 0) {
                    self->spawn.settings.spawnSetting &= 0xf0;
                }
                Birdbot_GetTargetPosition(self, &target);
                inRange = Birdbot_CheckTargetInRange(self, &target, &angleDifference, &distance);
                if (inRange == 0) {
                    self->step = 0;
                    ENTITY_RESET_PHASE(self);
                } else {
                    Birdbot_StartAttackForRange(self, inRange);
                }
            }
            break;
    }
}

/* 0x800ED5C0 */
void Birdbot_CalincaTundra_Init(Actor *self)
{
    BirdbotData *data;
    EntityStats *stats;
    int life;
    data = BIRDBOT_DATA(self);
    if (AttachEntityModelVariant(self, &self->spawn.settings.spawnSetting) == 0) {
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
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_birdbotCalincaTundraCollisionShape;
    self->extraCollisionShapes = g_birdbotCalincaTundraExtraShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->areaSignal = 0x1e;
    self->parts[2].display &= ~PART_HIDDEN;
    *(signed char *)&self->parts[6].display |= PART_HIDDEN;
    *(signed char *)&self->parts[7].display |= PART_HIDDEN;
    *(signed char *)&self->parts[8].display |= PART_HIDDEN;
    ENTITY_START_STATE(self, 1);
    switch (self->variant & 0xf) {
        case 0:
            self->velocity.y = -768;
            self->velocity.z = -128;
            data->heldModelData.damage.damageTaken = 1;
            break;
        case 1:
            data->heldModelData.damage.damageTaken = 1;
            break;
        case 2:
            self->step = 1;
            break;
    }
    Birdbot_CalincaTundra_RunStep(self);
}

/* 0x800E8AFC */
void UpdateBirdbot_TrainScenes(Actor *self)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_birdbotTrainScenesStates[self->state](self, data, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (uint32_t)data->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((data->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800E8C10 */
void Birdbot_TrainScenes_Init(Actor *self, void *data, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->extraCollisionShapeCount = 0;
    self->animation = 0;
    self->airborne = 0;
    self->collisionShape = &g_birdbotTrainScenesCollisionShape;
    self->previousAnimation = ANIMATION_NONE;
    ENTITY_START_STATE(self, 1);
    Birdbot_TrainScenes_RunAction(self, data, scene);
}

/* 0x800E8CF8 */
void Birdbot_TrainScenes_StartAnimation1(Actor *self, void *data, EventScene *scene)
{
    if (scene->actorTimeData.actor.actorTime == 0) {
        self->animation = 1;
    }
}

/* 0x800ED1A8 */
void BirdbotPilot_RemoveAndDecrementCount(Actor *self)
{
    g_glydesBaseEnemiesLeft--;
    RemoveActor(self);
}

/* 0x800EB460 */
uint32_t BirdbotPilot_UpdateCollisionFlags(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    uint32_t collision;
    int bounced;
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & COLLISION_WALL) != 0) {
            data->contact |= 0x21;
        }
        if ((data->moveFlags & 1) != 0) {
            bounced = ReflectAnglesOnCollision(&self->rotation, collision);
            if (bounced != 0) {
                data->contact |= BIRDBOT_CONTACT_BOUNCE;
            }
        }
    }
    if ((signed char)self->onEntity != 0) {
        data->contact |= BIRDBOT_CONTACT_BUMPED;
    }
    return 0;
}

/* 0x800EC614 */
uint32_t Birdbot_NinoRoofScene_CollideWithMap(Actor *self)
{
    int mapHit;
    uint32_t collision;
    mapHit = TestEntityMapCollision((EntityBody *)self);
    if (mapHit < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        self->mapCollision = collision;
    }
    return 0;
}

/* 0x800EAC2C */
void Birdbot_StartAttackForRange(Actor *self, int inRange)
{
    switch (inRange) {
        case 1:
            self->step = 4;
            ENTITY_RESET_PHASE(self);
            break;
        case 2:
            self->step = 5;
            ENTITY_RESET_PHASE(self);
            return;
            break;
    }
}

/* 0x800EDAB8 */
void BirdbotPilot_TogglePartPair(Actor *self, BirdbotData *data)
{
    uint16_t *parts;
    parts = &g_birdbotPilotBlinkParts[self->variant * 2];
    if ((data->partToggleData.sceneAnimationFrame & BIRDBOT_BLINK_SHOW_FIRST) != 0) {
        self->parts[*parts++].display &= ~PART_HIDDEN;
        self->parts[*parts].display |= PART_HIDDEN;
    } else {
        self->parts[*parts++].display |= PART_HIDDEN;
        self->parts[*parts].display &= ~PART_HIDDEN;
    }
    data->partToggleData.sceneAnimationFrame ^= BIRDBOT_BLINK_SHOW_FIRST;
}

/* 0x800EDB6C */
void BirdbotPilot_ShowSecondBlinkPart(Actor *self, BirdbotData *data)
{
    uint16_t *parts = &g_birdbotPilotBlinkParts[self->variant * 2];
    data->partToggleData.sceneAnimationFrame = 0;
    self->parts[*parts++].display |= PART_HIDDEN;
    self->parts[*parts].display &= ~PART_HIDDEN;
}

/* 0x800EBC30 */
void Birdbot_ShowSecondBlinkPart(Actor *self, BirdbotData *data)
{
    uint16_t *parts = &g_birdbotBlinkParts[self->variant * 2];
    data->heldModelData.damage.partSet = 0;
    self->parts[*parts++].display |= PART_HIDDEN;
    self->parts[*parts].display &= ~PART_HIDDEN;
}

/* 0x800EBC8C */
void Birdbot_ShowFirstBlinkPart(Actor *self, BirdbotData *data)
{
    uint16_t *parts = &g_birdbotBlinkParts[self->variant * 2];
    data->heldModelData.damage.partSet = 1;
    self->parts[*parts++].display &= ~PART_HIDDEN;
    self->parts[*parts].display |= PART_HIDDEN;
}

/* 0x800E9810 */
void Birdbot_TurnAfterWallHit(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    uint32_t *entityCollision = &self->entityCollision;
    uint32_t wallHit;
    int angleDifference;
    uint32_t heading;
    EntityPosition wallPoint;

    if (self->phase == 0) {
        data->moveFlags = 0;
        wallHit = *entityCollision;
        if (wallHit == 0) {
            wallHit = self->mapCollision;
        }
        wallPoint.z.value = 0;
        wallPoint.x.value = 0;
        if ((wallHit & 0x100) != 0) {
            wallPoint.x.value = -0x1000000;
        }
        if ((wallHit & 0x200) != 0) {
            wallPoint.x.value = 0x1000000;
        }
        if ((wallHit & 0x400) != 0) {
            wallPoint.z.value = -0x1000000;
        }
        if ((wallHit & 0x800) != 0) {
            wallPoint.z.value = 0x1000000;
        }
        wallPoint.x.value += self->position.components.x.value;
        wallPoint.z.value += self->position.components.z.value;
        heading = GetHeadingTo(&wallPoint, &self->position.coordinates);
        angleDifference = ShortestAngleDelta12((int)self->rotation.heading, (int)heading);
        self->turnSpeed = (angleDifference < 0) ? -48 : 48;
        ENTITY_START_PHASE(self, 1);
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
    self->rotation.heading += self->turnSpeed;
    if ((data->contact & BIRDBOT_CONTACT_WALL) == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E9CF0 */
void Birdbot_TurnToTargetAndAnimate(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    int angleDifference;
    int heading;
    int distance;
    EntityPosition target;

    Birdbot_GetTargetPosition(self, &target);
    ReadOriginalStackForBirdbotTarget(self, &target, 64); /* original stack */
    switch (self->phase) {
        case 0:
            data->moveFlags = 0;
            data->nextAction = 2;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (Birdbot_WaitForAnimationEnd(self) != 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            self->animation = 7;
            ENTITY_START_PHASE(self, 3);
            break;
        case 3:
            if ((self->animationEvents & 1) != 0) {
                data->nextAction = 3;
                data->moveFlags |= 2;
            }
            if ((signed char)self->animationPose == 8) {
                PlaySoundAt(0x111, &self->position.coordinates);
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (Birdbot_CheckTargetInRange(self, &target, &angleDifference, &distance) != 2) {
                    ENTITY_START_PHASE(self, 6);
                } else {
                    ENTITY_START_PHASE(self, 4);
                }
            }
            break;
        case 4:
            self->animation = 8;
            data->moveFlags &= 0xfd;
            ENTITY_START_PHASE(self, 5);
            break;
        case 5:
            heading = GetHeadingTo(&target, &self->position.coordinates);
            TurnEntityToward((EntityBody *)self, heading - 48, 32);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 7;
                data->turnSteps = 6;
                data->moveFlags |= 2;
                ENTITY_START_PHASE(self, 3);
            }
            break;
        case 6:
            self->animation = 9;
            data->moveFlags &= 0xfd;
            ENTITY_START_PHASE(self, 7);
            break;
        case 7:
            if ((self->animationEvents & 1) != 0) {
                data->nextAction = 2;
            }
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800E9EC8 */
void Birdbot_PlayAnimation11WithSound(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    int rangeResult;
    int angleToTarget;
    int distanceToTarget;
    EntityPosition target;
    switch (self->phase) {
        case 0:
            data->moveFlags = 0;
            data->nextAction = 2;
            ENTITY_START_PHASE(self, 1);
            PlaySoundAt(0x195, &self->position.coordinates);
        case 1:
            if (Birdbot_WaitForAnimationEnd(self) != 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            self->animation = 11;
            data->timer = 90;
            ENTITY_START_PHASE(self, 3);
            break;
        case 3:
            if (--data->timer == 0) {
                self->animation = 12;
                ENTITY_START_PHASE(self, 4);
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if ((self->spawn.settings.spawnSetting & 0xf) != 0 && data->heldModelData.damage.partSet == 0) {
                    self->spawn.settings.spawnSetting &= 0xf0;
                }
                Birdbot_GetTargetPosition(self, &target);
                ReadOriginalStackForBirdbotTarget(self, &target, 56); /* original stack */
                rangeResult = Birdbot_CheckTargetInRange(self, &target, &angleToTarget, &distanceToTarget);
                if (rangeResult == 0) {
                    self->step = 0;
                    ENTITY_RESET_PHASE(self);
                } else {
                    Birdbot_StartAttackForRange(self, rangeResult);
                }
            }
            break;
    }
}

/* 0x800EA1CC */
void Birdbot_Variant1_TurnQuarter(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    uint8_t phase;
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 18;
            data->turnSteps = 9;
            data->moveFlags = 0;
            self->rotation.heading += ANGLE_90;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 19;
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                if (self->life < 0) {
                    ENTITY_START_STATE(self, 3);
                    data->hitReactionData.reaction.pilotSetting = 2;
                    return;
                }
            }
            break;
    }
}

/* 0x800EA28C */
void Birdbot_Variant1_Fall(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    uint8_t phase;
    int landed;
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 15;
            self->acceleration.y = 24;
            self->velocity.y = 0;
            if (2 <= data->nextAction) {
                data->nextAction = 3;
            }
            data->moveFlags = 9;
            self->airborne = 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            landed = Birdbot_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->animation = 16;
                ENTITY_START_PHASE(self, 2);
                self->airborne = 0;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            return;
    }
}

/* 0x800E9C98 */
uint32_t Birdbot_WaitForAnimationEnd(Actor *self)
{
    if (self->subPhase == 0) {
        if (self->animation == 2) {
            self->animation = 3;
            self->subPhase = 1;
        } else {
            return 1;
        }
    } else {
        if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x800E939C */
void Birdbot_StepBackThenIdle(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    if (self->phase == 0) {
        data->moveFlags = 0;
        self->animation = 1;
        self->velocity.y = 0;
        self->velocity.z = -320;
        self->airborne = 0;
        data->nextAction = 2;
        ENTITY_START_PHASE(self, 1);
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->animation = 2;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EA668 */
void Birdbot_LandThenRecover(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    uint8_t phase;
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 16;
            data->nextAction = 1;
            data->moveFlags = 9;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 4;
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if ((self->animationEvents & 1) != 0) {
                data->nextAction = 2;
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EBF98 */
void Birdbot_GlydesBaseB_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelVariant(self, g_birdbotGlydesBaseBModels + self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = g_birdbotGlydesBaseBAnimations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_birdbotGlydesBaseBCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    switch (self->variant) {
        case 1:
            self->parts[2].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 0:
        case 2:
        case 3:
            self->parts[2].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[8].display |= PART_HIDDEN;
            break;
    }
    ENTITY_START_STATE(self, 1);
    Birdbot_GlydesBaseB_Run(self);
}

/* 0x800EC120 */
void Birdbot_GlydesBaseB_Variant0(Actor *self)
{
    switch ((uint8_t)(self->step)) {
        case 0:
            if (*(signed char *)&self->spawn.settings.spawnSetting !=
                *(signed char *)&self->spawn.settings.spawnSetting2) {
                self->step = 1;
                self->animation = 55;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
            }
            break;
        case 1:
            if (*(signed char *)&self->animationStatus < 0) {
                self->step = 2;
                self->animation = 56;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                return;
            }
            break;
        case 2:
            if (*(signed char *)&self->animationStatus < 0) {
                self->step = 3;
                self->animation = 57;
                return;
            }
            break;
    }
}

/* 0x800EC2A4 */
void Birdbot_GlydesBaseB_Variant2(Actor *self)
{
    switch ((uint8_t)(self->step)) {
        case 0:
            if (*(signed char *)&self->spawn.settings.spawnSetting !=
                *(signed char *)&self->spawn.settings.spawnSetting2) {
                self->step = 1;
                self->animation = 63;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
            }
            break;
        case 1:
            if (*(signed char *)&self->spawn.settings.spawnSetting !=
                *(signed char *)&self->spawn.settings.spawnSetting2) {
                self->step = 2;
                self->animation = 64;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                return;
            }
            break;
        case 2:
            if (*(signed char *)&self->animationStatus < 0) {
                self->step = 3;
                self->animation = 65;
                return;
            }
            break;
    }
}

/* 0x800EC350 */
void Birdbot_GlydesBaseB_Variant3(Actor *self)
{
    signed char timer;
    switch (self->step) {
        case 0:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step = 1;
                self->animation = 67;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
                self->spawn.settings.spawnSetting3 = 0xc;
            }
            break;
        case 1:
            timer = --self->spawn.settings.spawnSetting3;
            if (timer == 0) {
                self->animation = 68;
                self->step++;
                return;
            }
            break;
    }
}

/* 0x800E7B04 in DAT/ST15T.BIN */
void BirdbotPilot_RunStepUntilLifted(Actor *self)
{
    uint32_t result;
    int startedFalling;
    BirdbotData *data = BIRDBOT_DATA(self);
    if (self->entityCollision != 0) {
        Birdbot_UpdateCollisionFlags(self);
    }
    if ((((signed char)self->wasOnEntity != 0) && ((signed char)self->onEntity == 0)) && ((data->moveFlags & 8) == 0)) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    result = BirdbotPilot_CheckHit(self);
    switch (result) {
        case 1:
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            break;
        case 2:
            self->velocity.y = -768;
            self->velocity.z = -128;
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
    g_birdbotPilotSteps[self->step](self);
    startedFalling = Birdbot_MoveWithCollision(self);
    if ((startedFalling != 0) && ((BIRDBOT_DATA(self)->moveFlags & 8) == 0)) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    result = TryPlayerLiftEntity(self, 0);
    if (result != 0) {
        ENTITY_START_STATE(self, 2);
        data->moveFlags |= BIRDBOT_KNOCKED_OVER;
        self->onEntity = 0;
    }
}

/* 0x800EFB70 */
void Birdbot_FlyingShipDockScene_Variant0(Actor *self)
{
    BIRDBOT_DATA(self)->heldModelData.damage.damageTaken = 1;
}

/* 0x800EFB7C */
void Birdbot_FlyingShipDockScene_Variant0_2(Actor *self)
{
    BIRDBOT_DATA(self)->heldModelData.damage.damageTaken = 1;
}

/* 0x800EB058 */
uint32_t Birdbot_FlyUntilWallHit(Actor *self, uint32_t heading)
{
    if ((BIRDBOT_DATA(self)->contact & (BIRDBOT_CONTACT_BOUNCE | BIRDBOT_CONTACT_BUMPED)) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z >>= 2;
        self->rotation.pitch = 0;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    if (2048 < self->velocity.y) {
        self->velocity.y = 2048;
    }
    return 0;
}

/* 0x800EB830 */
void Birdbot_NinoRoofScene_Variant0(Actor *self)
{
    EventScene *scene = &g_eventScene;

    g_birdbotNinoRoofSceneVariant0Cues[scene->cue](self, scene);
}

/* 0x800EBB38 */
uint32_t BirdbotPilot_MoveWithCollision(Actor *self)
{
    uint16_t floorHeight;
    uint32_t mapTest;
    int floorY;
    uint32_t collision;
    BirdbotData *data = BIRDBOT_DATA(self);
    collision = 0;
    data->contact = 0;
    mapTest = TestEntityMapCollision((EntityBody *)self);
    if ((mapTest & 0x20000000) != 0) {
        data->contact |= 8;
    }
    if ((int)mapTest < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        self->mapCollision = collision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact = 1;
        }
        if ((data->moveFlags & 1) != 0) {
            floorY = ReflectAnglesOnCollision(&self->rotation, collision);
            if (floorY != 0) {
                data->contact |= 2;
            }
        }
    }
    floorY = GetEntityFloorHeight((EntityBody *)self);
    floorHeight = (uint16_t)floorY;
    data->floorHeightData.floorHeight = floorHeight;
    if ((signed char)self->onEntity == 0) {
        if ((signed char)self->airborne == 0) {
            if (32 < floorY - self->position.components.y.parts.units) {
                data->contact |= 4;
                return 1;
            }
            self->position.components.y.parts.units = floorHeight;
            return 0;
        }
        if (((data->moveFlags & 1) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
            self->airborne = 0;
            self->position.components.y.parts.units = floorHeight;
            data->contact |= 2;
        }
    }
    return 0;
}

/* 0x800E8840 */
void Birdbot_DashAtPlayer(Actor *self)
{
    uint8_t value;
    int angleDifference;
    uint32_t heading;
    ShortVector position;
    BirdbotData *data = BIRDBOT_DATA(self);
    value = self->phase;
    switch (value) {
        case 0:
            data->moveFlags = 0x20;
            PlaySoundAt(SOUND_BIRDBOT_DASH, &self->position.coordinates);
            self->velocity.z = 768;
            self->acceleration.z = -48;
            if (data->floorHeightData.pilot.pilotHitReaction == 2) {
                self->velocity.z = 1280;
            }
            position.x = self->position.components.x.parts.units;
            position.y = self->position.components.y.parts.units;
            position.z = self->position.components.z.parts.units;
            heading = GetHeadingToShort(((BirdbotDashData *)data)->hitPoint, &position.x);
            angleDifference = ShortestAngleDelta12((int)self->rotation.heading, (int)heading);
            if (angleDifference + 1024U < ANGLE_180) {
                self->animation = 24;
                data->timer = 8;
            } else {
                self->animation = 23;
                data->timer = 9;
                self->velocity.z = -self->velocity.z;
                self->acceleration.z = -self->acceleration.z;
            }
            self->rotation.heading += 32;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
            self->velocity.z += self->acceleration.z;
            value = --data->timer;
            if ((value == 0) || (0 <= (short)(self->velocity.z ^ self->acceleration.z))) {
                ENTITY_START_PHASE(self, 2);
            }
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800E89F0 */
void Birdbot_TurnQuarter(Actor *self)
{
    uint8_t phase;
    BirdbotData *data = BIRDBOT_DATA(self);
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 18;
            data->turnSteps = 9;
            data->moveFlags = 0;
            self->rotation.heading += ANGLE_90;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 19;
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800E8C9C */
void Birdbot_Carried(Actor *self)
{
    uint16_t playerHeading;
    int release;
    LongVector velocity;
    EntityBody *player = &g_playerEntity;
    BirdbotData *data = BIRDBOT_DATA(self);
    if (self->phase == 0) {
        NEXT_RANDOM2();
        data->timer = g_birdbotCryDelays[(g_randomSeed & 0xf) * 4];
        self->animation = 22;
        ENTITY_START_PHASE(self, 1);
    }
    if (--data->timer == 0) {
        PlaySoundAt(SOUND_BIRDBOT_CRY, 0);
        NEXT_RANDOM2();
        data->timer = g_birdbotCryDelays[(g_randomSeed & 0xf) * 4];
    }
    PlaceLiftedEntity((EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&velocity, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = (short)velocity.y;
            self->velocity.z = (short)velocity.z;
            data->moveFlags = 0x11;
            PlaySoundAt(0x196, &self->position.coordinates);
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->moveFlags = 1;
            PlaySoundAt(0x192, &self->position.coordinates);
        }
        self->acceleration.y = 64;
        playerHeading = player->rotation.heading;
        self->rotation.heading = playerHeading;
        data->headingData.heading = playerHeading;
        self->airborne = 1;
        self->life = 1;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Birdbot_RollAndBounce(self);
    }
}

/* 0x800EDC00 */
void Birdbot_CalincaTundra_DashAtPlayer(Actor *self)
{
    uint8_t value;
    int angleDifference;
    uint32_t heading;
    ShortVector position;
    BirdbotData *data = BIRDBOT_DATA(self);
    value = self->phase;
    switch (value) {
        case 0:
            data->moveFlags = 0x20;
            self->velocity.z = 768;
            self->acceleration.z = -48;
            if (data->floorHeightData.pilot.pilotHitReaction == 2) {
                self->velocity.z = 1280;
            }
            position.x = self->position.components.x.parts.units;
            position.y = self->position.components.y.parts.units;
            position.z = self->position.components.z.parts.units;
            heading = GetHeadingToShort(((BirdbotDashData *)data)->hitPoint, &position.x);
            angleDifference = ShortestAngleDelta12((int)self->rotation.heading, (int)heading);
            if (angleDifference + 1024U < ANGLE_180) {
                self->animation = 24;
                data->timer = 8;
            } else {
                self->animation = 23;
                data->timer = 9;
                self->velocity.z = -self->velocity.z;
                self->acceleration.z = -self->acceleration.z;
            }
            self->rotation.heading += 32;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
            self->velocity.z += self->acceleration.z;
            value = --data->timer;
            if ((value == 0) || (0 <= (short)(self->velocity.z ^ self->acceleration.z))) {
                ENTITY_START_PHASE(self, 2);
            }
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EE050 */
void Birdbot_CalincaTundra_Carried(Actor *self)
{
    uint16_t playerHeading;
    int release;
    LongVector velocity;
    EntityBody *player = &g_playerEntity;
    BirdbotData *data = BIRDBOT_DATA(self);
    if (self->phase == 0) {
        NEXT_RANDOM2();
        data->timer = g_birdbotCalincaTundraCryDelays[(g_randomSeed & 0xf) * 4];
        self->animation = 22;
        ENTITY_START_PHASE(self, 1);
    }
    if (--data->timer == 0) {
        NEXT_RANDOM2();
        data->timer = g_birdbotCalincaTundraCryDelays[(g_randomSeed & 0xf) * 4];
    }
    PlaceLiftedEntity((EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&velocity, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = (short)velocity.y;
            self->velocity.z = (short)velocity.z;
            data->moveFlags = 0x11;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->moveFlags = 1;
        }
        self->acceleration.y = 64;
        playerHeading = player->rotation.heading;
        self->rotation.heading = playerHeading;
        data->headingData.heading = playerHeading;
        self->airborne = 1;
        self->life = 1;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Birdbot_RollAndBounce(self);
    }
}

/* 0x800E81D8 */
void Birdbot_InitVariant0(Actor *self)
{
    BirdbotData *data;
    EntityStats *stats;
    int life;
    data = BIRDBOT_DATA(self);
    if (AttachEntityModelVariant(self, &self->spawn.settings.spawnSetting) == 0) {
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
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_birdbotVariant0CollisionShape;
    self->extraCollisionShapes = g_birdbotExtraShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->areaSignal = 0x1e;
    self->parts[2].display &= ~PART_HIDDEN;
    *(signed char *)&self->parts[6].display |= PART_HIDDEN;
    *(signed char *)&self->parts[7].display |= PART_HIDDEN;
    *(signed char *)&self->parts[8].display |= PART_HIDDEN;
    ENTITY_START_STATE(self, 1);
    switch (self->variant & 0xf) {
        case 0:
            self->velocity.y = -768;
            self->velocity.z = -128;
            data->heldModelData.damage.damageTaken = 1;
            PlaySoundAt(0x191, &self->position.coordinates);
            break;
        case 1:
            data->heldModelData.damage.damageTaken = 1;
            PlaySoundAt(0x191, &self->position.coordinates);
            break;
        case 2:
            self->step = 1;
            break;
    }
    BirdbotPilot_RunStepUntilLifted(self);
}

/* 0x800EAA80 */
void Birdbot_PickUpGlydeBomb(Actor *self)
{
    Model *model;
    BirdbotData *data = BIRDBOT_DATA(self);
    if (self->phase == 0) {
        data->moveFlags = 0x40;
        self->animation = 28;
        data->heldModelData.heldModel = 0;
        model = CreateStageModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 0x22;
            model->subtype = 0;
            model->variant = 1;
            model->spawn.settings.spawnSetting = 0;
            data->heldModelData.heldModel = model;
            data->moveFlags |= 2;
        }
        ENTITY_START_PHASE(self, 1);
    } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    if (data->heldModelData.heldModel != 0) {
        PlaceAtModelPartMidpoint(self, data->heldModelData.heldModel, &g_birdbotCarryParts);
    }
}

/* 0x800EB398 */
void PlaceAtModelPartMidpoint(Actor *carrier, Model *entity, const PaddedShortVector *point)
{
    PaddedShortVector partPoints[2];

    partPoints[0] = *point;
    TransformPointByModelPart(carrier, 2, &partPoints[0], &partPoints[0]);
    partPoints[1] = *point;
    TransformPointByModelPart(carrier, 3, &partPoints[1], &partPoints[1]);
    entity->previousPosition = entity->position.coordinates;
    *(EntityFacing *)&entity->previousRotation = *(EntityFacing *)&entity->rotation;
    entity->position.components.x.parts.units = (partPoints[0].x + partPoints[1].x) >> 1;
    entity->position.components.y.parts.units = (partPoints[0].y + partPoints[1].y) >> 1;
    entity->position.components.z.parts.units = (partPoints[0].z + partPoints[1].z) >> 1;
    entity->rotation.heading = carrier->rotation.heading;
}

/* 0x800EAC38 */
void Birdbot_ReleaseGlydeBomb(Actor *self)
{
    Model *held;
    BirdbotData *data = BIRDBOT_DATA(self);
    held = BIRDBOT_DATA(self)->heldModelData.heldModel;
    switch (self->phase) {
        case 0:
            data->moveFlags = 0x42;
            self->animation = 32;
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->timer = 3;
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if (--data->timer == 0) {
                self->animation = 33;
                ENTITY_START_PHASE(self, 3);
                NEXT_RANDOM2();
                PlaySoundAt((((g_randomSeed & 1) != 0) ? 0xfffffffb + (0x1a9) : (0x1a9)), &self->position.coordinates);
                return;
            }
            break;
        case 3:
            if (held != 0) {
                PlaceAtModelPartMidpoint(self, held, &g_birdbotCarryParts);
            }
            if ((signed char)self->animationPose == 17) {
                if (held != 0) {
                    held->spawn.settings.spawnSetting = 1;
                    held->velocity.y = -768;
                    held->velocity.z = -512;
                }
                data->moveFlags &= 0xfd;
                ENTITY_START_PHASE(self, 4);
            }
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EADCC */
void Birdbot_SpinRandomDirection(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    int hitWall;
    switch (self->phase) {
        case 0:
            data->moveFlags = 0x40;
            self->animation = 20;
            self->turnSpeed = 64;
            NEXT_RANDOM2();
            if ((g_randomSeed & 1) != 0) {
                self->turnSpeed = -self->turnSpeed;
            }
            data->timer = 32;
            ENTITY_START_PHASE(self, 1);
        case 1:
            self->rotation.heading += self->turnSpeed;
            if (--data->timer == 0) {
                ENTITY_START_PHASE(self, 2);
                NEXT_RANDOM2();
                PlaySoundAt((((g_randomSeed & 1) != 0) ? 0xfffffffb + (0x1aa) : (0x1aa)), &self->position.coordinates);
                return;
            }
            break;
        case 2:
            data->moveFlags = 0x89;
            self->animation = 15;
            self->acceleration.y = 24;
            self->velocity.y = -256;
            self->velocity.z = -320;
            self->airborne = 1;
            ENTITY_START_PHASE(self, 3);
        case 3:
            hitWall = Birdbot_FlyUntilWallHit(self, (int)self->rotation.heading);
            if (hitWall != 0) {
                self->velocity.z = -320;
                MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0,
                                      (int)self->velocity.y, -320);
                self->velocity.y = -256;
                self->airborne = 1;
            }
    }
}

/* 0x800EA7B8 */
void Birdbot_NinoRoof_Variant1_RunStep(Actor *self)
{
    int hit;
    hit = Birdbot_NinoRoof_TakeDamage(self);
    if (hit == 2) {
        ENTITY_START_STATE(self, 2);
        Birdbot_NinoRoof_DieAndSpawnPilot(self);
        return;
    }
    g_birdbotNinoRoofVariant1Steps[(uint8_t)self->step](self);
    Birdbot_NinoRoof_MoveWithCollision(self);
}

/* 0x800EB22C */
uint32_t Birdbot_NinoRoof_MoveWithCollision(Actor *self)
{
    uint16_t floorHeight;
    uint32_t mapTest;
    int floorY;
    uint32_t collision;
    BirdbotData *data = BIRDBOT_DATA(self);
    collision = 0;
    data->contact = 0;
    mapTest = TestEntityMapCollision((EntityBody *)self);
    if ((mapTest & 0x20000000) != 0) {
        data->contact |= 8;
    }
    if ((int)mapTest < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        self->mapCollision = collision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact = 1;
        }
        if ((data->moveFlags & 1) != 0) {
            floorY = ReflectAnglesOnCollision(&self->rotation, collision);
            if (floorY != 0) {
                data->contact |= 2;
            }
        }
    }
    floorY = GetEntityFloorHeight((EntityBody *)self);
    floorHeight = (uint16_t)floorY;
    data->floorHeightData.floorHeight = floorHeight;
    if ((signed char)self->airborne == 0) {
        if (32 < floorY - self->position.components.y.parts.units) {
            data->contact |= 4;
            return 1;
        }
        self->position.components.y.parts.units = floorHeight;
        return 0;
    }
    if (((data->moveFlags & 1) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = floorHeight;
        data->contact |= 2;
    }
    return 0;
}

/* 0x800EB68C */
void Birdbot_DefensePlatformC_InitKind(Actor *self)
{
    int variant;
    BirdbotData *data = BIRDBOT_DATA(self);
    EntityStats *stats;
    int attached;
    int life;
    attached = AttachEntityModelVariant(self, ((uint8_t *)&g_birdbotDefensePlatformCModels) + self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = g_birdbotDefensePlatformCAnimations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_birdbotDefensePlatformCCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    self->parts[2].display &= ~PART_HIDDEN;
    *(signed char *)&self->parts[6].display |= PART_HIDDEN;
    *(signed char *)&self->parts[7].display |= PART_HIDDEN;
    variant = self->variant;
    *(signed char *)&self->parts[8].display |= PART_HIDDEN;
    ENTITY_START_STATE(self, 1);
    if (variant == 5) {
        data->heldModelData.damage.damageTaken = 1;
        data->turnSteps = 16;
        data->hitReactionData.startDelay = (self->index - ACTOR_FIRST_INDEX) * 8;
    }
    Birdbot_ShowSecondBlinkPart(self, data);
    Birdbot_DefensePlatformC_RunVariant(self);
}

/* 0x800EF9E4 */
void Birdbot_FlyingShipDockScene_Init(Actor *self)
{
    int variant;
    BirdbotData *data = BIRDBOT_DATA(self);
    EntityStats *stats;
    int attached;
    int life;
    attached = AttachEntityModelVariant(self, g_birdbotFlyingShipDockSceneModels + self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = g_birdbotFlyingShipDockSceneAnimations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_birdbotFlyingShipDockSceneCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    self->parts[2].display &= ~PART_HIDDEN;
    *(signed char *)&self->parts[6].display |= PART_HIDDEN;
    *(signed char *)&self->parts[7].display |= PART_HIDDEN;
    *(signed char *)&self->parts[8].display |= PART_HIDDEN;
    Birdbot_ShowSecondBlinkPart(self, data);
    variant = self->variant;
    ENTITY_START_STATE(self, 1);
    if (variant == 5) {
        data->heldModelData.damage.damageTaken = 1;
        data->turnSteps = 16;
        data->hitReactionData.startDelay = (self->index - ACTOR_FIRST_INDEX) * 8;
    }
    Birdbot_FlyingShipDockScene_Run(self);
}

/* 0x800EE3B0 */
uint32_t Birdbot_MoveWithCollision(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint32_t collision;
    uint32_t mapTest;
    int floorHeight;
    BirdbotData *data = BIRDBOT_DATA(self);
    data->contact = 0;
    mapTest = TestEntityMapCollision((EntityBody *)self);
    if ((mapTest & 0x20000000) != 0) {
        data->contact |= 8;
    }
    if ((int)mapTest < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        self->mapCollision = collision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact = 1;
        }
        if ((data->moveFlags & 1) != 0) {
            floorHeight = ReflectAnglesOnCollision(&self->rotation, collision);
            if (floorHeight != 0) {
                data->contact |= 2;
            }
        }
    }
    if ((signed char)self->onEntity == 0) {
        floorHeight = GetEntityFloorHeight((EntityBody *)self);
        if ((signed char)self->airborne == 0) {
            if (32 < floorHeight - self->position.components.y.parts.units) {
                data->contact |= 4;
                return 1;
            }
            self->position.components.y.parts.units = (short)floorHeight;
            return 0;
        }
        if (((data->moveFlags & 1) == 0) && (self->position.components.y.parts.units > floorHeight)) {
            self->airborne = 0;
            self->position.components.y.parts.units = (short)floorHeight;
            data->contact |= 2;
        }
    }
    return 0;
}

/* 0x800ECAD8 */
void Birdbot_SetRandomWaitTimer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint8_t phase;
    int timer;
    BirdbotVariant3Data *data = BIRDBOT_VARIANT3_DATA(self);
    phase = self->phase;
    switch (phase) {
        case 0:
            data->status = 0x2c;
            self->phase++;
            data->timer = (rand() & 0xf) + 15;
            data->hitsLeft = 4;
            data->turnsLeft = 3;
        case 1:
            timer = data->timer - 1;
            data->timer = timer;
            timer = (uint8_t)timer;
            if (timer == 0) {
                self->phase++;
                data->timer = 5;
                PlaySoundAt(0x193, &self->position.coordinates);
            }
            break;
        case 2:
            timer = data->timer - 1;
            data->timer = timer;
            timer = (uint8_t)timer;
            if (timer == 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, -192);
            return;
    }
}

/* 0x800EA88C */
void Birdbot_RideBesideParent(Actor *self)
{
    int timer;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    BirdbotData *data = BIRDBOT_DATA(self);
    switch (self->phase) {
        case 0:
            data->moveFlags = 0xe0;
            self->animation = 2;
            self->velocity.y = 0;
            self->velocity.z = -80;
            self->airborne = 1;
            data->nextAction = 2;
            data->timer = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            PlaceNextToParentModel(self, (uint32_t)data->timer, self->moveHeading);
            data->timer += 20;
            if (224 <= (data->timer)) {
                data->moveFlags &= 0x17;
                self->airborne = 0;
                ENTITY_START_PHASE(self, 2);
                data->timer = 6;
            }
            break;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            timer = data->timer - 1;
            data->timer = timer;
            if ((uint8_t)timer != 0) {
                return;
            }
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800EE5CC */
uint32_t BirdbotPilot_CheckHit(Actor *self)
{
    BirdbotData *data;
    uint32_t hit;
    uint32_t part;
    uint32_t result;
    result = 0;
    data = BIRDBOT_DATA(self);
    hit = data->hitData.hit.flags;
    part = hit & HIT_DAMAGE;
    if ((data->moveFlags & BIRDBOT_INVULNERABLE) != 0) {
        return result;
    }
    data->floorHeightData.pilot.pilotHitReaction = 0;
    if (((part != 0) || ((hit & (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN)) != 0)) &&
        ((signed char)self->airborne == 0)) {
        result = 1;
        data->floorHeightData.pilot.pilotHitReaction = 1;
        if ((hit & 0x4000000) != 0) {
            data->floorHeightData.pilot.pilotHitReaction = 2;
        }
        if ((hit & HIT_HEAVY) != 0) {
            result = 2;
        }
    }
    return result;
}

/* 0x800EBEA8 */
void UpdateBirdbot_GlydesBaseB_Variant2(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint8_t onEntity;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    onEntity = self->onEntity;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = onEntity;
    g_birdbotGlydesBaseBStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        AddShadow((EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800ED334 */
void UpdateBirdbot_GlydesBaseA_Variant2(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    BirdbotData *data;
    self->previousAnimation = self->animation;
    data = BIRDBOT_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_birdbotGlydesBaseAStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (uint32_t)data->hitData.animation.startFrame);
            data->hitData.animation.startFrame = 0;
        }
        if (self->variant < 3) {
            AddShadow((EntityBody *)self, 48, 256, 0);
        }
    }
}

/* 0x800EBE30 */
void UpdateBirdbot_NinoRoofScene_Variant3(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    BirdbotData *data = BIRDBOT_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_birdbotNinoRoofSceneVariant3States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (uint32_t)data->partToggleData.sceneAnimationFrame);
            data->partToggleData.sceneAnimationFrame = 0;
        }
        if (self->variant != 3) {
            AddShadow((struct EntityBody *)self, 48, 256, 0);
        }
    }
}

void UpdateBirdbot_Stage1802_NinoRoofScene_Variant3(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    BirdbotData *data = BIRDBOT_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_stage1802BirdbotNinoRoofSceneVariant3States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (uint32_t)data->partToggleData.sceneAnimationFrame);
            data->partToggleData.sceneAnimationFrame = 0;
        }
        if (self->variant != 3) {
            AddShadow((struct EntityBody *)self, 48, 256, 0);
        }
    }
}

/* 0x800EB588 */
void UpdateBirdbot_NinoRoofScene_Variant2(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    BirdbotData *data;
    self->previousAnimation = self->animation;
    data = BIRDBOT_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_birdbotNinoRoofSceneVariant2States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->heldModelData.damage.damageTaken != 0) {
                StepPrimaryAnimation(self);
                return;
            }
            ProcessPrimaryAnimationFrame(self);
            return;
        }
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (uint32_t)data->turnSteps);
        data->turnSteps = 0;
    }
}

/* 0x800EBB60 */
void Birdbot_NinoRoofScene_Variant5(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    Model *trail;
    self->tint = 0x190c;
    self->rotation.pitch = -ANGLE_90;
    if ((data->floorHeightData.pilot.sceneTrailTicks & 7) == 0) {
        if ((int32_t)(0x15c200u << data->hitReactionData.sceneTrailPhase) < 0) {
            trail = CreateStageModel();
            if (trail != 0) {
                trail->flags = 1;
                trail->type = 3;
                trail->variant = 6;
                trail->spawnFlags |= 2;
                trail->position.components.x.value = self->position.components.x.value;
                trail->position.components.y.parts.units = self->position.components.y.parts.units - 32;
                trail->position.components.z.value = self->position.components.z.value;
                trail->spawn.settings.spawnSetting = 0;
                trail->spawn.settings.spawnSetting2 = 0;
                trail->spawn.values.spawnValue2 = 1;
            }
        }
        data->hitReactionData.sceneTrailPhase = (data->hitReactionData.sceneTrailPhase + 1) & 0x1f;
    }
    data->floorHeightData.pilot.sceneTrailTicks++;
}

/* 0x800EC5F4 */
void UpdateBirdbot_Variant3(Actor *self)
{
    BirdbotData *data;
    EntityStats *stats;
    short hitCenter[3];
    uint32_t noLockOn;
    uint32_t hitSource;
    uint32_t hitStrength;
    self->previousAnimation = self->animation;
    data = BIRDBOT_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_birdbotVariant3States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        data->hitData.hit.flags = 0;
        data->hitData.hit.x = self->previousPosition.x.parts.units;
        data->hitData.hit.z = self->previousPosition.z.parts.units;
        stats = g_entityStats[self->type];
        if ((data->nextAction & 4) == 0) {
            hitCenter[0] = self->position.components.x.parts.units;
            hitCenter[1] = self->position.components.y.parts.units - 64;
            hitCenter[2] = self->position.components.z.parts.units;
            noLockOn = ((data->nextAction & 8) != 0) << 19;
            hitSource = (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu);
            hitStrength = stats->hitStrength << 9 | HIT_RECORD_CONTACT_POINT;
            AddHitSphere(hitCenter, &data->hitData.hit, hitSource | hitStrength | 7, HIT_BODY);
        }
    }
}

/* 0x800E960C */
void Birdbot_FlankTarget(Actor *self)
{
    BirdbotData *data;
    EntityBody *linkedEntity;
    short *forwardSpeed;
    int moves;
    int r;
    int targetAngle;
    int targetDistance;
    int linkedCellZ;
    EntityPosition targetPosition;
    data = BIRDBOT_DATA(self);
    Birdbot_GetTargetPosition(self, &targetPosition);
    ReadOriginalStackForBirdbotTarget(self, &targetPosition, 72); /* original stack */
    linkedEntity = (EntityBody *)GetEntityFromLink(data->headingData.nearbyLink);
    if (self->phase == 0) {
        data->moveFlags = 0;
        data->timer = 90;
        ChooseRelativeMoveDirection(self, &data->headingData.nearbyLink);
        ENTITY_START_PHASE(self, 1);
    }
    moves = data->headingData.nearbyLink;
    if (moves & RELATIVE_MOVE_FLANK) {
        r = GetFlankHeading(self, linkedEntity, &data->headingData.nearbyLink, 256);
        TurnEntityToward((EntityBody *)self, r, 48);
    }
    if (moves & RELATIVE_MOVE_SPEED_UP) {
        forwardSpeed = &self->velocity.z;
        if (ApproachMagnitude(forwardSpeed, -16, 320) != 0) {
            *forwardSpeed = -320;
        }
    }
    if (moves & RELATIVE_MOVE_SLOW_DOWN) {
        forwardSpeed = &self->velocity.z;
        if (ApproachMagnitude(forwardSpeed, -16, 192) != 0) {
            *forwardSpeed = -192;
        }
    }
    if ((signed char)linkedEntity->flags == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    } else {
        r = linkedEntity->position.components.x.parts.units >> 8;
        linkedCellZ = linkedEntity->position.components.z.parts.units >> 8;
        if ((self->position.components.x.parts.units >> 8) != r ||
            (self->position.components.z.parts.units >> 8) != linkedCellZ) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (--data->timer == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    r = Birdbot_CheckTargetInRange(self, &targetPosition, &targetAngle, &targetDistance);
    if (data->timer < 75 && r != 0) {
        Birdbot_StartAttackForRange(self, r);
    }
    Birdbot_ReactToAreaSignal(self, data, targetDistance, targetAngle);
    if (data->contact & BIRDBOT_CONTACT_WALL) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        Birdbot_TurnAfterWallHit(self);
    }
}

/* 0x800EB814 */
void UpdateBirdbot_Variant0(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    EntityStats *stats;
    short hitCenter[3];

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = 0x190c;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_birdbotVariant0States[self->state](self);
    if ((data->contact & 8) != 0 &&
        GetDistance3D(&self->position.coordinates, &g_playerEntity.position.coordinates) > g_drawDistance * 4) {
        RemoveActor(self);
        return;
    }
    if (self->position.components.y.parts.units > g_drawDistance * 4) {
        RemoveActor(self);
        return;
    }
    if (IsOffScreenAndFar(&self->position.coordinates, 512) != 0) {
        if (--data->areaSignal == 0) {
            RemoveActor(self);
            return;
        }
    } else {
        data->areaSignal = 30;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        SetOriginalStackRootTransformCaller(0x1F8003A0, ORIGINAL_EVENT_SCENE_ADDRESS, 0); /* original stack */
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->turnSteps);
            data->turnSteps = 0;
        }
        data->hitData.hit.flags = 0;
        data->hitData.hit.x = self->previousPosition.x.parts.units;
        data->hitData.hit.z = self->previousPosition.z.parts.units;
        stats = g_entityStats[self->type];
        if ((data->moveFlags & BIRDBOT_KNOCKED_OVER) == 0) {
            hitCenter[0] = self->position.components.x.parts.units;
            hitCenter[1] = self->position.components.y.parts.units - 64;
            hitCenter[2] = self->position.components.z.parts.units;
            if ((data->moveFlags & BIRDBOT_HURTS_ON_TOUCH) == 0) {
                AddHitSphere(hitCenter, &data->hitData.hit,
                             ((uint32_t)self->index << 24) |
                                 ((((uint32_t)stats->hitStrength << 9) | 0xb84000) & 0x00ffffffu) | 7,
                             HIT_BODY);
            } else {
                AddHitSphere(hitCenter, &data->hitData.hit, (self->index << 24) | (HIT_RECORD_CONTACT_POINT | 0x20000c),
                             stats->stunDamage | (HIT_FROM_PLAYER | HIT_KNOCKDOWN));
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            WriteOriginalStackBeforeShadow(self, 48, 256, 0, 40); /* original stack */
            AddShadow((struct EntityBody *)self, 48, 256, 0);
        }
        QueueCollisionBody(self);
    }
}

/* 0x800EF8A8 */
void UpdateBirdbot_FlyingShipDockScene_Variant2(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    BirdbotData *data = BIRDBOT_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_birdbotFlyingShipDockSceneStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->heldModelData.damage.damageTaken != 0) {
                StepPrimaryAnimation(self);
            } else {
                ProcessPrimaryAnimationFrame(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->turnSteps);
            data->turnSteps = 0;
        }
        switch (self->variant) {
            case 2:
            case 3:
            case 4:
                AddShadow((EntityBody *)self, 48, 256, 0);
                break;
        }
    }
}

/* 0x800ED894 */
void Birdbot_GlydesBaseA_Variant4(Actor *self)
{
    BirdbotBobbingData *bob = BIRDBOT_BOBBING_DATA(self);
    int bobAngle;
    int height;
    Model *trail;
    if (g_eventScene.flags == 0) {
        RemoveActor(self);
        return;
    }
    switch (self->step) {
        case 0:
            self->step++;
            self->animation = 54;
            bob->height = self->position.components.y.parts.units;
            self->tint = 0x190c;
            self->subPhase = 30;
            break;
        case 1:
            if (--self->subPhase == 0) {
                self->step++;
                PlaySoundAt(0x191, &self->position.coordinates);
            }
        case 2:
            if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
                bob->height--;
                bobAngle = bob->angle;
                bob->angle += 128;
                height = bob->height;
                height += *(rcossin_tbl + (bobAngle & ANGLE_MASK) * 2 + 1) * 0x1e >> 12;
                self->position.components.y.parts.units = height;
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -160);
            }
            break;
    }
    bob->count++;
    if (((bob->count & 1) == 0) && (trail = CreateStageModel(), trail != 0)) {
        trail->flags = 1;
        trail->type = 3;
        trail->variant = 6;
        trail->spawnFlags |= 2;
        trail->position.components.x.parts.units = self->position.components.x.parts.units;
        trail->position.components.y.parts.units = self->position.components.y.parts.units;
        trail->position.components.z.parts.units = self->position.components.z.parts.units;
        trail->spawn.settings.spawnSetting = 0;
        trail->spawn.settings.spawnSetting2 = 0;
        trail->spawn.values.spawnValue2 = 4;
    }
}

/* 0x800EC8C8 */
void Birdbot_Variant3_Update(Actor *self)
{
    Actor *spawnedActor;
    int result;
    Model *model;
    EntityPosition goal = {0}; /* original stack */
    BirdbotVariant3Data *data = BIRDBOT_VARIANT3_DATA(self);

    result = Birdbot_Variant3_TakeDamage(self);
    switch (result) {
        case 1:
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            break;
        case 2:
            model = data->heldEntity;
            if (model != 0) {
                model->spawn.settings.spawnSetting = 1;
                model->rotation.heading = self->rotation.heading;
                model->velocity.y = -256;
                model->velocity.z = -256;
            }
            spawnedActor = CreateActor();
            if (spawnedActor != 0) {
                spawnedActor->flags = 1;
                spawnedActor->type = 0x2d;
                spawnedActor->subtype = 0;
                spawnedActor->variant = 1;
                spawnedActor->position = self->position;
                COPY_FACING(spawnedActor->rotation, self->rotation);
                spawnedActor->velocity.z = -320;
                spawnedActor->velocity.x = 0;
                spawnedActor->velocity.y = -320;
                spawnedActor->spawn.settings.spawnSetting = 0;
                if (self->variant != 0) {
                    spawnedActor->spawn.settings.spawnSetting = 3;
                }
            }
            if (self->variant != 0) {
                SetGameFlag(FLAG_GLYDES_BASE_CARD_KEY_2_DROPPED);
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x42;
                    model->subtype = 0;
                    model->variant = 0;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = -2048;
                    model->position.components.y.parts.units = self->position.components.y.parts.units;
                    model->position.components.z.parts.units = 3072;
                    model->spawn.settings.spawnSetting = 1;
                    goal.x.parts.units = -256;
                    goal.y.parts.units = self->position.components.y.parts.units;
                    goal.z.parts.units = 1280;
                    result = GetDistanceXZ(&goal, &self->position.coordinates);
                    result /= 3;
                    result *= 2;
                    model->velocity.z = -result;
                    model->rotation.heading = ANGLE_315;
                    model->velocity.x = 0;
                    model->velocity.y = -256;
                    model->rotation.pitch = 0;
                    model->rotation.roll = 0;
                }
            }
            ENTITY_START_STATE(self, 2);
            return;
    }
    g_birdbotVariant3Steps[self->step](self);
}

/* 0x800EC0E4 */
void Birdbot_GlydesBaseB_Run(Actor *self)
{
    ENTITY_HANDLER(self, g_birdbotGlydesBaseBVariants, variant)(self);
}

/* 0x800ED520 */
void Birdbot_GlydesBaseA_Run(Actor *self)
{
    ENTITY_HANDLER(self, g_birdbotGlydesBaseAVariants, variant)(self);
}

/* 0x800EB7DC */
void Birdbot_DefensePlatformC_RunVariant(Actor *self)
{
    ENTITY_HANDLER(self, g_birdbotDefensePlatformCVariants, variant)(self);
}

/* 0x800EB7F4 */
void Birdbot_NinoRoofScene_Variant2_Run(Actor *self)
{
    ENTITY_HANDLER(self, g_birdbotNinoRoofSceneVariant2RunVariants, variant)(self);
}

/* 0x80107458 */
uint8_t g_birdbotNinoRoofSceneVariant2Models[8] = { 0, 0, 1, 2, 3, 0, 0, 0 };

/* 0x80107460 */
uint8_t g_birdbotNinoRoofSceneVariant2Animations[8] = { 0, 0, 5, 2, 4, 2, 0, 0 };

/* 0x800EB698 */
void Birdbot_NinoRoofScene_Variant2_Init(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    if (AttachEntityModelVariant(self, g_birdbotNinoRoofSceneVariant2Models + self->variant) == 0) {
        RemoveActor(self);
        return;
    } else {
        int16_t life;
        self->flags |= ENTITY_VISIBLE;
        self->animation = g_birdbotNinoRoofSceneVariant2Animations[self->variant];
        self->previousAnimation = ANIMATION_NONE;
        life = 1;
        self->maxLife = life;
        self->life = life;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->collisionShape = &g_birdbotNinoRoofSceneVariant2CollisionShape;
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
        self->airborne = 0;
        self->onEntity = 0;
        ZeroWordRange(data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->parts[2].display &= ~PART_HIDDEN;
        *(signed char *)&self->parts[6].display |= PART_HIDDEN;
        *(signed char *)&self->parts[7].display |= PART_HIDDEN;
        *(signed char *)&self->parts[8].display |= PART_HIDDEN;
        switch (self->variant) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                Birdbot_ShowSecondBlinkPart(self, data);
                break;
            case 5:
                data->heldModelData.damage.damageTaken = 1;
                data->turnSteps = 16;
                data->hitReactionData.startDelay = (self->index - ACTOR_FIRST_INDEX) * 8;
                break;
        }
        Birdbot_NinoRoofScene_Variant2_Run(self);
    }
}

/* 0x800EC0F0 */
void Birdbot_NinoRoofScene_Variant3_Run(Actor *self)
{
    ENTITY_HANDLER(self, g_birdbotNinoRoofSceneVariant3RunVariants, variant)(self);
}

void Birdbot_Stage1802_NinoRoofScene_Variant3_Run(Actor *self)
{
    ENTITY_HANDLER(self, g_stage1802BirdbotNinoRoofSceneVariant3RunVariants, variant)(self);
}

/* 0x800EE014 */
void Birdbot_CalincaTundra_RunCarriedStep(Actor *self)
{
    ENTITY_HANDLER(self, g_birdbotCalincaTundraCarrySteps, step)(self);
}

/* 0x800E840C */
void Birdbot_RunVariant0State(Actor *self)
{
    ENTITY_HANDLER(self, g_birdbotCarrySteps, step)(self);
}

/* 0x800EADB0 */
void Birdbot_RunVariant1State(Actor *self)
{
    ENTITY_HANDLER(self, g_birdbotVariant1CarrySteps, step)(self);
}

/* 0x800EB57C */
void UpdateBirdbot_DefensePlatformC(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    BirdbotData *data;
    self->previousAnimation = self->animation;
    data = BIRDBOT_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_birdbotDefensePlatformCStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->heldModelData.damage.damageTaken != 0) {
                StepPrimaryAnimation(self);
                return;
            }
            ProcessPrimaryAnimationFrame(self);
            return;
        }
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->turnSteps);
        data->turnSteps = 0;
    }
}

/* 0x800ED718 */
void Birdbot_CalincaTundra_RunStep(Actor *self)
{
    uint32_t result;
    int startedFalling;
    BirdbotData *data = BIRDBOT_DATA(self);
    if (self->entityCollision != 0) {
        Birdbot_UpdateCollisionFlags(self);
    }
    if ((((signed char)self->wasOnEntity != 0) && ((signed char)self->onEntity == 0)) && ((data->moveFlags & 8) == 0)) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    result = BirdbotPilot_CheckHit(self);
    switch (result) {
        case 1:
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            break;
        case 2:
            self->velocity.y = -768;
            self->velocity.z = -128;
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
    g_birdbotCalincaTundraSteps[self->step](self);
    startedFalling = Birdbot_MoveWithCollision(self);
    if ((startedFalling != 0) && ((BIRDBOT_DATA(self)->moveFlags & 8) == 0)) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    result = TryPlayerLiftEntity(self, 0);
    if (result != 0) {
        ENTITY_START_STATE(self, 2);
        data->moveFlags |= BIRDBOT_KNOCKED_OVER;
        self->onEntity = 0;
    }
}

/* 0x800EB8C4 */
void Birdbot_NinoRoofScene_Variant2(Actor *self)
{
    EventScene *scene = &g_eventScene;

    g_birdbotNinoRoofSceneVariant2Cues[scene->cue](self, scene);
}

/* 0x800EB9D8 */
void Birdbot_NinoRoofScene_Variant3(Actor *self)
{
    EventScene *scene = &g_eventScene;

    g_birdbotNinoRoofSceneVariant3Cues[scene->cue](self, scene);
}

/* 0x800EBAC4 */
void Birdbot_NinoRoofScene_Variant4(Actor *self)
{
    EventScene *scene = &g_eventScene;

    g_birdbotNinoRoofSceneVariant4Cues[scene->cue](self, scene);
}

/* 0x800EFB34 */
void Birdbot_FlyingShipDockScene_Run(Actor *self)
{
    ENTITY_HANDLER(self, g_birdbotFlyingShipDockSceneVariants, variant)(self);
}

/* 0x800ED320 */
void UpdateBirdbot_CalincaTundra(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    EntityStats *stats;
    short hitCenter[3];

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = 0x190c;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_birdbotCalincaTundraStates[self->state](self);
    if ((data->contact & 8) != 0 &&
        GetDistance3D(&self->position.coordinates, &g_playerEntity.position.coordinates) > g_drawDistance * 4) {
        RemoveActor(self);
        return;
    }
    if (self->position.components.y.parts.units > g_drawDistance * 4) {
        RemoveActor(self);
        return;
    }
    if (IsOffScreenAndFar(&self->position.coordinates, 512) != 0) {
        if (--data->areaSignal == 0) {
            RemoveActor(self);
            return;
        }
    } else {
        data->areaSignal = 30;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->turnSteps);
            data->turnSteps = 0;
        }
        data->hitData.hit.flags = 0;
        data->hitData.hit.x = self->previousPosition.x.parts.units;
        data->hitData.hit.z = self->previousPosition.z.parts.units;
        stats = g_entityStats[self->type];
        if ((data->moveFlags & BIRDBOT_KNOCKED_OVER) == 0) {
            hitCenter[0] = self->position.components.x.parts.units;
            hitCenter[1] = self->position.components.y.parts.units - 64;
            hitCenter[2] = self->position.components.z.parts.units;
            if ((data->moveFlags & BIRDBOT_HURTS_ON_TOUCH) == 0) {
                AddHitSphere(hitCenter, &data->hitData.hit,
                             ((uint32_t)self->index << 24) |
                                 ((((uint32_t)stats->hitStrength << 9) | 0xb84000) & 0x00ffffffu) | 7,
                             HIT_BODY);
            } else {
                AddHitSphere(hitCenter, &data->hitData.hit, (self->index << 24) | (HIT_RECORD_CONTACT_POINT | 0x20000c),
                             stats->stunDamage | (HIT_FROM_PLAYER | HIT_KNOCKDOWN));
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((struct EntityBody *)self, 48, 256, 0);
        }
        QueueCollisionBody(self);
    }
}

/* 0x800E8CA8 */
void Birdbot_TrainScenes_RunAction(Actor *self, void *track, EventScene *scene)
{
    if ((scene->actorTimeData.actor.actorPart != 0xff) &&
        (g_birdbotTrainScenesActions[scene->actorTimeData.actor.actorCue] != 0)) {
        g_birdbotTrainScenesActions[scene->actorTimeData.actor.actorCue](self, track, scene);
    }
}

/* JP 0x800EBB7C; US 0x800EBA54 */
void Birdbot_TogglePartPair(Actor *self, BirdbotData *data)
{
    uint16_t *parts;
    parts = &g_birdbotBlinkParts[self->variant * 2];
    if ((data->heldModelData.damage.partSet & BIRDBOT_BLINK_SHOW_FIRST) != 0) {
        self->parts[*parts++].display &= ~PART_HIDDEN;
        self->parts[*parts].display |= PART_HIDDEN;
    } else {
        self->parts[*parts++].display |= PART_HIDDEN;
        self->parts[*parts].display &= ~PART_HIDDEN;
    }
    data->heldModelData.damage.partSet ^= BIRDBOT_BLINK_SHOW_FIRST;
}

/* 0x800EB200 */
void Birdbot_DieAndSpawnPilot(Actor *self)
{
    Actor *pilot;
    if (self->step == 0) {
        CountEnemyDefeat();
        pilot = CreateActor();
        if (pilot != 0) {
            pilot->flags = 1;
            pilot->type = 0x2d;
            pilot->subtype = 0;
            pilot->variant = BIRDBOT_DATA(self)->hitReactionData.reaction.pilotSetting | 0x80;
            pilot->spawn.settings.spawnSetting = 0;
            pilot->position = self->position;
            pilot->rotation.heading = self->rotation.heading;
            if (*(signed char *)&self->spawn.settings.spawnSetting4 != 0) {
                UntrackSpawn(self);
                TrackCountingSpawn(pilot, (short)(signed char)self->spawn.settings.spawnSetting4);
            }
        }
        RemoveActor(self);
        return;
    }
    RemoveActor(self);
}

/* 0x800EA720 */
void Birdbot_WaitUntilFreed(Actor *self)
{
    uint32_t random;
    BirdbotData *data = BIRDBOT_DATA(self);
    switch (self->phase) {
        case 0:
            data->moveFlags = 0x4d;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (*(signed char *)&self->spawn.settings.spawnSetting3 == 0) {
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            self->animation = 26;
            self->acceleration.y = 24;
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            random = g_randomSeed;
            self->velocity.z = -128;
            self->velocity.y = -384 - ((random & 3U) << 4);
            data->nextAction = 1;
            data->moveFlags = 9;
            self->airborne = 1;
            ENTITY_START_PHASE(self, 3);
        case 3:
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.z += 8;
            if (0 <= self->velocity.z) {
                self->velocity.z = 0;
            }
            self->velocity.y += 64;
            if (512 <= self->velocity.y) {
                self->velocity.z = 0;
                self->velocity.y = 512;
                self->animation = 14;
                self->step = 11;
                ENTITY_START_PHASE(self, 2);
            }
    }
}

/* 0x800EB8D4 */
void Birdbot_DefensePlatformC_TakeHitOnCues(Actor *self)
{
    EventScene *scene = &g_eventScene;
    BirdbotData *data;
    data = BIRDBOT_DATA(self);
    BirdbotPilot_BlinkPartsDuringCue(self, data, 408, 440);
    BirdbotPilot_BlinkPartsDuringCue(self, data, 460, 495);
    switch (scene->cueTime) {
        case 215:
            BIRDBOT_DATA(self)->heldModelData.damage.damageTaken = 1;
            self->animation = 4;
            self->previousAnimation = ANIMATION_NONE;
            break;
        case 408:
            self->animation = 5;
            break;
        case 440:
        case 495:
            Birdbot_ShowSecondBlinkPart(self, BIRDBOT_DATA(self));
            break;
        case 514:
            self->animation = 8;
            Birdbot_ShowFirstBlinkPart(self, data);
            break;
    }
}

/* 0x800EA9AC */
int PlaceNextToParentModel(Actor *self, unsigned int reach, int angle)
{
    Model *parent;
    ResidualVector shift;
    parent = &g_models[(signed char)self->spawn.settings.spawnSetting3 - MODEL_FIRST_INDEX];
    if (!(parent->flags & ENTITY_ACTIVE)) {
        return 0;
    }
    if (parent->type != 0x21) {
        return 0;
    }
    if (!(parent->spawnFlags & SPAWN_STAGE_TYPE)) {
        return 0;
    }
    if (reach > 224) {
        reach = 224;
    }
    shift = MakeHeadingVectorXZ(parent->rotation.heading, 576);
    self->position.components.x.parts.units = parent->position.components.x.parts.units + shift.x;
    self->position.components.y.parts.units = parent->position.components.y.parts.units + shift.y;
    self->position.components.z.parts.units = parent->position.components.z.parts.units + shift.z;
    shift = MakeHeadingVectorXZ((short)(parent->rotation.heading + angle), reach);
    self->position.components.x.parts.units += shift.x;
    self->position.components.y.parts.units += (int)reach / 7 + 224;
    self->position.components.z.parts.units += shift.z;
    self->rotation.heading = parent->rotation.heading + angle;
    return 1;
}

/* Each overlay supplies its own part-visibility toggle. */
/* 0x800EDA50 */
void BirdbotPilot_BlinkPartsDuringCue(Actor *self, BirdbotData *data, int startTime, int endTime)
{
    if (g_eventSceneCueTime >= startTime && g_eventSceneCueTime <= endTime &&
        (g_eventSceneCueTime - startTime) % 3 == 0) {
        Birdbot_TogglePartPair(self, data);
    }
}

void BirdbotPilot_GlydesBaseA_BlinkPartsDuringCue(Actor *self, BirdbotData *data, int startTime, int endTime)
{
    if (g_eventSceneCueTime >= startTime && g_eventSceneCueTime <= endTime &&
        (g_eventSceneCueTime - startTime) % 3 == 0) {
        BirdbotPilot_TogglePartPair(self, data);
    }
}

/* 0x800ED294 */
int Birdbot_Variant3_TakeDamage(Actor *self)
{
    int result = 0;
    BirdbotVariant3Data *data = BIRDBOT_VARIANT3_DATA(self);
    uint32_t hit = data->hit;
    int damage = hit & HIT_DAMAGE;
    if ((data->status & BIRDBOT_VARIANT3_IGNORES_HITS) != 0) {
        return 0;
    }
    if (damage != 0 || (hit & (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN)) != 0) {
        if (--data->hitsLeft == 0 || (hit & 0x4400000) != 0) {
            result = 1;
        }
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -damage) != 0) {
            result = 2;
            CountEnemyDefeat();
        }
    }
    return result;
}

/* 0x800EB50C */
int Birdbot_TakeDamage(Actor *self)
{
    int result = 0;
    uint32_t hit = BIRDBOT_DATA(self)->hitData.hit.flags;
    int damage = hit & HIT_DAMAGE;
    BirdbotData *data = BIRDBOT_DATA(self);
    if ((data->moveFlags & BIRDBOT_INVULNERABLE) != 0) {
        return 0;
    }
    data->hitReactionData.reaction.hitReaction = 0;
    if (damage != 0 || (hit & HIT_WATER) != 0) {
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if ((signed char)self->airborne == 0) {
            if (data->heldModelData.damage.damageTaken + (uint32_t)damage >= 56) {
                result = 1;
                data->heldModelData.damage.damageTaken = 0;
                data->hitReactionData.reaction.hitReaction = 1;
            } else {
                data->heldModelData.damage.damageTaken += damage;
            }
            if ((hit & 0x2082000) != 0) {
                result = 1;
                data->hitReactionData.reaction.hitReaction = 1;
            }
            if ((hit & 0x4400000) != 0) {
                result = 1;
                data->hitReactionData.reaction.hitReaction = 2;
            }
            if (result != 0 && ((*(signed char *)&self->spawn.settings.spawnSetting) & 0xf) >= 2 &&
                data->heldModelData.damage.partSet == 0) {
                data->heldModelData.damage.partSet = 0xf0;
            }
        }
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -damage) != 0) {
            result = 2;
        }
    }
    return result;
}

/* 0x800EB640 */
void Birdbot_Variant1_Carried(Actor *self)
{
    int release;
    LongVector velocity;
    EntityBody *player = &g_playerEntity;
    BirdbotData *data = BIRDBOT_DATA(self);
    if (self->phase == 0) {
        if (data->nextAction < 2) {
            self->animation = 22;
        } else {
            self->animation = 21;
            data->nextAction = 2;
        }
        NEXT_RANDOM2();
        data->timer = g_birdbotVariant1CryDelays[(g_randomSeed & 0xf) * 4];
        ENTITY_START_PHASE(self, 1);
    }
    if (--data->timer == 0) {
        PlaySoundAt(SOUND_BIRDBOT_CRY, 0);
        NEXT_RANDOM2();
        data->timer = g_birdbotVariant1CryDelays[(g_randomSeed & 0xf) * 4];
    }
    PlaceLiftedEntity((EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&velocity, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = (short)velocity.y;
            self->velocity.z = (short)velocity.z;
            data->moveFlags = 0x11;
            PlaySoundAt(0x196, &self->position.coordinates);
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->moveFlags = 1;
            PlaySoundAt(0x192, &self->position.coordinates);
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        BirdbotPilot_FallAfterThrow(self);
    }
}

/* 0x800EA3D4 */
void UpdateBirdbot_NinoRoof_Variant1(Actor *self)
{
    BirdbotData *data;
    EntityStats *stats;
    int moveFlags;
    uint32_t lockOnFlag;
    short hitCenter[3];
    self->previousAnimation = self->animation;
    data = BIRDBOT_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    if (self->life >= 0) {
        self->tint = ENTITY_TINT_NORMAL;
    } else {
        self->tint = 0x190c;
    }
    g_birdbotNinoRoofVariant1States[self->state](self);
    self->wasOnEntity = self->onEntity;
    lockOnFlag = 0;
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        moveFlags = data->moveFlags;
        if ((g_frameCounter & 1) != 0 && data->hitReactionData.reaction.pilotSetting != 0) {
            data->hitReactionData.reaction.pilotSetting--;
        }
        if ((moveFlags & BIRDBOT_STAYS_OFF_SCREEN) == 0) {
            if (IsOffScreenAndFar(&self->position.coordinates, 512) != 0 ||
                self->position.components.y.parts.units > -1536) {
                RemoveActor(self);
                return;
            }
        }
        stats = &g_entityStats[self->type][2];
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->turnSteps);
            data->turnSteps = 0;
        }
        data->hitData.hit.flags = 0;
        data->hitData.hit.x = self->previousPosition.x.parts.units;
        data->hitData.hit.z = self->previousPosition.z.parts.units;
        if ((moveFlags & BIRDBOT_KNOCKED_OVER) == 0) {
            if (moveFlags & BIRDBOT_NO_LOCK_ON) {
                lockOnFlag = HIT_NO_LOCK_ON;
            }
            hitCenter[0] = self->position.components.x.parts.units;
            hitCenter[1] = self->position.components.y.parts.units - 64;
            hitCenter[2] = self->position.components.z.parts.units;
            if ((moveFlags & BIRDBOT_HURTS_ON_TOUCH) == 0) {
                uint32_t hitFlags = lockOnFlag | HIT_CLASS_ENEMY;
                uint32_t hitSource = ((uint32_t)self->index << 24) | hitFlags;
                uint32_t hitStrength = stats->hitStrength << 9 | HIT_RECORD_CONTACT_POINT;
                AddHitSphere(hitCenter, &data->hitData.hit, hitSource | hitStrength | 0xc,
                             stats->contactDamage | HIT_BODY);
            } else {
                AddHitSphere(hitCenter, &data->hitData.hit, self->index << 24 | (HIT_RECORD_CONTACT_POINT | 0x20000c),
                             stats->stunDamage | (HIT_KNOCKDOWN | HIT_FROM_PLAYER));
            }
        }
        AddShadow((EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800E95C8 */
void Birdbot_GetTargetPosition(Actor *self, EntityPosition *target)
{
    target->x.value = 0; /* original stack */
    target->z.value = 0; /* original stack */
    if (BIRDBOT_DATA(self)->heldModelData.damage.partSet == 0) {
        target->x.parts.units = self->headPitchData.targetX;
        target->z.parts.units = self->headTurnData.targetZ;
        return;
    }
    target->x.parts.units = g_player.position.coordinates.x.parts.units;
    target->z.parts.units = g_player.position.coordinates.z.parts.units;
}

/* 0x800EFB98 */
void Birdbot_FlyingShipDockScene_SwapPartsOnCue(Actor *self)
{
    EventScene *scene = &g_eventScene;
    struct BirdbotData *data = BIRDBOT_DATA(self);
    BirdbotPilot_BlinkPartsDuringCue(self, data, 15, 60);
    if (scene->cueTime == 61) {
        Birdbot_ShowSecondBlinkPart(self, data);
    }
}

/* 0x800EB100 */
void Birdbot_NinoRoof_DieAndSpawnPilot(Actor *self)
{
    enum { ACTOR_INDEX_OFFSET = 2 };
    Actor *pilot;
    uint32_t random;
    if (self->step == 0) {
        CountEnemyDefeat();
        pilot = CreateActor();
        if (pilot != 0) {
            pilot->flags = 1;
            pilot->type = 0x2d;
            pilot->subtype = 0;
            pilot->variant = 0;
            pilot->spawn.settings.spawnSetting = 0;
            random = g_randomSeed;
            pilot->position.coordinates = self->position.coordinates;
            random = g_randomSeed = ((random << 1) + (random >> 31) + 1) ^ RANDOM_SEED_XOR;
            pilot->rotation.heading = (random & 0xf) << 8;
            if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
                UntrackSpawn(self);
                TrackCountingSpawn(pilot, (signed char)self->spawn.settings.spawnSetting4);
            }
            if (((BIRDBOT_DATA(self)->moveFlags & 2) != 0) && (BIRDBOT_DATA(self)->heldModelData.heldModel != 0)) {
                BIRDBOT_DATA(self)->heldModelData.heldModel->spawn.settings.spawnSetting = 2;
            }
        }
        /* If allocation fails, this reads the index byte from page zero. */
        if ((uint8_t)self->index >= *(uint8_t *)((uintptr_t)pilot + ACTOR_INDEX_OFFSET)) {
            self->step = 1;
            return;
        }
    }
    RemoveActor(self);
}

/* 0x800EBF40 */
void Birdbot_NinoRoofScene_Variant3_Init(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    EntityStats *stats;
    int16_t *turns;
    int life;
    int attached;
    attached = AttachEntityModelVariant(self, g_birdbotNinoRoofSceneVariant3Models + self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = g_birdbotNinoRoofSceneVariant3Animations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_birdbotNinoRoofSceneVariant3CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    switch (self->variant) {
        case 0:
        case 3:
            self->parts[2].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[8].display |= PART_HIDDEN;
            break;
        case 1:
        case 2:
            *(signed char *)&self->parts[2].display |= PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[8].display |= PART_HIDDEN;
            break;
    }
    ENTITY_START_STATE(self, 1);
    if (self->variant == 0) {
        turns = g_birdbotNinoRoofSceneTurnLists[(signed char)self->spawn.settings.spawnSetting];
        data->hitData.route.nextTurn = turns;
        data->hitData.route.turns = turns;
    }
    Birdbot_NinoRoofScene_Variant3_Run(self);
}

void Birdbot_Stage1802_NinoRoofScene_Variant3_Init(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    EntityStats *stats;
    int16_t *turns;
    int life;
    int attached;
    attached = AttachEntityModelVariant(self, g_birdbotNinoRoofSceneVariant3Models + self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = g_birdbotNinoRoofSceneVariant3Animations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_birdbotNinoRoofSceneVariant3CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    switch (self->variant) {
        case 0:
        case 3:
            self->parts[2].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[8].display |= PART_HIDDEN;
            break;
        case 1:
        case 2:
            *(signed char *)&self->parts[2].display |= PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[8].display |= PART_HIDDEN;
            break;
    }
    ENTITY_START_STATE(self, 1);
    if (self->variant == 0) {
        turns = g_birdbotNinoRoofSceneTurnLists[(signed char)self->spawn.settings.spawnSetting];
        data->hitData.route.nextTurn = turns;
        data->hitData.route.turns = turns;
    }
    Birdbot_Stage1802_NinoRoofScene_Variant3_Run(self);
}

/* 0x800AFCF4 */
void Birdbot_AttachModel(Actor *self)
{
    if (AttachEntityModelVariant(self, &self->variant)) {
        if (*(signed char *)&self->spawn.settings.spawnSetting)
            self->flags &= 0xF7;
        self->scale.x = 2048;
        self->scale.y = 2048;
        self->scale.z = 2048;
        SetPrimaryAnimationFrameAndUpdate(self, 1, 0);
        ENTITY_START_STATE(self, 1);
    }
}

/* 0x800EE520 */
uint32_t Birdbot_UpdateCollisionFlags(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    BirdbotData *data = BIRDBOT_DATA(self);
    uint32_t collision;
    int bounced;
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & COLLISION_WALL) != 0) {
            data->contact |= 0x21;
        }
        if ((data->moveFlags & 1) != 0) {
            bounced = ReflectAnglesOnCollision(&self->rotation, collision);
            if (bounced != 0) {
                data->contact |= BIRDBOT_CONTACT_BOUNCE;
            }
        }
    }
    if ((signed char)self->onEntity != 0) {
        data->contact |= BIRDBOT_CONTACT_BUMPED;
    }
    return 0;
}

/* 0x800AFD68 */
void Birdbot_Animate(Actor *self)
{
    StepPrimaryAnimation(self);
}

/* 0x800EFB88 */
void Birdbot_DoNothing(void *unused)
{
}

/* 0x800EFB90 */
void Birdbot_DoNothing2(Actor *self)
{
}

/* 0x800EFBFC */
void Birdbot_DoNothing3(Actor *self)
{
}

/* 0x800EFC04 */
void Birdbot_DoNothing4(Actor *self)
{
}

/* 0x800F150C */
void Birdbot_Setup(Actor *self)
{
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->collisionShape = &g_birdbotCollisionShape;
    self->extraCollisionShapes = 0;
    ZeroWordRange(&self->data.words[0], &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
}

/* 0x800F1494 */
void UpdateBirdbot(Actor *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (self->state == 0)
        Birdbot_Setup(self);
    else
        Birdbot_Animate(self);
}

/* 0x800EA014 */
void Birdbot_Variant1_DashAtPlayer(Actor *self)
{
    uint8_t phase;
    uint32_t heading;
    int angleDifference;
    ShortVector position;

    BirdbotDashData *data = (BirdbotDashData *)&self->data;
    phase = self->phase;
    switch (phase) {
        case 0:
            data->moveFlags = 0x20;
            self->velocity.z = 384;
            self->acceleration.z = -48;
            if (data->hitReaction == 2) {
                self->velocity.z = 640;
                PlaySoundAt(0x192, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_BIRDBOT_DASH, &self->position.coordinates);
            }
            position.x = self->position.components.x.parts.units;
            position.y = self->position.components.y.parts.units;
            position.z = self->position.components.z.parts.units;
            heading = GetHeadingToShort(data->hitPoint, &position.x);
            angleDifference = ShortestAngleDelta12((int)self->rotation.heading, (int)heading);
            if (angleDifference + 1024U < ANGLE_180) {
                self->animation = 24;
                data->timer = 8;
            } else {
                self->animation = 23;
                data->timer = 9;
                self->velocity.z = -self->velocity.z;
                self->acceleration.z = -self->acceleration.z;
            }
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (--data->timer == 0 || (short)(self->velocity.z ^ self->acceleration.z) >= 0) {
                ENTITY_START_PHASE(self, 2);
                data->moveFlags &= ~BIRDBOT_INVULNERABLE;
            }
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

extern ActorFunc g_birdbotDemoStates[];

/* 0x800AFCB8 */
void UpdateBirdbot_Demo(Actor *self)
{
    g_birdbotDemoStates[self->state](self);
}

/* 0x800ED1D4 */
void Birdbot_Variant3_HoldLinkedEntity(Actor *self)
{
    Model *held;
    struct {
        PaddedShortVector partPoint, grip1, grip2;
    } work;

    held = BIRDBOT_VARIANT3_DATA(self)->heldEntity;
    if (held != 0) {
        held->rotation.heading = self->rotation.heading;
        work.partPoint.x = 0;
        work.partPoint.y = 10;
        work.partPoint.z = 0;
        TransformPointByModelPart(self, 2, &work.partPoint, &work.grip1);
        work.partPoint.x = -10;
        TransformPointByModelPart(self, 3, &work.partPoint, &work.grip2);
        held->position.components.x.parts.units = (short)((work.grip1.x + work.grip2.x) >> 1);
        held->position.components.y.parts.units = (short)((work.grip1.y + work.grip2.y) >> 1);
        held->position.components.z.parts.units = (short)((work.grip1.z + work.grip2.z) >> 1);
    }
}

/* 0x800ECBEC */
void Birdbot_Variant3_CreateAndHoldModel(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Model *heldModel;
    uint32_t heading;
    EntityPosition *position;
    int distance;
    int limit;
    BirdbotVariant3Data *data = BIRDBOT_VARIANT3_DATA(self);

    switch (self->phase) {
        case 0:
            if (self->variant == 0 && g_glydesBaseEnemiesLeft <= 2) {
                self->step = 3;
                Birdbot_Variant3_TurnAround(self);
                return;
            }
            data->status = 0;
            self->animation = 28;
            heldModel = CreateStageModel();
            if (heldModel != 0) {
                ENTITY_START_PHASE(self, 1);
                data->heldEntity = heldModel;
                heldModel->flags = 1;
                heldModel->type = 0x22;
                heldModel->subtype = 0;
                heldModel->variant = 1;
                heldModel->spawnFlags |= 2;
                Birdbot_Variant3_HoldLinkedEntity(self);
                position = &self->position.components;
                PlaySoundAt(SOUND_GLYDE_BOMB_APPEAR, position);
                if (rand() & 1) {
                    PlaySoundAt(0x1a4, position);
                } else {
                    PlaySoundAt(0x1a9, position);
                }
                return;
            }
            goto releaseCarried;
        case 1:
            Birdbot_Variant3_HoldLinkedEntity(self);
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 2);
                self->animation = 29;
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                distance = ShortestAngleDelta12(data->homeHeading, heading);
                if (distance < 0) {
                    if (distance < -256) {
                        heading += -256 - distance;
                    }
                } else if (distance > 256) {
                    heading += 256 - distance;
                }
                data->goal = heading;
                if (self->variant == 0) {
                    data->timer = (rand() & 0x1f) + 30;
                } else {
                    data->timer = (rand() & 3) + 4;
                }
            }
            break;
        case 2:
            Birdbot_Variant3_HoldLinkedEntity(self);
            limit = 64;
            if (self->variant == 0) {
                limit = 32;
            }
            if (TurnEntityToward((EntityBody *)self, data->goal, limit) == 0 && --data->timer == 0) {
                limit = 3072;
                if (self->variant == 0) {
                    limit = 2560;
                }
                distance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
                if (distance > limit) {
                    ENTITY_START_PHASE(self, 2);
                    data->timer = 1;
                } else {
                    ENTITY_START_PHASE(self, 3);
                    self->animation = 33;
                    data->timer = 18;
                    data->goal = distance;
                    data->status |= 2;
                }
            }
            break;
        case 3:
            if (self->subPhase == 0) {
                Birdbot_Variant3_HoldLinkedEntity(self);
                if (--data->timer == 0) {
                    self->subPhase = 1;
                    heldModel = data->heldEntity;
                    if (heldModel != 0) {
                        heldModel->spawn.settings.spawnSetting = 1;
                        heldModel->rotation.heading = self->rotation.heading;
                        heldModel->velocity.y = 0;
                        heldModel->velocity.z = -(data->goal / 30 << 4);
                    }
                releaseCarried:
                    data->heldEntity = 0;
                    return;
                }
            } else if ((signed char)self->animationStatus < 0) {
                if (self->variant != 0 && --data->turnsLeft > 0) {
                    self->step = 3;
                } else {
                    self->step = 1;
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800ECF80 */
void Birdbot_Variant3_RemoveHeldModel(Actor *self)
{
    Model *held;
    BirdbotVariant3Data *data = BIRDBOT_VARIANT3_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            self->animation = 24;
            held = data->heldEntity;
            if (held != 0) {
                if ((data->status & 2) != 0) {
                    held->spawn.settings.spawnSetting = 1;
                    held->rotation.heading = self->rotation.heading;
                    held->velocity.y = -256;
                    held->velocity.z = -256;
                } else {
                    RemoveModel(held);
                }
                data->heldEntity = 0;
            }
            data->status = 0x20;
            PlaySoundAt(SOUND_BIRDBOT_DASH, &self->position.coordinates);
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                if (self->variant != 0) {
                    self->step = 3;
                } else {
                    self->step = 1;
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800ED070 */
void Birdbot_Variant3_TurnAround(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint16_t *spotValues;
    BirdbotVariant3Data *data = BIRDBOT_VARIANT3_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x28;
            self->phase++;
            self->rotation.heading ^= 0x800;
            self->animation = 28;
            data->timer = 5;
            break;
        case 1:
            break;
        default:
            return;
    }
    if (--data->timer == 0) {
        if (self->variant == 0) {
            ENTITY_START_STATE(self, 2);
            return;
        }
        self->step = 0;
        ENTITY_RESET_PHASE(self);
        spotValues = &g_birdbotVariant3ReturnSpots[rand() % 6].x;
        self->position.components.x.parts.units = *spotValues++;
        self->position.components.z.parts.units = *spotValues++;
        self->rotation.heading = *spotValues;
        MoveEntityLocal((EntityBody *)self, 0, 0, 2240);
        return;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, -192);
}
