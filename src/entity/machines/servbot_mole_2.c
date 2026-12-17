#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "angles.h"
#include "entity_stats.h"
#include "player.h"
#include "entity_allocators.h"
void ServbotMole_SpawnFloorEffect();


/* 0x800F4E0C */
void ServbotMole_Surface(Actor *self)
{
    int floorHeight;
    uint32_t seed;
    switch (self->phase) {
        case 0:
            g_servbotMoleData->timer = 0;
            self->velocity.z = -160;
            self->phase++;
        case 1:
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            floorHeight = GetEntityFloorHeight(self);
            if (self->position.components.y.parts.units <= floorHeight) {
                self->position.components.y.value = floorHeight << 16;
                self->phase++;
            } else if (self->position.components.y.parts.units - floorHeight < 128) {
                self->parts[0].display &= ~PART_HIDDEN;
                self->parts[2].display &= ~PART_HIDDEN;
            }
            ServbotMole_SpawnFloorEffect(self);
            ServbotMole_SpawnFloorEffect(self);
            return;
        case 2:
            if (++g_servbotMoleData->timer == 15) {
                self->pitchSpeed = 64;
                self->phase++;
                return;
            }
            break;
        case 3:
            self->rotation.pitch += self->pitchSpeed;
            if (self->rotation.pitch >= 0) {
                self->rotation.pitch = 0;
                seed = NEXT_RANDOM2();
                g_servbotMoleData->timer = (seed & 0x1f) + 30;
                g_servbotMoleData->statusData.status &= ~1;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F5ED0 */
void ServbotMole_ExplodeAndReleaseServbot(Actor *self)
{
    Actor *spawnedActor;
    Model *spawnedModel;
    switch (self->phase) {
        case 0:
            ServbotMole_StickToFloor(self, 2);
            PlaySoundAt(g_servbotMoleVoices[NEXT_RANDOM2() & 3] + 0x302, &self->position.coordinates);
            spawnedModel = CreateCommonModel();
            if (spawnedModel != 0) {
                spawnedModel->flags = ENTITY_ACTIVE;
                spawnedModel->spawnFlags |= 2;
                spawnedModel->type = 7;
                spawnedModel->subtype = 0;
                spawnedModel->variant = 0;
                spawnedModel->statsRow = 0;
                spawnedModel->position = self->position;
                *(uint16_t *)&spawnedModel->spawn.values.spawnValue = 256;
                if ((g_servbotMoleData->statusData.status & 2) != 0) {
                    spawnedModel->spawn.values.spawnValue2 = g_entityStats[self->type][self->statsRow].attackDamage;
                }
            }
            if ((int)self->mapCollision >= 0) {
                spawnedActor = CreateActor();
                if (spawnedActor != 0) {
                    spawnedActor->flags = ENTITY_ACTIVE;
                    spawnedActor->type = 0xb;
                    spawnedActor->spawnFlags |= 2;
                    spawnedActor->subtype = 0;
                    spawnedActor->variant = 3;
                    spawnedActor->statsRow = 0;
                    spawnedActor->position = self->position;
                    spawnedActor->rotation.heading = self->rotation.heading - ANGLE_180;
                    spawnedActor->spawn.removedFlag = &g_servbotMoleData->servbotRemoved;
                }
            }
            self->flags &= ~ENTITY_VISIBLE;
            self->phase++;
            break;
        case 1:
            if (g_servbotMoleData->servbotRemoved != 0) {
                *self->spawn.removedFlag = 0;
                ENTITY_START_STATE(self, 2);
            }
            break;
    }
}
