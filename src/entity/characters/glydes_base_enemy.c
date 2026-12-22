#include "birdbot.h"
#include "character_functions.h"
#include "entity.h"
#include "entity_allocators.h"
#include "game_functions.h"
#include "game_globals.h"
#include "model_part_transform_views.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"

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
