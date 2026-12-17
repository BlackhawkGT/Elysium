#include "dialogue_event.h"
#include "message_ids.h"
#include "stage_functions.h"
#include "stage_props_tables.h"
#include "event_scene_views.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "models_props.h"
#include "packet_tags.h"
#include "player.h"
#include "position_spot.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "after_forbidden_props_functions.h"
#include "kimotoma_c_prop_steps.h"
#include "stage_event_reset.h"
#include "stage_prop_functions.h"
#include "icefield_prop_states.h"
#include "yosyonke_prop_states.h"
#include "hit_record.h"
#include "effect_functions.h"
#include "event_scene.h"
#include "common_model_functions.h"
#include "player_struct.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_dispatch.h"
#include "scene_entity_functions.h"
#include "pickup_states.h"
#include "explosion_particles.h"
#include "rotating_ice_blade_functions.h"
#include <INLINE_C.H>
#include "flying_ship_dock_lowered.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "yosyonke_lift_functions.h"
#include "collision_angles.h"
void PlacePlayerRelativeToModel();


/* 0x800EDC88 */
void UpdateOpeningPart2Props_Stand(Model *self)
{
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelVariant(self, &self->variant);
        if (attached == 0) {
            RemoveModel(self);
            return;
        }
        self->collisionShape = &g_openingPart2PropsCollisionShape;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        ENTITY_START_STATE(self, 1);
    }
}

/* 0x800EBD7C */
void YosyonkeCityProps_RunLiftState(Model *self)
{
    if (!(PROP_DATA(self)->liftFlagsData.propFlags & 4)) {
        YosyonkeCityProps_UpdateKickedObject(self);
        return;
    }
    YosyonkeCityProps_HoldWhileLifted(self);
}

/* 0x800F5E10 */
void DefensePlatformBProps_BattleLiftWaitAtTop(Model *self)
{
    if (DefensePlatformBProps_WaitForInteraction(self) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F22E8 */
void KimotomaEProps_TakeDamageIfBreakable(Model *self)
{
    if (*(signed char *)&self->spawn.settings.spawnSetting == 0) {
        KimotomaEProps_TakeDamage(self);
        return;
    }
    DoNothing(self);
}

/* 0x800F57D0 */
void DefensePlatformBProps_RunLift(Model *self)
{
    if (*(signed char *)&self->spawn.settings.spawnSetting != 0) {
        g_defensePlatformBPropsLiftSteps[self->step](self);
    }
}

/* 0x800EDCFC */
void UpdateOpeningPart2Props_Spin(Model *self)
{
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelVariant(self, &self->variant);
        if (attached == 0) {
            RemoveModel(self);
            return;
        }
        self->collisionShape = &g_openingPart2PropsCollisionShape;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        ENTITY_START_STATE(self, 1);
    }
    self->rotation.heading += 32;
}

/* 0x800EBC28 */
void YosyonkeCityProps_ReactToHit(Model *self)
{
    ShortVector center;
    PropData *data = PROP_DATA(self);
    switch (self->step) {
        case 0:
            QueueCollisionProbe(self, 1, -1, 0);
            if ((data->hit.flags & HIT_KNOCKDOWN) != 0) {
                PlaySoundAt(SOUND_YOSYONKE_PROP_HIT, &self->position.coordinates);
                AdjustReputation(-8);
                data->riderHeightData.timer = 16;
                self->step++;
            }
            data->hit.flags = 0;
            data->hit.x = self->previousPosition.x.parts.units;
            data->hit.z = self->previousPosition.z.parts.units;
            center.x = self->position.components.x.parts.units;
            center.y = self->position.components.y.parts.units - 32;
            center.z = self->position.components.z.parts.units;
            AddHitSphere(&center.x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400010),
                         (HIT_NO_DANGER_WARNING | HIT_TOUCH));
            break;
        case 1:
            YosyonkeCityProps_SpawnPuff(self);
            if (data->riderHeightData.timer == 8) {
                self->flags &= ~ENTITY_VISIBLE;
            }
            data->riderHeightData.timer--;
            if (data->riderHeightData.timer == 0) {
                YosyonkeCityProps_SpawnPropBelow(self);
                self->state++;
                return;
            }
            break;
    }
}

/* 0x800F5818 */
void DefensePlatformBProps_LiftWaitAtTop(Model *self)
{
    int interacted;
    if (self->phase == 0) {
        self->phase = 1;
        self->spawn.settings.spawnSetting2 = 0;
        PlaceAttachedGlow((uint32_t)PROP_DATA(self)->unitData.unit.unit, &g_defensePlatformBPropsVariant2HighSpot);
    }
    interacted = DefensePlatformBProps_WaitForInteraction(self);
    if (interacted != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF66C */
void NinoRuinsPressurePlate_Init(Model *self)
{
    uint16_t *restHeight = (uint16_t *)&self->data;
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveModel(self);
        return;
    }
    *restHeight = self->position.components.y.parts.units;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->previousPosition = self->position.coordinates;
    ENTITY_START_STATE(self, 1);
}

/* 0x800E8A08 */
void FlutterBedroomProps_Init(Model *self)
{
    uint8_t *variant = &self->variant;
    int kind;
    if (AttachEntityModelVariant(self, variant) == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    kind = self->variant;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->extraCollisionShapeCount = 1;
    if (kind == 0) {
        self->extraCollisionShapes = &g_flutterBedroomKind0CollisionShapes;
    } else if (kind == 2) {
        self->extraCollisionShapes = &g_flutterBedroomKind2CollisionShapes;
        self->extraCollisionShapeCount = 8;
    } else {
        self->extraCollisionShapes = &g_flutterBedroomKind1CollisionShapes;
    }
    self->state = 1;
    self->step = 0;
    self->phase = 0;
}

/* 0x800F5E44 */
void DefensePlatformBProps_BattleLiftLower(Model *self)
{
    SmallEntity *spawned;
    int result;
    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            spawned = CreateSmallEntity();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 0x18;
                spawned->spawnFlags |= 6;
                spawned->variant = 0x2c;
                spawned->spawn.values.spawnValue = 300;
            }
            ENTITY_START_PHASE(self, 1);
        case 1:
            result = LowerStageProp(self);
            if (result != 0) {
                result = IsGameFlagSet(FLAG_DEFENSE_PLATFORM_B_BATTLE_WON);
                if (result == 0) {
                    PlaySoundAt(SOUND_PLATFORM_LOWERED, &self->position.coordinates);
                    SetGameFlag(FLAG_DEFENSE_PLATFORM_B_BATTLE_WON);
                    return;
                }
            }
            break;
    }
    if (*(signed char *)&self->spawn.settings.spawnSetting2 == 0) {
        DefensePlatformBProps_WaitForInteraction(self);
        return;
    }
    StageProps_CarryPlayerOrJohnny(self, PROP_DATA(self));
}

/* 0x800F5D30 */
void DefensePlatformBProps_BattleLiftRaiseWhenFlagSet(Model *self)
{
    int result;
    int interacted;
    if (self->phase == 0) {
        result = IsGameFlagSet(0x682);
        if (result == 0) {
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                DefensePlatformBProps_WaitForInteraction(self);
                return;
            }
            StageProps_CarryPlayerOrJohnny(self, PROP_DATA(self));
            return;
        }
        PlaceAttachedGlow((uint32_t)PROP_DATA(self)->unitData.unit.unit, &g_defensePlatformBPropsVariant3HighSpot);
        self->velocity.y = 0;
        ENTITY_START_PHASE(self, 1);
    }
    result = RaiseStageProp(self);
    if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
        interacted = DefensePlatformBProps_WaitForInteraction(self);
    } else {
        interacted = StageProps_CarryPlayerOrJohnny(self, PROP_DATA(self));
    }
    if (result != 0) {
        if (interacted != 0) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            return;
        }
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F59C0 */
/* Small entity handles start at 0xe0; the spawn settings are signed bytes. */
void DefensePlatformBProps_LiftRaiseWhenCalled(Model *self)
{
    int raised;
    int interacted;
    SmallEntity *linked;
    linked = (g_smallEntities - SMALL_ENTITY_FIRST_INDEX) + self->spawn.settings.spawnSetting;
    switch (self->phase) {
        case 0:
            if ((signed char)linked->spawn.settings.spawnSetting4 != 0) {
                PlaceAttachedGlow((uint32_t)PROP_DATA(self)->unitData.unit.unit,
                                  &g_defensePlatformBPropsVariant2HighSpot);
                self->velocity.y = 0;
                ENTITY_START_PHASE(self, 1);
            }
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                DefensePlatformBProps_WaitForInteraction(self);
                return;
            }
            StageProps_CarryPlayerOrJohnny(self, PROP_DATA(self));
            break;
        case 1:
            raised = RaiseStageProp(self);
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                interacted = DefensePlatformBProps_WaitForInteraction(self);
            } else {
                interacted = StageProps_CarryPlayerOrJohnny(self, PROP_DATA(self));
            }
            if (raised != 0) {
                if (interacted != 0) {
                    self->step = 1;
                } else {
                    self->step = 0;
                }
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F5AC4 */
int RaiseStageProp(Model *self)
{
    self->velocity.y -= 12;
    self->position.components.y.value += self->velocity.y << 12;
    if (self->position.components.y.parts.units < -2408) {
        self->position.components.y.parts.units = -2408;
        return 1;
    }
    return 0;
}

/* 0x800E9010 */
void RuminoaShopProps_Init(Model *self)
{
    ShortVector *velocity;
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    velocity = &self->velocity;
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    ZeroWordRange(velocity, &self->entityCollision);
    self->tint = ENTITY_TINT_NORMAL;
    velocity->x = 8;
    ENTITY_START_STATE(self, 1);
}

/* 0x800E7998 */
void FlutterLivingAreaProps_Init(Model *self)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->state = 1;
    self->flags |= ENTITY_VISIBLE;
}

/* 0x800F4620 */
/* The hit value belongs to the collision update just completed. */
void FallStagePropUntilHit(Model *self)
{
    int mapHit;
    uint32_t hit;
    self->velocity.y += 64;
    if (self->velocity.y > 2048) {
        self->velocity.y = 2048;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    mapHit = TestEntityMapCollision(self);
    self->mapCollision = mapHit;
    hit = PROP_DATA(self)->hit.flags;
    if (mapHit < 0 || self->entityCollision != 0 || (hit & (HIT_BODY | HIT_ATTACK)) != 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E8AB8 */
void FlutterBedroomProps_RunVariant(Model *self)
{
    switch (self->variant) {
        case 1:
        case 3:
        case 7:
            StartDialogueWhenExamined(self, g_flutterBedroomPropMessages[self->variant]);
            QueueCollisionProbe(self, 1, -1, 0);
            return;
        case 2:
            if (self->step == 0) {
                self->step++;
                self->velocity.z = -128;
                self->acceleration.y = 24;
                return;
            }
            self->rotation.heading += self->acceleration.y;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (self->phase == 0) {
                if (TryPlayerInteractWithModel(self) == 1) {
                    self->phase++;
                }
                return;
            }
            if (TryPlayerInteractWithModel(self) == 2) {
                PlacePlayerRelativeToModel(self, 0, 0, 0, 40);
                return;
            }
            self->phase = 0;
            return;
        case 0:
            StartDialogueWhenExamined(self, g_flutterBedroomPropMessages[self->variant]);
            break;
    }
}

/* 0x800ED800 */
void StageProps_Init(Model *self)
{
    PropData *data = PROP_DATA(self);
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveModel(self);
        return;
    }
    data->hit.flags = 0;
    *(uint32_t *)&data->liftFlagsData.lift.liftFlags = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->collisionShape = 0;
    self->touchedEntity = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->state++;
}

/* 0x800F65D8 */
void IcefieldProps_InitExaminable(Model *self)
{
    PropData *data = PROP_DATA(self);
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveModel(self);
        return;
    }
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->flags |= ENTITY_VISIBLE;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->groundEntity = 0;
    self->collisionShape = 0;
    self->touchedEntity = 0;
    self->extraCollisionShapes = &g_examinablePropCollisionShapes;
    self->extraCollisionShapeCount = 1;
    ZeroWordRange(data, &data->unitData);
    data->liftFlagsData.propFlags = self->position.components.y.parts.units;
    SetSecondaryMotionModeBits(self, 1, 0);
    self->scale.x = self->scale.y = self->scale.z = 4096;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F56A0 */
void DefensePlatformBProps_TurnToHeading0AtCue(Model *self)
{
    EventScene *scene = &g_eventScene;
    switch (self->step) {
        case 0:
            if (scene->cueTime < 15) {
                return;
            }
            self->step = 1;
        case 1:
            self->turnSpeed--;
            if (self->turnSpeed < -8) {
                self->turnSpeed = -8;
            }
            self->rotation.heading += self->turnSpeed;
            if (self->rotation.heading < 0) {
                self->rotation.heading = 0;
            }
    }
}

/* 0x800EEA1C */
void NinoHangarProps_Init(Model *self)
{
    int kind;
    int attached;
    attached = AttachEntityModelVariant(self, g_ninoHangarPropsModels + self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->maxLife = 64;
    self->life = 64;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_ninoHangarPropsCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->mapCollision = 0;
    self->entityCollision = 0;
    self->touchedEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    kind = self->variant;
    ENTITY_START_STATE(self, 1);
    switch (kind) {
        case 0:
        case 1:
            break;
        case 2:
        case 4:
            self->turnSpeed = 0;
            break;
        case 3:
            self->turnSpeed = 128;
            break;
    }
    self->wasOnEntity = self->onEntity;
}

/* 0x800F5734 */
void DefensePlatformBProps_TurnToHeading180AtCue(Model *self)
{
    EventScene *scene = &g_eventScene;
    switch (self->step) {
        case 0:
            if (scene->cueTime < 15) {
                return;
            }
            self->step = 1;
        case 1:
            self->turnSpeed++;
            if (self->turnSpeed > 8) {
                self->turnSpeed = 8;
            }
            self->rotation.heading += self->turnSpeed;
            if (self->rotation.heading > ANGLE_180) {
                self->rotation.heading = ANGLE_180;
            }
    }
}

/* 0x800F69C4 */
void DefensePlatformAProps_Init(Model *self)
{
    EntityStats *stats;
    int attached;
    int life;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    stats = VariantStatsOf(self->type);
    life = stats->life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_defensePlatformAPropsCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F21E4 */
void KimotomaEProps_Init(Model *self)
{
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    stats = VariantStatsOf(self->type);
    life = stats->life;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_kimotomaEPropsCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->mapCollision = 0;
    self->entityCollision = 0;
    self->touchedEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    if (self->variant == 0) {
        self->maxLife = 128;
        self->life = 128;
    }
    self->wasOnEntity = self->onEntity;
}

/* 0x800F68C0 */
void KimotomaFProps_Init(Model *self)
{
    EntityStats *stats;
    int attached;
    int life;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    stats = VariantStatsOf(self->type);
    life = stats->life;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_kimotomaFPropsCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->mapCollision = 0;
    self->entityCollision = 0;
    self->touchedEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    switch (self->variant) {
        case 1:
            if (g_storyProgress >= 13) {
                self->rotation.roll = ANGLE_270;
            }
            break;
    }
    self->wasOnEntity = self->onEntity;
}

/* 0x800F5878 */
void DefensePlatformBProps_LiftLower(Model *self)
{
    SmallEntity *linked;
    int lowered;
    PropData *data;
    Player *player;
    linked = (g_smallEntities - SMALL_ENTITY_FIRST_INDEX) + self->spawn.settings.spawnSetting;
    data = PROP_DATA(self);
    player = &g_player;
    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            data->riderHeightData.timer = player->position.components.y.parts.units;
            ENTITY_START_PHASE(self, 1);
        case 1:
            lowered = LowerStageProp(self);
            if (lowered != 0) {
                linked->spawn.settings.spawnSetting3 = 1;
                if ((signed char)self->spawn.settings.spawnSetting2 == 2) {
                    self->spawn.settings.spawnSetting2 = 0;
                }
                PlaceAttachedGlow((uint32_t)PROP_DATA(self)->unitData.unit.unit,
                                  &g_defensePlatformBPropsVariant2LowSpot);
                PlaySoundAt(SOUND_PLATFORM_LOWERED, &self->position.coordinates);
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
        DefensePlatformBProps_WaitForInteraction(self);
    } else {
        StageProps_CarryPlayerOrJohnny(self, data);
    }
}

/* 0x800EDD80 */
void UpdateOpeningPart2Props_MoveOnCue6(Model *self)
{
    EventScene *scene = &g_eventScene;
    int setting;
    int attached;
    int state;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelVariant(self, &self->variant);
            if (attached == 0) {
                RemoveModel(self);
                return;
            }
            state = 2;
            setting = *(signed char *)&self->spawn.settings.spawnSetting;
            self->collisionShape = &g_openingPart2PropsCollisionShape;
            self->rotation.roll = 0;
            self->rotation.pitch = 0;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            if (setting == 0) {
                state = 1;
            }
            ENTITY_START_STATE(self, state);
            break;
        case 1:
            if (scene->cue == 6 && scene->cueTime == 0) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = -236;
                self->position.components.z.parts.units = -112;
                return;
            }
            break;
        case 2:
            break;
    }
}

/* 0x800EDE48 */
void UpdateOpeningPart2Props_MoveAndTurnOnCue6(Model *self)
{
    EventScene *scene = &g_eventScene;
    int setting;
    int attached;
    int state;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelVariant(self, &self->variant);
            if (attached == 0) {
                RemoveModel(self);
                return;
            }
            state = 2;
            setting = *(signed char *)&self->spawn.settings.spawnSetting;
            self->collisionShape = &g_openingPart2PropsCollisionShape;
            self->rotation.roll = 0;
            self->rotation.pitch = 0;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            if (setting == 0) {
                state = 1;
            }
            ENTITY_START_STATE(self, state);
            break;
        case 1:
            if (scene->cue == 6 && scene->cueTime == 0) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = -248;
                self->position.components.z.parts.units = -172;
                self->rotation.heading = 1304;
                return;
            }
            break;
        case 2:
            break;
    }
}

/* 0x800EBA74 */
void YosyonkeCityProps_Init(Model *self)
{
    uint8_t *kind = &self->variant;
    PropData *data;
    int k;
    if (AttachEntityModelVariant(self, kind) == 0) {
        RemoveModel(self);
        return;
    }
    data = PROP_DATA(self);
    ZeroWordRange(&self->velocity, &self->entityCollision);
    ZeroWordRange(data, &data->unitData.unit.unit);
    k = self->variant;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    switch (k) {
        case 0:
            break;
        case 1:
            self->collisionShape = &g_yosyonkeCityLiftablePropCollisionShape;
            self->extraCollisionShapes = g_yosyonkeCityLiftablePropExtraCollisionShapes;
            self->extraCollisionShapeCount = 2;
            break;
        case 2:
        case 3:
        case 4:
            self->flags |= ENTITY_DRAWN_OFF_SCREEN;
            self->spawnFlags |= SPAWN_LATE_UPDATE;
            break;
        case 5:
            self->collisionShape = &g_yosyonkeCityExaminablePropCollisionShape;
            self->extraCollisionShapes = g_yosyonkeCityExaminablePropExtraCollisionShapes;
            self->extraCollisionShapeCount = 1;
            self->airborne = 0;
            self->onEntity = 0;
            self->groundEntity = 0;
            self->touchedEntity = 0;
    }
    self->state++;
    self->step = 0;
}

/* 0x800F54AC */
void DefensePlatformBProps_Init(Model *self)
{
    uint8_t *dataEnd;
    EntityStats *stats;
    int attached;
    Unit *unit;
    int life;
    attached = AttachEntityModelVariant(self, g_defensePlatformBPropsModels + self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    stats = VariantStatsOf(self->type);
    life = stats->life;
    dataEnd = &self->data.bytes[12];
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->turnSpeed = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_defensePlatformBPropsCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, dataEnd);
    ENTITY_START_STATE(self, 1);
    switch (self->variant) {
        case 0:
        case 1:
            break;
        case 2:
            self->collisionShape = &g_defensePlatformBPropsCollisionShape;
            self->extraCollisionShapes = g_defensePlatformBPropsExtraCollisionShapes;
            self->extraCollisionShapeCount = 8;
            self->spawn.settings.spawnSetting2 = 0;
            self->position.components.y.parts.units = -2360;
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            unit = CreateStageUnit();
            if (unit != 0) {
                unit->flags = 1;
                unit->type = 6;
                unit->variant = 0;
                unit->phase = 32;
                unit->spawn.spawnSettings = 0;
                PROP_DATA(self)->unitData.unit.unit = unit->index;
                PlaceAttachedGlow(unit->index, &g_defensePlatformBPropsVariant2LowSpot);
            }
            break;
        case 3:
            self->collisionShape = &g_defensePlatformBPropsCollisionShape;
            self->extraCollisionShapes = g_defensePlatformBPropsExtraCollisionShapes;
            self->extraCollisionShapeCount = 8;
            self->spawn.settings.spawnSetting2 = 0;
            self->position.components.y.parts.units = -2360;
            unit = CreateStageUnit();
            if (unit != 0) {
                unit->flags = 1;
                unit->type = 6;
                unit->variant = 0;
                unit->phase = 32;
                unit->spawn.spawnSettings = 0;
                PROP_DATA(self)->unitData.unit.unit = unit->index;
                PlaceAttachedGlow(unit->index, &g_defensePlatformBPropsVariant3LowSpot);
                return;
            }
            break;
    }
}

/* 0x800EF6EC */
void NinoRuinsPressurePlate_RunVariant(Model *self)
{
    short *restHeight = (short *)&self->data;
    switch (self->variant) {
        case 0:
            self->previousPosition = self->position.coordinates;
            self->spawn.settings.spawnSetting = IsPlayerStandingOnEntity(self);
            switch ((signed char)self->spawn.settings.spawnSetting) {
                case 0:
                    self->step = 0;
                    self->position.components.y.parts.units -= 2;
                    if (self->position.components.y.parts.units < *restHeight) {
                        self->position.components.y.parts.units = *restHeight;
                    }
                    break;
                case 1:
                    if (self->step == 0) {
                        PlaySoundAt(SOUND_NINO_RUINS_SWITCH_PRESSED, &self->position.coordinates);
                        self->step = 1;
                    }
                    self->position.components.y.parts.units++;
                    if (self->position.components.y.parts.units > *restHeight + 8) {
                        self->position.components.y.parts.units = *restHeight + 8;
                    }
                    break;
            }
            QueueCollisionProbe(self, 1, -1, 0);
            break;
        case 1:
        case 2:
            switch (*(signed char *)&self->spawn.settings.spawnSetting) {
                case 0:
                    self->position.components.y.parts.units--;
                    if (self->position.components.y.parts.units < *restHeight) {
                        self->position.components.y.parts.units = *restHeight;
                    }
                    break;
                case 1:
                    self->position.components.y.parts.units += 48;
                    if (self->position.components.y.parts.units > 0) {
                        self->position.components.y.parts.units = 0;
                        QueueCollisionProbe(self, 1, -1, 0);
                        return;
                    }
                    break;
            }
            QueueCollisionProbe(self, 1, -1, 0);
            break;
    }
}

/* 0x800F6428 */
void IcefieldProps_InitSpinAndBob(Model *self)
{
    PropData *data = PROP_DATA(self);
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveModel(self);
        return;
    }
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->flags |= ENTITY_VISIBLE;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->collisionShape = 0;
    self->entityCollision = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(data, &data->unitData);
    data->liftFlagsData.propFlags = self->position.components.y.parts.units;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F0E40 */
void NinoRuinsWeightSwitch_SinkWhenRidden(Model *self)
{
    short *restHeight = (short *)&self->data;
    switch (*(signed char *)&self->spawn.settings.spawnSetting4) {
        case 0:
            self->spawn.settings.spawnSetting = IsPlayerRidingEntity((uint8_t *)self);
            switch ((signed char)self->spawn.settings.spawnSetting) {
                case 0:
                    self->previousPosition = self->position.coordinates;
                    self->step = 0;
                    self->position.components.y.parts.units -= 2;
                    if (self->position.components.y.parts.units < *restHeight) {
                        self->position.components.y.parts.units = *restHeight;
                    }
                    ClearGameFlag(FLAG_NINO_RUINS_C_AREA2_SWITCH_DOWN);
                    break;
                case 1:
                    if (self->step == 0) {
                        PlaySoundAt(SOUND_NINO_RUINS_SWITCH_PRESSED, &self->position.coordinates);
                        self->step = 1;
                    }
                    self->position.components.y.parts.units++;
                    if (self->position.components.y.parts.units > *restHeight + 8) {
                        self->position.components.y.parts.units = *restHeight + 8;
                    }
                    SetGameFlag(FLAG_NINO_RUINS_C_AREA2_SWITCH_DOWN);
                    break;
            }
            QueueCollisionProbe(self, 1, -1, 0);
            break;
        case 1:
            self->spawn.settings.spawnSetting = IsPlayerRidingEntity((uint8_t *)self);
            switch ((signed char)self->spawn.settings.spawnSetting) {
                case 0:
                    self->step = 0;
                    self->position.components.y.parts.units -= 2;
                    if (self->position.components.y.parts.units < *restHeight) {
                        self->position.components.y.parts.units = *restHeight;
                    }
                    ClearGameFlag(FLAG_NINO_RUINS_C_AREA13_SWITCH_DOWN);
                    break;
                case 1:
                    if (self->step == 0) {
                        PlaySoundAt(SOUND_NINO_RUINS_SWITCH_PRESSED, &self->position.coordinates);
                        self->step = 1;
                    }
                    self->position.components.y.parts.units++;
                    if (self->position.components.y.parts.units > *restHeight + 8) {
                        self->position.components.y.parts.units = *restHeight + 8;
                    }
                    SetGameFlag(FLAG_NINO_RUINS_C_AREA13_SWITCH_DOWN);
                    break;
            }
            QueueCollisionProbe(self, 1, -1, 0);
            break;
    }
}

/* 0x800ED634 */
void AfterForbiddenIslandProps_SpawnSparkles(Model *self)
{
    Unit *effect;
    effect = CreateStageUnit();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 0x19;
        effect->spawnFlags |= SPAWN_LATE_UPDATE;
        effect->subtype = 2;
        effect->spawn.spawnerPosition = &self->position.coordinates;
        effect->position.x = 0;
        effect->position.y = -448;
        effect->position.z = 0;
        *(uint32_t *)g_afterForbiddenIslandPropsData = (uint32_t)(uintptr_t)effect;
    }
}

/* 0x800EC86C */
void KimotomaCProps_CheckLifted(Model *self, PropData *data)
{
    int lifted;
    lifted = TryPlayerLiftEntity(self, 0);
    if (lifted != 0) {
        self->step = 2;
        data->liftFlagsData.lift.liftFlags |= 1;
        self->onEntity = 0;
    }
}

/* 0x800F5974 */
int LowerStageProp(Model *self)
{
    self->velocity.y += 12;
    self->position.components.y.value += self->velocity.y << 12;
    if (self->position.components.y.parts.units > -2360) {
        self->position.components.y.parts.units = -2360;
        return 1;
    }
    return 0;
}

/* 0x800EAB48 */
void InitModelVariantOrRemove(Model *self)
{
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveModel(self);
        return;
    }
    self->state = 1;
}

/* 0x800EA744 */
void Stage00Props_Init(Model *self)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached != 0) {
        if (self->variant == 2) {
            self->flags |= ENTITY_DRAWN_OFF_SCREEN;
        }
        self->state++;
    }
}

/* 0x800F4420 */
void TryPlayerLiftStageProp(Model *self, PropData *data)
{
    int lifted;
    lifted = TryPlayerLiftEntity(self, 0);
    if (lifted != 0) {
        self->step = 2;
        data->liftFlagsData.lift.dockFlags |= 1;
        self->onEntity = 0;
        data->liftFlagsData.lift.liftFlags = 1;
    }
}

/* 0x800F5F28 */
void PlaceAttachedGlow(int handle, PositionSpot *spot)
{
    Unit *unit;
    if (handle != 0) {
        unit = g_units + (handle - UNIT_FIRST_INDEX);
        if ((unit->flags & ENTITY_ACTIVE) != 0 && unit->type == 6) {
            unit->subPhase = spot->extraData.extraLow;
            /* The spot's last 2 bytes also land in the 2 bytes after the unit's position. */
            *(PositionSpot *)&unit->position = *spot;
        }
    }
}

/* 0x800F1050 */
uint32_t IsPlayerRidingEntity(uint8_t *self)
{
    Player *player = &g_player;
    StageEventEntityTable *stage = &g_stageEventEntityTable;
    Model *thirdEntity;
    /* Compares the addresses without their memory segment bits. */
    if (player->onEntity != 0 && ((uintptr_t)player->groundEntity & 0x1fffff) == ((uintptr_t)self & 0x1fffff)) {
        return 1;
    }
    thirdEntity = stage->event.entities[2].model;
    if (thirdEntity->onEntity != 0 && ((uintptr_t)thirdEntity->groundEntity & 0x1fffff) == ((uintptr_t)self & 0x1fffff)) {
        return 1;
    }
    return 0;
}

/* 0x800F66D8 */
void IcefieldProps_SetFlagWhenExamined(Model *self)
{
    int examined;
    if (self->step == 0) {
        examined = IsPlayerExaminingEntity(self);
        if (examined != 0) {
            SetGameFlag(FLAG_ICEFIELD_C_PROP_EXAMINED);
        }
    }
    QueueCollisionProbe(self, 2, 0xffff, 0);
}

/* 0x800EA7A4 */
void Stage00Props_SpinKind4(Model *self)
{
    if (self->variant == 4) {
        self->rotation.roll = (self->rotation.roll + ANGLE_360 - 128U) & ANGLE_MASK;
    }
}

/* 0x800F63BC */
void UpdateIcefieldProps(Model *self)
{
    SAVE_PREVIOUS_FACING(self);
    g_icefieldPropsVariants[self->variant][self->state](self);
}

/* 0x800E846C */
void UpdatePokteMayorsHomeProps(Model *self)
{
    g_pokteMayorsHomePropsStates[self->state](self);
}

/* 0x800ECA7C */
void YosyonkeCityProps_SpawnPuff(Model *self)
{
    short selfZ;
    unsigned randomBits;
    Unit *puff;
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 0;
        puff->spawnFlags |= 5;
        puff->variant = 3;
        randomBits = NEXT_RANDOM2();
        puff->position.x = (self->position.components.x.parts.units - (randomBits & 0x3f)) + 32;
        randomBits = NEXT_RANDOM2();
        puff->position.y = (self->position.components.y.parts.units - ((randomBits & 0x3f00) >> 8)) - 64;
        randomBits = NEXT_RANDOM2();
        selfZ = self->position.components.z.parts.units;
        randomBits >>= 16;
        puff->position.z = (selfZ - ((uint16_t)randomBits & 0x3f)) + 32;
        puff->spawn.values.spawnValue = 192;
    }
}

/* 0x800ECB6C */
void YosyonkeCityProps_SpawnPropBelow(Model *self)
{
    Model *prop;
    prop = CreateStageModel();
    if (prop != 0) {
        prop->flags = 3;
        prop->spawnFlags |= 2;
        prop->type = 1;
        prop->variant = 1;
        prop->position.components.x.parts.units = self->position.components.x.parts.units;
        prop->position.components.y.parts.units = self->position.components.y.parts.units - 16;
        prop->position.components.z.parts.units = self->position.components.z.parts.units;
        prop->rotation.heading = self->rotation.heading;
    }
}

/* 0x800EBB88 */
void YosyonkeCityProps_RunVariant(Model *self)
{
    uint8_t kind;
    kind = self->variant;
    switch (kind) {
        case 0:
            YosyonkeCityProps_ReactToHit(self);
            break;
        case 1:
            YosyonkeCityProps_RunLiftState(self);
            break;
        case 2:
        case 3:
            break;
        case 4:
            YosyonkeCityProps_Draw(self);
            break;
        case 5:
            YosyonkeCityProps_Examine(self);
            break;
    }
}

/* 0x800ED63C */
void YosyonkeLandingPadProps_Init(Model *self)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    switch (self->variant) {
        case 1:
        case 2:
        case 3:
            break;
        case 4:
            self->collisionShape = &g_yosyonkeLandingPadCollisionShape;
            self->extraCollisionShapes = g_yosyonkeLandingPadExtraCollisionShapes;
            self->extraCollisionShapeCount = 1;
            self->airborne = 0;
            self->onEntity = 0;
            self->groundEntity = 0;
            self->touchedEntity = 0;
            break;
    }
    self->state = 1;
}

/* 0x800EC9B0 */
void YosyonkeCityProps_Examine(Model *self)
{
    int examined;
    ShortVector position;
    switch (self->step) {
        case 0:
            examined = IsPlayerExaminingEntity(self);
            if (examined != 0 && g_dialogueEvent.active == 0) {
                /* The position is copied, but the dialogue uses its default position. */
                position.x = self->position.components.x.parts.units;
                position.y = self->position.components.y.parts.units;
                position.z = self->position.components.z.parts.units;
                BeginDialogueAtPosition(0, 0, 0x12, 0, MESSAGE_YOSYONKE_CITY_JUNK_SHOP_SIGN);
                self->step = 1;
            }
            break;
        case 1:
            if (g_dialogueEvent.active == 0) {
                self->step = 0;
                QueueCollisionProbe(self, 1, -1, 0);
                return;
            }
            break;
    }
    QueueCollisionProbe(self, 1, -1, 0);
}

/* 0x800ED6D8 */
void YosyonkeLandingPadProps_Examine(Model *self)
{
    int examined;
    ShortVector position;
    switch (self->variant) {
        case 1:
        case 2:
        case 3:
            break;
        case 4:
            switch (self->step) {
                case 0:
                    examined = IsPlayerExaminingEntity(self);
                    if (examined != 0 && g_dialogueEvent.active == 0) {
                        /* The position is copied, but the dialogue uses its default position. */
                        position.x = self->position.components.x.parts.units;
                        position.y = self->position.components.y.parts.units;
                        position.z = self->position.components.z.parts.units;
                        BeginDialogueAtPosition(0, 0, 0x12, 0, MESSAGE_YOSYONKE_A_CITY_THIS_WAY);
                        self->step = 1;
                    }
                    break;
                case 1:
                    if (g_dialogueEvent.active == 0) {
                        self->step = 0;
                        QueueCollisionProbe(self, 1, -1, 0);
                        return;
                    }
                    break;
            }
            QueueCollisionProbe(self, 1, -1, 0);
            break;
    }
}

/* 0x800EEB3C */
void NinoHangarProps_CollideAndDrawShadow(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    if (self->variant == 0) {
        QueueCollisionProbe(self, 1, 0xffff, 0);
        return;
    }
    QueueCollisionProbe(self, 1, 0xffff, 0);
    AddShadow((struct EntityBody *)self, 24, 256, 0);
}

/* 0x80105AEC */
uint8_t g_defensePlatformBPropsModels[4] = { 0, 1, 2, 2 };

/* 0x80105AC4 */
PositionSpot g_defensePlatformBPropsVariant2LowSpot = { 1510, -2480, 1710, 0 };

/* 0x80105ACC */
PositionSpot g_defensePlatformBPropsVariant2HighSpot = { 1510, -2480, 1650, 7 };

/* 0x80105AD4 */
PositionSpot g_defensePlatformBPropsVariant3LowSpot = { 1510, -2480, 110, 0 };

/* 0x80105ADC */
PositionSpot g_defensePlatformBPropsVariant3HighSpot = { 1510, -2480, 50, 7 };

/* 0x800E8574 */
void PokteMayorsHomeProps_DoNothing(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
}

/* 0x800F6920 */
void UpdateDefensePlatformAProps(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_defensePlatformAPropsStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        self->wasOnEntity = self->onEntity;
    }
}

/* 0x800F5408 */
void UpdateDefensePlatformBProps(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_defensePlatformBPropsStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        self->wasOnEntity = self->onEntity;
    }
}

/* 0x800ED8CC */
void KitoVillageProps_RunVariant(Model *self)
{
    PropData *data;
    ShortVector center;
    uint32_t hit;
    data = PROP_DATA(self);
    data->unitData.heading++;
    if (data->kickHeadingData.soundTimer != 0) {
        data->kickHeadingData.soundTimer--;
    }
    switch (self->variant) {
        case 0:
            QueueCollisionProbe(self, 1, -1, 0);
            hit = data->hit.flags;
            if (data->kickHeadingData.soundTimer == 0 && (hit & HIT_NO_LOCK_ON) != 0) {
                PlaySoundAt(SOUND_KITO_VILLAGE_PROP_HIT, &self->position.coordinates);
                data->kickHeadingData.soundTimer = 15;
            }
            center.x = self->position.components.x.parts.units;
            center.y = self->position.components.y.parts.units - 64;
            center.z = self->position.components.z.parts.units;
            data->hit.flags = 0;
            data->hit.x = self->previousPosition.x.parts.units;
            data->hit.z = self->previousPosition.z.parts.units;
            AddHitSphere(&center.x, &data->hit, ((uint32_t)self->index << 24) | (HIT_NO_LOCK_ON | 0x400010),
                         HIT_NO_DANGER_WARNING | HIT_TOUCH);
            break;
        case 1:
            self->rotation.roll = (self->rotation.roll + ANGLE_360 - 16) & ANGLE_MASK;
            break;
        case 2:
            self->rotation.pitch = *(rcossin_tbl + (data->unitData.heading & 0x7f) * 64) >> 7;
            break;
    }
}

/* 0x800EBDC0 */
void YosyonkeCityProps_UpdateKickedObject(Model *self)
{
    HeadingVector vector;
    EntityPosition *position = &self->position.coordinates;
    PropData *data = PROP_DATA(self);
    Player *player = &g_player;
    int value;
    int collision;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    value = GetHeadingTo(position, &player->position.coordinates);
    data->kickHeadingData.soundTimer = value;
    if ((short)value >= ANGLE_180) {
        data->kickHeadingData.soundTimer = value - ANGLE_360;
    }
    switch (self->step) {
        case 0:
            if (data->liftFlagsData.propFlags & 1) {
                PlaySoundAt(SOUND_YOSYONKE_KICKED_PROP_HIT, position);
                AdjustReputation(-8);
                data->liftFlagsData.propFlags |= 2;
                data->riderHeightData.timer = 10;
                data->unitData.heading = player->rotation.heading;
                self->velocity.y = 32;
                self->velocity.z = 1024;
                if (g_cameraState.lookPitch > 0) {
                    self->velocity.y -= g_cameraState.lookPitch;
                }
                self->acceleration.z = -8;
                self->step = 1;
            }
            break;
        case 1:
            if (--data->riderHeightData.timer == 0) {
                data->liftFlagsData.propFlags &= ~1;
                self->step = 0;
            }
            break;
    }
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    if (self->velocity.z < 0) {
        self->velocity.z = 0;
        self->acceleration.z = 0;
        if (data->liftFlagsData.propFlags & 2) {
            data->liftFlagsData.propFlags &= ~2;
        }
    }
    MovePositionAtHeading(&self->position.coordinates, data->unitData.heading, 0, -self->velocity.y, -self->velocity.z);
    if (TestEntityMapCollision(self) < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if (collision & COLLISION_WALL) {
            PlaySoundAt(SOUND_YOSYONKE_KICKED_PROP_HIT, &self->position.coordinates);
            AdjustReputation(-8);
            vector.angles.pitch = 0;
            vector.angles.heading = data->unitData.heading;
            vector.angles.roll = 0;
            ReflectAnglesOnCollision(&vector.angles, collision);
            data->unitData.heading = vector.angles.heading;
        }
        if (collision & COLLISION_FLOOR) {
            self->velocity.y = -self->velocity.y;
        }
    }
    value = GetEntityFloorHeight((EntityBody *)self);
    if (self->position.components.y.parts.units < value - 24) {
        self->acceleration.y = -32;
    } else {
        self->velocity.y = 0;
        self->acceleration.y = 0;
    }
    if (self->entityCollision != 0) {
        if (data->liftFlagsData.propFlags & 2) {
            PlaySoundAt(SOUND_YOSYONKE_KICKED_PROP_HIT, &self->position.coordinates);
            AdjustReputation(-8);
        }
        if (self->entityCollision & (COLLISION_FLOOR | COLLISION_CEILING)) {
            self->entityCollision &= 0xf0ff;
        }
        vector.angles.pitch = 0;
        vector.angles.heading = data->unitData.heading;
        vector.angles.roll = 0;
        ReflectAnglesBySideFlags(&vector.angles, self->entityCollision);
        data->unitData.heading = vector.angles.heading;
    } else {
        QueueCollisionBody(self);
    }
    self->entityCollision = 0;
    value = data->hit.flags;
    if (value & 0x80000) {
        data->liftFlagsData.propFlags |= 1;
    }
    if (TryPlayerLiftEntity(self, 0) != 0) {
        data->liftFlagsData.propFlags |= 4;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    vector.point.x = self->position.components.x.parts.units;
    vector.point.y = self->position.components.y.parts.units;
    vector.point.z = self->position.components.z.parts.units;
    AddHitSphere(&vector.point.x, &data->hit, (self->index << 24) | (HIT_NO_LOCK_ON | 0x40000c), HIT_BODY);
}

extern Handler g_defensePlatformAPropsVariants[];

/* 0x800F6A64 */
void DefensePlatformAProps_RunVariant(Model *self)
{
    ENTITY_HANDLER(self, g_defensePlatformAPropsVariants, variant)(self);
}

extern ModelFunc g_defensePlatformBPropsVariants[];

/* 0x800F5664 */
void DefensePlatformBProps_RunVariant(Model *self)
{
    ENTITY_HANDLER(self, g_defensePlatformBPropsVariants, variant)(self);
}

extern ModelFunc g_kimotomaEPropsVariants[];

/* 0x800F22AC */
void KimotomaEProps_RunVariant(Model *self)
{
    ENTITY_HANDLER(self, g_kimotomaEPropsVariants, variant)(self);
}

extern ModelFunc g_kimotomaFPropsVariants[];

/* JP 0x800F6998; US 0x800F6870 */
void KimotomaFProps_RunVariant(Model *self)
{
    ENTITY_HANDLER(self, g_kimotomaFPropsVariants, variant)(self);
}

extern ModelFunc g_openingPart2PropsVariants[];

/* 0x800EDC4C */
void UpdateOpeningPart2Props(Model *self)
{
    ENTITY_HANDLER(self, g_openingPart2PropsVariants, variant)(self);
}

extern ModelFunc g_defensePlatformBPropsBattleLiftSteps[];

/* 0x800F5CF4 */
void DefensePlatformBProps_RunBattleLift(Model *self)
{
    ENTITY_HANDLER(self, g_defensePlatformBPropsBattleLiftSteps, step)(self);
}

extern ModelFunc g_kitoVillagePropsStates[];

/* 0x800ED7C4 */
void UpdateKitoVillageProps(Model *self)
{
    ENTITY_HANDLER(self, g_kitoVillagePropsStates, state)(self);
}

extern ModelFunc g_ruminoaShopPropsStates[];

/* 0x800E8FD4 */
void UpdateRuminoaShopProps(Model *self)
{
    ENTITY_HANDLER(self, g_ruminoaShopPropsStates, state)(self);
}

extern ModelFunc g_stage00PropsStates[];

/* 0x800EA708 */
void UpdateStage00Props(Model *self)
{
    ENTITY_HANDLER(self, g_stage00PropsStates, state)(self);
}

extern ModelFunc g_yosyonkeBPropsStates[];

/* 0x800EAF4C */
void UpdateYosyonkeBProps(Model *self)
{
    ENTITY_HANDLER(self, g_yosyonkeBPropsStates, state)(self);
}

extern ModelFunc g_yosyonkeLandingPadPropsStates[];

/* 0x800ED600 */
void UpdateYosyonkeLandingPadProps(Model *self)
{
    ENTITY_HANDLER(self, g_yosyonkeLandingPadPropsStates, state)(self);
}

extern ModelFunc g_kimotomaEPropsStates[];

/* 0x800F2168 */
void UpdateKimotomaEProps(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_kimotomaEPropsStates[self->state](self);
}

extern ModelFunc g_ninoHangarPropsStates[];

/* 0x800EE9A0 */
void UpdateNinoHangarProps(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_ninoHangarPropsStates[self->state](self);
}

extern void (*g_flutterBedroomPropsStates[])(Model *self);

/* 0x800E8984 */
void UpdateFlutterBedroomProps(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_flutterBedroomPropsStates[self->state](self);
}

extern void (*g_flutterLivingAreaPropsStates[])(Model *self);

/* 0x800E7914 */
void UpdateFlutterLivingAreaProps(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_flutterLivingAreaPropsStates[self->state](self);
}

extern ModelFunc g_flutterBridgePropsStates[];

/* 0x800EAB0C */
void UpdateFlutterBridgeProps(Model *self)
{
    ENTITY_HANDLER(self, g_flutterBridgePropsStates, state)(self);
}

extern ModelFunc g_yosyonkeCityPropsStates[];

/* 0x800EBA38 */
void UpdateYosyonkeCityProps(Model *self)
{
    ENTITY_HANDLER(self, g_yosyonkeCityPropsStates, state)(self);
}

extern ModelFunc g_ninoRuinsPressurePlateStates[];

/* 0x800EF630 */
void UpdateNinoRuinsPressurePlate(Model *self)
{
    ENTITY_HANDLER(self, g_ninoRuinsPressurePlateStates, state)(self);
}

extern ModelFunc g_ninoRuinsWeightSwitchStates[];

/* 0x800F0D84 */
void UpdateNinoRuinsWeightSwitch(Model *self)
{
    ENTITY_HANDLER(self, g_ninoRuinsWeightSwitchStates, state)(self);
}

extern ModelFunc g_ninoHangarPropsVariants[];

/* 0x800EEB00 */
void NinoHangarProps_RunVariant(Model *self)
{
    ENTITY_HANDLER(self, g_ninoHangarPropsVariants, variant)(self);
}

extern ModelFunc g_kimotomaFPropsStates[];

/* 0x800F6844 */
void UpdateKimotomaFProps(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_kimotomaFPropsStates[self->state](self);
}
