#include "callbacks_entity.h"
#include "character_functions.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "mimic.h"
#include "mimic_shooting.h"
#include "object_functions.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "entity_stats.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x80100E58 */
CollisionShape g_mimicCollisionShape = { -192, 192, -128, 0, -192, 192 };

/* 0x80100E64 */
CollisionCylinder g_mimicExtraCollisionShapes[1] = { { 0, 0, 0, 32, -64, 64 } };

/* 0x800EF458 */
void Mimic_InitWithAreaSignal(Actor *self)
{
    uint8_t areaSignal;
    uint32_t result;
    int life;
    int variant;
    MimicData *data = MIMIC_DATA(self);
    result = AttachEntityModelVariant(self, g_mimicModel);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 11;
    self->previousAnimation = ANIMATION_NONE;
    life = g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_mimicCollisionShape;
    self->extraCollisionShapes = g_mimicExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->hitsLeft = 4;
    data->walkTimer = 0;
    data->walkMode = 1;
    data->playsAnimation = 1;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    variant = self->variant;
    data->hit.flags = 0;
    if (variant != 0) {
        if (variant >= 3) {
            if (variant <= 4) {
                areaSignal = FindAreaSignalForEntity(self, variant);
                data->areaSignal = areaSignal;
            }
        }
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800EFD78 */
void Mimic_ShootAtPlayer(Actor *self)
{
    EntityPosition spot = {0}; /* original stack */
    MimicData *data = MIMIC_DATA(self);
    switch (self->phase) {
        case 0:
            self->previousAnimation = ANIMATION_NONE;
            self->phase++;
            self->animation = 9;
            PlaySoundAt(0x127, &self->position.coordinates);
            data->status = 0x8c;
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 11;
                self->phase++;
                data->playsAnimation = 1;
                data->status |= MIMIC_NO_HIT_SPHERES;
                QueueCollisionProbe(self, 1, 0, 0);
                return;
            }
            break;
        case 2:
            spot.x.parts.units = data->aimX;
            spot.z.parts.units = data->aimZ;
            if (GetDistanceXZ(&spot, &g_player.position.coordinates) < 250) {
                self->animation = 11;
                self->phase++;
                data->playsAnimation = 0;
                data->status = 0;
            } else {
                QueueCollisionProbe(self, 1, 0, 0);
            }
            return;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
                data->extra.timer = 25;
                FireMimicShotAtPlayer(self, 0x320000);
                return;
            }
            break;
        case 5:
            if (--data->extra.timer == 0) {
                spot.x.parts.units = data->aimX;
                spot.z.parts.units = data->aimZ;
                if (GetDistanceXZ(&spot, &g_player.position.coordinates) < 250) {
                    self->phase--;
                } else {
                    self->phase++;
                    self->animation = 12;
                }
                return;
            }
            break;
        case 3:
        case 6:
            self->phase++;
            return;
        case 7:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800EFF8C */
void Mimic_ShootBurst(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MimicData *data = MIMIC_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 11;
            self->phase++;
            data->playsAnimation = 0;
#if MML2_REGION_US
            PlaySoundAt(SOUND_TREASURE_CHEST_OPEN, &self->position.coordinates);
#endif
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
                data->extra.timer = 25;
                data->moveHeading = 6;
                return;
            }
            break;
        case 2:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                if (--data->moveHeading == -1) {
                    self->animation = 12;
                    self->phase++;
#if MML2_REGION_US
                    PlaySoundAt(SOUND_TREASURE_CHEST_CLOSE, &self->position.coordinates);
#endif
                } else {
                    data->extra.timer = 15;
                    FireMimicShotAtPlayer(self, 0x320000);
                }
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F0544 */
void Mimic_DieAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Model *explosion;
    MimicData *data = MIMIC_DATA(self);
    self->tint = ENTITY_TINT_FLASH;
    if (self->phase == 0) {
        self->phase = 1;
        *(volatile uint16_t *)&data->extra.timer = 20;
        if (self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        } else {
            data->extra.timer = 8;
        }
        self->acceleration.y = 64;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 48;
            explosion->spawn.values.spawnValue2 = data->extra.timer;
        }
    }
    if ((data->extra.timer & 1) != 0) {
        self->tint = 0x4214;
    }
    data->extra.timer--;
    if (data->extra.timer == 0) {
        EntityStats *stats = g_entityStats[self->type];
        stats += self->statsRow;
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if (self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Mimic_MoveWithCollision(self);
    if ((signed char)self->wasAirborne != 0 && self->airborne == 0) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800EBB54 */
void Mimic_Unused(void)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
}

/* 0x800EBDA4 */
void Mimic_ClearCollisionLinks(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    ClearCollisionLinksForOwner(self);
    RemoveActor(self);
}
