#include "blitzkrieg_target.h"
#include "blitzkrieg_calls.h"
#include "angles.h"
#include "blitzkrieg.h"
#include "blitzkrieg_states.h"
#include "blitzkrieg_scene_steps.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "machines_small.h"
#include "mammoo.h"
#include "menu_data.h"
#include "model_animation.h"
#include "model_state_views.h"
#include "player.h"
#include "player_record.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "render_data.h"
#include "rush_mammoo_update.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "servbot_mole.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"
#include "collision_shape.h"
#include "scene_entity_functions.h"
#include "character_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800F4738 */
void Blitzkrieg_SpawnMessageTrigger(uint16_t spawnValue)
{
    SmallEntity *spawned;
    spawned = CreateSmallEntity();
    if (spawned != 0) {
        spawned->subtype = 0;
        spawned->variant = 0;
        spawned->statsRow = 0;
        spawned->flags = 1;
        spawned->type = 0x1b;
        spawned->spawn.values.spawnValue = spawnValue;
        spawned->spawn.settings.spawnSetting3 = 0xc;
        spawned->extra.gameFlag = -1;
    }
}

/* 0x800F4794 */
void UpdateBlitzkrieg_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    BlitzkriegActorData *data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data = BLITZKRIEG_ACTOR_DATA(self);
    g_blitzkriegVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->holdAnimationFrame != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((struct EntityBody *)self, 64, 352, 0);
        }
    }
}

/* 0x800F09C4 */
void Blitzkrieg_Stagger(Actor *self)
{
    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_BLITZKRIEG_STAGGER, &self->position.coordinates);
            self->animation = 7;
            g_blitzkriegData->statusData.status |= BLITZKRIEG_CANNOT_STAGGER;
            self->phase++;
            break;
        case 1:
            if ((((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0))) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F48C0 */
void Blitzkrieg_Variant1_Init(Actor *self)
{
    BlitzkriegActorData *work = BLITZKRIEG_ACTOR_DATA(self);
    uint16_t floorHeight;
    int attached;
    Model *statue;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->collisionShape = &g_blitzkriegVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    work->holdAnimationFrame = 1;
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight;
    statue = CreateStageModel();
    if (statue != 0) {
        statue->flags = 1;
        statue->type = 0x50;
        statue->subtype = 0;
        statue->variant = 0;
        statue->statsRow = 0;
        statue->spawnFlags |= 2;
        statue->spawn.owner = (EntityBody *)self;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800F2DA8 */
void Blitzkrieg_StepSharedLevel(Actor *self)
{
    if (g_blitzkriegData->cloaking != 0) {
        g_blitzkriegData->cloakLevel += 32;
        if (g_blitzkriegData->cloakLevel >= 240) {
            self->flags &= ~ENTITY_VISIBLE;
            g_blitzkriegData->cloakLevel = 240;
        }
    } else {
        self->flags |= ENTITY_VISIBLE;
        g_blitzkriegData->cloakLevel -= 32;
        if (g_blitzkriegData->cloakLevel <= 0) {
            g_blitzkriegData->cloakLevel = 0;
        }
    }
}

/* 0x800EFDA0 */
void Blitzkrieg_WaitThenTurn(Actor *self)
{
    int playerNear;
    switch (self->phase) {
        case 0:
            self->animation = 0;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT;
            self->phase++;
        case 1:
            g_blitzkriegData->extra.timer--;
            if (g_blitzkriegData->extra.timer == 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if ((((g_blitzkriegData->statusData.status & BLITZKRIEG_HIT) != 0) ||
         (playerNear = Blitzkrieg_IsPlayerNearOrOffFloor(self), playerNear != 0)) &&
        (g_blitzkriegData->statusData.status = g_blitzkriegData->statusData.status & ~BLITZKRIEG_HIT,
         (g_blitzkriegData->statusData.status & 4) != 0)) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF700 */
void UpdateBlitzkrieg(Actor *self)
{
    g_blitzkriegData = BLITZKRIEG_ACTOR_DATA(self)->shared;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    if ((self->spawn.settings.spawnSetting4 & 1) != 0) {
        AdjustReputation(-4500);
        g_blitzkriegData->statusData.status &= ~4u;
        if ((self->spawn.settings.spawnSetting3 & 2) == 0) {
            g_blitzkriegData->tauntTimer = 300;
            self->spawn.settings.spawnSetting4 = 0;
            ENTITY_START_STATE(self, 2);
        }
    } else {
        if ((self->spawn.settings.spawnSetting4 & 4) != 0) {
            self->spawn.settings.spawnSetting4 = 0;
            Blitzkrieg_SpawnMessageTrigger(0x66);
        }
    }
    UpdateOffscreenFlag(self, 0);
    g_blitzkriegStates[self->state](self);
}

/* 0x800F341C */
void Blitzkrieg_ChooseStateFromPlayer(Actor *self)
{
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_PLAYER_OFF_FLOOR) != 0) {
        if (GetEntityFloorHeight((EntityBody *)&g_player) == -256) {
            g_blitzkriegData->playerArea = 4;
            g_blitzkriegData->motionKind = 2;
            self->animation = 15;
            self->step = 12;
            ENTITY_RESET_PHASE(self);
            return;
        }
        g_blitzkriegData->playerArea = Blitzkrieg_FindPlayerArea();
        if (g_blitzkriegData->playerArea < 4) {
            g_workPoint.parts.x = self->position.components.x.parts.units;
            g_workPoint.parts.y = 0;
            g_workPoint.parts.z = self->position.components.z.parts.units;
            if (GetDistanceXZShort(&g_workPoint.parts.x,
                                   &((short *)(void *)g_blitzkriegAreaCenters)[g_blitzkriegData->playerArea * 4]) <=
                1536)
                g_blitzkriegData->statusData.status |= BLITZKRIEG_NEAR_PLAYER_AREA_CENTER;
            else
                g_blitzkriegData->statusData.status &= ~BLITZKRIEG_NEAR_PLAYER_AREA_CENTER;
            g_blitzkriegData->motionKind = 2;
            self->animation = 15;
            self->step = 4;
            ENTITY_RESET_PHASE(self);
            return;
        }
        self->animation = 15;
        self->step = 12;
        ENTITY_RESET_PHASE(self);
        g_blitzkriegData->motionKind = 2;
    } else {
        g_blitzkriegData->motionKind = 2;
        self->animation = 15;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F4094 */
int Blitzkrieg_IsPlayerNearOrOffFloor(void *self)
{
    int playerFloorHeight;
    if (g_blitzkriegData->playerDistance < 512) {
        return 1;
    }
    playerFloorHeight = GetEntityFloorHeight((EntityBody *)&g_player);
    return (uint32_t)(playerFloorHeight == -256);
}

/* 0x800F4230 */
void Blitzkrieg_ClampSpeed(Actor *self)
{
    if (self->velocity.z < self->headPitchData.speedLimit) {
        self->velocity.z -= self->headPitchData.speedLimit;
        if (self->velocity.z > self->headPitchData.speedLimit) {
            self->velocity.z = self->headPitchData.speedLimit;
            return;
        }
    } else if (self->velocity.z > self->headPitchData.speedLimit) {
        self->velocity.z += self->headPitchData.speedLimit;
        if (self->velocity.z < self->headPitchData.speedLimit) {
            self->velocity.z = self->headPitchData.speedLimit;
        }
    }
}

/* 0x800EFD70 */
void Blitzkrieg_MarkDefeated(Actor *self)
{
    SetGameFlag(FLAG_BLITZKRIEG_DEFEATED);
    RemoveActor(self);
}

/* 0x800F4A00 */
void Blitzkrieg_Variant1_TurnAroundOnCue5(Actor *self, EventScene *scene)
{
    if (scene->cue == 5) {
        self->rotation.heading += ANGLE_180;
        MoveEntityLocal((struct EntityBody *)self, 0, 0, -10240);
        BLITZKRIEG_ACTOR_DATA(self)->holdAnimationFrame = 0;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F4640 */
int Blitzkrieg_MoveTowardTargetPoint(Actor *self)
{
    short position[2];
    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.z.parts.units;
    TurnEntityToward((struct EntityBody *)self, (unsigned)GetAngleTo2D(&g_blitzkriegData->targetX, position),
                     self->turnSpeed);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    return Blitzkrieg_SnapToTargetPoint(self);
}

/* 0x800F4A58 */
void Blitzkrieg_Variant1_FreezeAnimationOnCue6(Actor *self, EventScene *scene)
{
    if (scene->cue == 6) {
        BLITZKRIEG_ACTOR_DATA(self)->holdAnimationFrame = 1;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F4A80 */
void Blitzkrieg_Variant1_ResumeAnimationOnCue7(Actor *self, EventScene *scene)
{
    if (scene->cue == 7) {
        BLITZKRIEG_ACTOR_DATA(self)->holdAnimationFrame = 0;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F4AA4 */
void Blitzkrieg_Variant1_WaitForCue8(Actor *self, EventScene *scene)
{
    if (scene->cue == 8) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

CollisionShape g_blitzkriegVariant1CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x80100D78 */
BlitzkriegAreaCenter g_blitzkriegAreaCenters[5] = {
    { -2560, 0, -2048, 0 }, { -2560, 0, 2048, 0 }, { 2560, 0, -2048, 0 }, { 2560, 0, 2048, 0 }, { 0, 0, 0, 0 },
};

/* 0x800F4184 */
void Blitzkrieg_SpawnShockwave(Actor *self, int variant, short *relativePosition)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 0x5d;
        model->subtype = 0;
        model->variant = variant;
        model->statsRow = 0;
        if (relativePosition != 0) {
            model->position.components.x.value = self->position.components.x.value + (relativePosition[0] << 16);
            model->position.components.y.value = 0;
            model->position.components.z.value = self->position.components.z.value + (relativePosition[2] << 16);
        } else {
            model->position.components.x.value = self->position.components.x.value;
            model->position.components.y.value = 0;
            model->position.components.z.value = self->position.components.z.value;
        }
    }
}

extern ActorSceneFunc g_blitzkriegSceneSteps[];

/* 0x800F49A0 */
void Blitzkrieg_Variant1_RunSceneSteps(Actor *self)
{
    g_blitzkriegSceneSteps[self->step](self, &g_eventScene);
}
