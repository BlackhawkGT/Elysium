#include "angles.h"
#include "animation_playback.h"
#include "callbacks_entity.h"
#include "dialogue_event.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "founder_statue_carry.h"
#include "founder_statue_states.h"
#include "founder_statue_work.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "libgte.h"
#include "message_ids.h"
#include "object_effect_records.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "ship_smoke_work.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "struct_copies.h"
#include "world_functions.h"

/* 0x800F747C */
void UpdateKimotomaFounderStatue(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_founderStatueData = (FounderStatueWork *)&self->data;
    self->tint = ENTITY_TINT_NORMAL;
    g_kimotomaFounderStatueStates[self->state](self);
}

/* 0x800F750C */
void KimotomaFounderStatue_Init(Model *self)
{
    int life;
    uint32_t result;
    EntityStats *stats;
    result = AttachEntityModelVariant(self, &self->variant);
    if (result == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE | ENTITY_COMBINE_MATRIX;
    stats = g_entityVariantStats[self->type];
    life = stats[self->statsRow].life << 4;
    self->rotation.heading = ANGLE_180;
    self->rotation.pitch = 160;
    self->airborne = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->collisionShape = &g_founderStatueCollisionShape;
    self->entityCollision = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F7BF0 */
void KimotomaFounderStatue_TalkWhenExamined(Model *self)
{
    PaddedShortVector position;
    if (!self->state) {
        if (!AttachEntityModelDefault(self)) {
            RemoveModel(self);
            return;
        }
        self->flags |= ENTITY_VISIBLE;
        self->collisionShape = 0;
        self->extraCollisionShapes = &g_founderStatueExtraCollisionShapes;
        self->extraCollisionShapeCount = 1;
        self->airborne = 0;
        self->onEntity = 0;
        self->groundEntity = 0;
        self->touchedEntity = 0;
        self->state++;
    }
    QueueCollisionProbe(self, 1, -1, 0);
    switch (self->step) {
        case 0:
            if (IsPlayerExaminingEntity(self) && !g_dialogueEvent.active) {
                /* This position is filled in, but the dialogue uses its default position. */
                position.x = self->position.components.x.parts.units;
                position.y = self->position.components.y.parts.units;
                position.z = self->position.components.z.parts.units;
                BeginDialogueAtPosition(0, 0, 0x12, 0, MESSAGE_KIMOTOMA_F_FOUNDER_STATUE);
                self->step = 1;
            }
            break;
        case 1:
            if (!g_dialogueEvent.active) {
                self->step = 0;
            }
            break;
    }
}

/* 0x800F7A90 */
void SetKimotomaFounderStatueHitSphere(Model *self)
{
    EntityMatrix rotation;
    uint32_t damage;
    int flags;
    g_founderStatueData->hit.x = self->previousPosition.x.parts.units;
    g_founderStatueData->hit.z = self->previousPosition.z.parts.units;
    g_founderStatueData->hit.flags = 0;
    g_shipSmokeInput.x = self->rotation.pitch;
    g_shipSmokeInput.y = self->rotation.heading;
    g_shipSmokeInput.z = self->rotation.roll;
    RotMatrixYXZ_gte(&g_shipSmokeInput, &rotation);
    MulMatrix0(&self->matrix, &rotation, &g_modelViewMatrix);
    g_shipSmokeInput.x = 0;
    g_shipSmokeInput.y = -128;
    g_shipSmokeInput.z = 0;
    ApplyMatrixSV(&g_modelViewMatrix, &g_shipSmokeInput, &g_shipSmokeRotated);
    g_shipSmokeInput.x = self->position.components.x.parts.units + g_shipSmokeRotated.x;
    g_shipSmokeInput.y = self->position.components.y.parts.units + g_shipSmokeRotated.y;
    g_shipSmokeInput.z = self->position.components.z.parts.units + g_shipSmokeRotated.z;
    if (self->spawn.owner->spawn.settings.spawnSetting3 & 1) {
        flags = 0;
    } else {
        flags = HIT_NO_LOCK_ON;
    }
    flags |= HIT_CLASS_ENEMY;
    damage = g_entityVariantStats[self->type][self->statsRow].contactDamage;
    AddHitSphere(&g_shipSmokeInput.x, &g_founderStatueData->hit, (uint32_t)self->index << 24 | flags | 0x20,
                 damage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
}

/* 0x800F78D0 */
void KimotomaFounderStatue_BreakIntoSmoke(Model *self)
{
    PaddedShortVector *input = &g_shipSmokeInput;
    Model *smoke;
    EntityMatrix rotation;
    input->x = self->rotation.pitch;
    input->y = self->rotation.heading;
    input->z = self->rotation.roll;
    RotMatrixYXZ_gte(input, &rotation);
    MulMatrix0(&self->matrix, &rotation, &g_modelViewMatrix);
    input->x = 0;
    input->y = -128;
    input->z = 0;
    ApplyMatrixSV(&g_modelViewMatrix, input, &g_shipSmokeRotated);
    smoke = CreateCommonModel();
    if (smoke != 0) {
        smoke->flags = 1;
        smoke->type = 7;
        smoke->subtype = 0;
        smoke->variant = 1;
        smoke->statsRow = 0;
        smoke->position.components.x.value = self->position.components.x.value + g_shipSmokeRotated.x;
        smoke->position.components.y.value = self->position.components.y.value + g_shipSmokeRotated.y;
        smoke->position.components.z.value = self->position.components.z.value + g_shipSmokeRotated.z;
        smoke->spawn.values.spawnValue = 256;
    }
    RemoveModel(self);
}

/* 0x800F75E4 */
void KimotomaFounderStatue_RideOnCarrier(Model *self)
{
    int hit;
    EntityMatrix *matrix;
    MatrixCopy *partMatrix;
    PartPosition *partPosition;
    hit = KimotomaFounderStatue_ApplyDamage(self);
    switch (hit) {
        case 0:
            self->spawn.owner->spawn.settings.spawnSetting4 &= ~2;
            break;
        case -1:
            if ((self->spawn.owner->spawn.settings.spawnSetting3 & 2) == 0) {
                g_founderStatueData->flags |= 1;
                self->spawn.owner->spawn.settings.spawnSetting4 |= 3;
                ENTITY_START_STATE(self, 2);
                self->flags &= ~ENTITY_VISIBLE;
                SetGameFlag(FLAG_KIMOTOMA_FOUNDER_STATUE_BROKEN);
            }
            return;
        case 1:
            self->spawn.owner->spawn.settings.spawnSetting4 |= 2;
            if ((short)self->maxLife >> 1 > self->life && (g_founderStatueData->flags & 4) == 0) {
                g_founderStatueData->flags |= 4;
                self->spawn.owner->spawn.settings.spawnSetting4 |= 4;
            }
            break;
    }
    partMatrix = GetModelPartMatrix(self->spawn.owner, 0);
    matrix = &self->matrix;
    *(MatrixCopy *)&matrix->rotation = *partMatrix;
    scaleVector.x = 4096 << (3 - g_mapScaleShift);
    scaleVector.y = 4096 << (3 - g_mapScaleShift);
    scaleVector.z = 4096 << (3 - g_mapScaleShift);
    ScaleMatrix(matrix, &scaleVector);
    ApplyMatrixSV(matrix, &g_founderStatueCarryPoint, &rotatedCarry);
    partPosition = GetModelPartPosition(self->spawn.owner, 0);
    self->position.components.x.value = (partPosition->x + rotatedCarry.x) << (16 - g_mapScaleShift);
    self->position.components.y.value = (partPosition->y + rotatedCarry.y) << (16 - g_mapScaleShift);
    self->position.components.z.value = (partPosition->z + rotatedCarry.z) << (16 - g_mapScaleShift);
    if ((g_founderStatueData->flags & 1) == 0 && (self->spawn.owner->spawn.settings.spawnSetting3 & 2) == 0) {
        SetKimotomaFounderStatueHitSphere(self);
        return;
    }
    g_founderStatueData->hit.flags = 0;
}

/* 0x800F79F0 */
int KimotomaFounderStatue_ApplyDamage(Model *self)
{
    unsigned hit = g_founderStatueData->hit.flags, damage = hit & HIT_DAMAGE;
    if ((hit & (HIT_TOUCH | HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) && damage) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (!(g_founderStatueData->flags & 2) && AddEntityLife(self, -damage)) {
            return -1;
        }
        return 1;
    }
    return 0;
}
