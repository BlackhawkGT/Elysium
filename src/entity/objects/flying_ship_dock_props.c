#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "models_props.h"
#include "player.h"
#include "scalar_types.h"
#include "entity_stats.h"
#include "game_macros.h"
#include "kimotoma_c_prop_steps.h"
#include "flying_ship_dock_carried.h"
#include "flying_ship_dock_lowered.h"
#include "stage_prop_functions.h"
#include "flying_ship_dock_update.h"
#include "flag_names.h"
#include "effect_functions.h"
#include "hit_record.h"
#include "struct_copies.h"
#include "entity_variant_dispatch.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F3C34 */
void FlyingShipDockProps_LiftLower(Model *self)
{
    PropData *data;
    Model *partner;
    EntityBody *player;
    data = PROP_DATA(self);
    partner = &g_models[self->spawn.settings.spawnSetting - MODEL_FIRST_INDEX];
    player = &g_playerEntity;
    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            data->riderHeightData.timer = player->position.components.y.parts.units;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (LowerStageProp(self) != 0) {
                partner->spawn.settings.spawnSetting2 = 1;
                if ((signed char)self->spawn.settings.spawnSetting2 == 2) {
                    self->spawn.settings.spawnSetting2 = 0;
                }
                PlaceAttachedGlow(data->unitData.unit.unit, &g_flyingShipDockLowSpot);
                PlaySoundAt(SOUND_PLATFORM_LOWERED, &self->position.coordinates);
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
        FlyingShipDockProps_WaitForInteraction(self);
    } else {
        StageProps_CarryPlayerOrJohnny(self, data);
    }
}

/* 0x800F4510 */
void FlyingShipDockProps_Carried(Model *self)
{
    uint16_t heading;
    int result;
    LongVector throwVelocity;
    PropData *data = PROP_DATA(self);
    EntityBody *player = &g_playerEntity;
    if (self->phase == 0) {
        data->liftFlagsData.lift.dockFlags = 1;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -16, 0);
    result = GetLiftedEntityRelease(self);
    if (result != 0) {
        if (result == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -256, -768);
            self->velocity.x = 0;
            self->velocity.y = throwVelocity.y;
            self->velocity.z = throwVelocity.z;
            data->liftFlagsData.lift.dockFlags = 2;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->liftFlagsData.lift.dockFlags = 0;
        }
        self->acceleration.y = 64;
        heading = player->rotation.heading;
        self->rotation.heading = player->rotation.heading;
        self->moveHeading = heading;
        self->airborne = 1;
        self->entityCollision = 0;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        FallStagePropUntilHit(self);
    }
}

/* 0x800F392C */
void FlyingShipDockProps_Init(Model *self)
{
    int kind;
    EntityStats *stats;
    int life;
    int attached;
    Unit *unit;
    int startLife;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    life = VariantStatsOf(self->type)->life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_flyingShipDockPropCollisionShape;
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
            break;
        case 1:
            self->collisionShape = &g_flyingShipDockPropCollisionShape;
            self->extraCollisionShapes = &g_flyingShipDockKind1CollisionShapes;
            self->flags |= ENTITY_VISIBLE;
            self->extraCollisionShapeCount = 8;
            self->spawn.settings.spawnSetting2 = 0;
            unit = CreateStageUnit();
            if (unit != 0) {
                unit->flags = 1;
                unit->type = 6;
                unit->variant = 0;
                unit->phase = 32;
                unit->spawn.spawnSettings = 0;
                PROP_DATA(self)->unitData.unit.unit = unit->index;
                PlaceAttachedGlow(unit->index, &g_flyingShipDockHighSpot);
            }
            break;
        case 2:
            stats = VariantStatsOf(self->type);
            startLife = stats->life;
            self->maxLife = startLife;
            self->life = startLife;
            self->flags |= ENTITY_VISIBLE;
            self->collisionShape = &g_flyingShipDockPropCollisionShape;
            self->extraCollisionShapes = &g_flyingShipDockKind2CollisionShapes;
            self->extraCollisionShapeCount = 2;
            break;
    }
    self->wasOnEntity = self->onEntity;
}

/* 0x800F3EF8 */
uint32_t FlyingShipDockProps_WaitForInteraction(Model *self)
{
    int interaction;
    int result;
    interaction = (signed char)self->spawn.settings.spawnSetting2;
    switch (interaction) {
        case 0:
            result = TryPlayerInteractWithModel(self);
            if (result == 1) {
                self->spawn.settings.spawnSetting2 = 1;
                return 1;
            }
            break;
        case 1:
            return 1;
        case 2:
            return 2;
    }
    return 0;
}

/* 0x800F3B10 */
void FlyingShipDockProps_RunStepWhenActive(Model *self)
{
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        g_flyingShipDockPropsActiveSteps[self->step](self);
        if (self->flags & ENTITY_ACTIVE) {
            self->wasOnEntity = self->onEntity;
        }
    }
}

/* 0x800F4348 */
void FlyingShipDockProps_PopUp(Model *self)
{
    switch (self->phase) {
        case 0:
            PROP_DATA(self)->liftFlagsData.lift.dockFlags = 4;
            self->velocity.z = -384;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (--*(signed char *)&self->spawn.settings.spawnSetting == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            self->velocity.z += 64;
            if (self->velocity.z >= 0) {
                self->velocity.z = 0;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    TryPlayerLiftStageProp(self, PROP_DATA(self));
}

/* 0x800F38B0 */
void UpdateFlyingShipDockProps(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_flyingShipDockPropsStates[self->state](self);
}

extern ModelFunc g_flyingShipDockPropsLiftSteps[6];

/* 0x800F4148 */
void FlyingShipDockProps_RunLiftableSteps(Model *self)
{
    PropData *data;
    int liftFlags;
    uint32_t hit;
    int damage;
    int sound;
    short center[3];
    data = PROP_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0 && (hit & (HIT_ATTACK | HIT_FROM_PLAYER)) != 0) {
        sound = SOUND_ENEMY_HIT;
        if ((hit & HIT_HEAVY) != 0) {
            sound = SOUND_ENEMY_HIT_HARD;
        }
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(sound, &self->position.coordinates);
        if (AddEntityLife(self, -damage) != 0) {
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_flyingShipDockPropsLiftSteps[self->step](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->position.components.y.value > 0x15800000) {
            RemoveModel(self);
            return;
        }
        self->wasOnEntity = self->onEntity;
        data->hit.flags = 0;
        data->hit.x = self->position.components.x.parts.units;
        data->hit.z = self->position.components.z.parts.units;
        liftFlags = data->liftFlagsData.lift.dockFlags;
        if ((liftFlags & 1) == 0) {
            center[0] = self->position.components.x.parts.units;
            center[1] = self->position.components.y.parts.units - 90;
            center[2] = self->position.components.z.parts.units;
            if ((liftFlags & 2) == 0) {
                hit = ((liftFlags & 4) != 0) * HIT_NO_LOCK_ON;
                AddHitSphere(center, &data->hit,
                             (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | (HIT_CLASS_OBJECT | 0x18)),
                             hit | HIT_NO_DANGER_WARNING | HIT_BODY);
                QueueCollisionProbe(self, 1, -1, 0);
                return;
            }
            AddHitSphere(center, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200018),
                         g_entityVariantStats[self->type]->contactDamage | (HIT_NO_DANGER_WARNING | HIT_FROM_PLAYER));
            QueueCollisionBody(self);
            AddShadow((struct EntityBody *)self, 48, 256, 0);
        }
    }
}

extern ModelFunc g_flyingShipDockPropsVariants[];

/* 0x800F3ACC */
void FlyingShipDockProps_RunVariant(Model *self)
{
    ENTITY_HANDLER(self, g_flyingShipDockPropsVariants, variant)(self);
}
