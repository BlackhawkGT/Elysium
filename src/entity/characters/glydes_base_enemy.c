#include "ps1_libc.h"
#include "birdbot.h"
#include "character_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "stage_data.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800ECBEC */
void GlydesBaseEnemy_CreateAndHoldModel(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Model *heldModel;
    uint32_t heading;
    EntityPosition *position;
    int distance;
    int limit;
    GlydesBaseEnemyData *data = GLYDES_BASE_ENEMY_DATA(self);

    switch (self->phase) {
        case 0:
            if (self->variant == 0 && g_glydesBaseEnemiesLeft <= 2) {
                self->step = 3;
                GlydesBaseEnemy_TurnAround(self);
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
                GlydesBaseEnemy_HoldLinkedEntity(self);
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
            GlydesBaseEnemy_HoldLinkedEntity(self);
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
            GlydesBaseEnemy_HoldLinkedEntity(self);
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
                GlydesBaseEnemy_HoldLinkedEntity(self);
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
