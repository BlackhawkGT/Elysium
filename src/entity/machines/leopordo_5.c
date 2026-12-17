#include "frame_counter.h"
#include "flag_names.h"
#include "world_units.h"
#include "game_macros.h"
#include "leopordo_steps.h"
#include "leopordo_area_signal.h"
#include "game_globals.h"
#include "player_struct.h"
#include "entity.h"
#include "game_functions.h"
#include "machine_functions.h"
#include "random.h"
#include "tanks.h"
#include "leopordo_variant.h"
#include "player.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800EE240 */
void Leopordo_SettleAndCheckRider(Actor *self)
{
    int playerOnTop;
    BonneTankData *data = BONNE_TANK_DATA(self);
    switch (self->phase) {
        case 0:
            BONNE_TANK_DATA(self)->moveFlags = (BONNE_TANK_DATA(self)->moveFlags & 0x3e) | 1;
            data->actionFlags = TANK_NO_RIDING;
            data->turretMode = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            self->velocity.z += 8;
            if (self->velocity.z >= 0) {
                ENTITY_START_PHASE(self, 2);
                self->velocity.z = 0;
            }
            break;
        case 2:
            break;
    }
    playerOnTop = IsPlayerStandingOnEntity(self);
    if (playerOnTop == 0) {
        NEXT_RANDOM2();
        data->sightDelay = g_leopordoSightDelays[g_randomSeed & 0xf];
        Leopordo_ChooseStateByDistance(self);
    }
}

/* 0x800EDC80 */
void Leopordo_ChooseStateByDistance(Actor *self)
{
    int distanceToPlayer;
    distanceToPlayer = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if (distanceToPlayer > 6000) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        return;
    }
    if (distanceToPlayer > 1600) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        return;
    }
    self->step = 2;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EE328 */
void Leopordo_WaitForAreaSignal(Actor *self)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    if (self->phase == 0) {
        BonneTank_ResetWithRandomTiming(self);
        data->actionFlags |= TANK_NO_LOCK_ON;
        ENTITY_START_PHASE(self, 1);
    }
    if ((((g_attackClaimFlagsStorage.frames.current | g_attackClaimFlagsStorage.frames.previous) >>
          (signed char)self->spawn.settings.spawnSetting) &
         1) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED6DC */
void Leopordo_RunStep(Actor *self)
{
    int result;
    BonneTankData *data = BONNE_TANK_DATA(self);
    if ((data->actionFlags & TANK_NO_RIDING) == 0) {
        result = IsPlayerStandingOnEntity(self);
        if (result != 0) {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->actionFlags & TANK_IGNORES_DAMAGE) == 0) {
        result = TakeHitDamage(self);
        switch (result) {
            case 1:
                self->step = 5;
                ENTITY_RESET_PHASE(self);
                break;
            case 2:
                ENTITY_START_STATE(self, 2);
                Leopordo_DieOnce(self);
                return;
        }
    }
    g_leopordoSteps[self->step](self);
    Leopordo_TurnTowardPlayerByMode(self);
    Leopordo_MoveAndFollowGround(self);
    TurnTowardTargetAngles(self);
}

/* 0x800ED5C8 */
void Leopordo_RunVariantAndSmoke(Actor *self)
{
    Model *smoke;
    uint32_t random;
    g_leopordoVariants[self->variant](self);
    if (self->life < (short)self->maxLife >> 2 && (g_frameCounter & 7) == 0 &&
        (random = NEXT_RANDOM2(), (short)(0x2bc4 << ((uint8_t)random & 0xf)) < 0)) {
        smoke = CreateStageModel();
        if (smoke != 0) {
            smoke->flags = 1;
            smoke->type = 3;
            smoke->variant = 0;
            smoke->spawnFlags |= 2;
            smoke->position.components.x.value = self->position.components.x.value;
            smoke->position.components.y.value = self->position.components.y.value - WORLD_UNITS(128);
            smoke->position.components.z.value = self->position.components.z.value;
            smoke->spawn.settings.spawnSetting = 0;
            smoke->spawn.settings.spawnSetting2 = 0;
            smoke->spawn.values.spawnValue2 = 7;
        }
    }
}

/* 0x800ED4C8 */
void Leopordo_Init(Actor *self)
{
    if (AttachEntityModelVariant(self, &g_leopordoModels[self->variant]) == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = g_entityStats[self->type][self->variant].life << 2;
    self->life = self->maxLife;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->moveHeading = 0;
    self->collisionShape = g_leopordoCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    *(signed char *)&self->parts[2].display |= PART_HIDDEN;
    UpdateMotionVectorState(self);
    ENTITY_START_STATE(self, 1);
    *(signed char *)&self->parts[2].display |= PART_HIDDEN;
}

/* 0x800EE728 */
uint32_t Leopordo_MoveAndFollowGround(Actor *self)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    short entityFloorHeight;
    int mapContact;
    uint32_t result;
    data->moveEvents &= ~BONNE_TANK_HIT_WALL;
    g_originalStackWriter = WRITER_LEOPORDO_MOVE; /* original stack */
    mapContact = TestEntityMapCollision((EntityBody *)self);
    if (mapContact < 0) {
        result = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)result < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((result & 0xf00) != 0) {
            data->moveEvents |= BONNE_TANK_HIT_WALL;
        }
    }
    entityFloorHeight = GetEntityFloorHeight((EntityBody *)self);
    g_originalStackWriter = WRITER_LEOPORDO_GROUND; /* original stack */
    self->position.components.y.parts.units = entityFloorHeight + 16;
    if ((data->actionFlags & TANK_IGNORES_SLOPE) == 0) {
        result = Leopordo_GetGroundPitch(self, 0);
        data->groundPitch = result;
        result = Leopordo_GetGroundRoll(self, 0);
        data->groundRoll = result;
    } else {
        result = Leopordo_GetGroundPitch(self, 1);
        data->groundPitch = result;
    }
    g_originalStackWriter = 0; /* original stack */
    return 0;
}

/* 0x800ED7D0 */
void Leopordo_ResetAndIdleUntilPlayerNear(Actor *self)
{
    BonneTank_ResetWithRandomTiming(self);
    self->step = 1;
    ENTITY_RESET_PHASE(self);
    BonneTank_IdleUntilPlayerNear(self);
}

/* 0x800EDB68 */
void Leopordo_IdleUntilPlayerLeaves(Actor *self)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    uint32_t random;
    Player *player = &g_player;
    int distanceToPlayer;
    if (self->phase == 0) {
        self->animation = 0;
        data->turretMode = 9;
        data->actionFlags = 0;
        data->moveFlags = (data->moveFlags & 0x3e) | 1;
        data->shootingState = 0;
        ENTITY_START_PHASE(self, 1);
    }
    distanceToPlayer = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
    if (distanceToPlayer > 1800) {
        random = NEXT_RANDOM2();
        data->sightDelay = g_leopordoSightDelays[random & 0xf];
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    if ((data->moveEvents & BONNE_TANK_TURRET_AT_LIMIT) != 0) {
        data->shootingState = 0;
        data->turretMode = 8;
    }
    if (data->turretMode == 0) {
        data->turretMode = 9;
    }
    BonneTank_SpotPlayerInFront(self, distanceToPlayer);
    Leopordo_UpdateShooting(self);
}

/* 0x800EE3B0 */
void Leopordo_DieOnce(Actor *self)
{
    if (self->step == 0) {
        Leopordo_Die(self);
    } else {
        DoNothing(self);
    }
}

/* 0x800F1684 */
void Leopordo_Variant1_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    self->animation = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_leopordoVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    *(signed char *)&self->parts[2].display |= PART_HIDDEN;
    UpdateMotionVectorState(self);
    ENTITY_START_STATE(self, 1);
    *(signed char *)&self->parts[2].display |= PART_HIDDEN;
}

/* 0x800F948C */
ActorFunc g_leopordoVariants[1] = { Leopordo_RunStep };

/* 0x800FE814 */
CollisionShape g_leopordoVariant1CollisionShape = { -192, 192, -128, 0, -192, 192 };

extern ActorFunc g_leopordoVariant1States[2];

/* 0x800F1598 */
void UpdateLeopordo_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_leopordoVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        }
        UpdateAnimationRootTransform(self);
    }
}
