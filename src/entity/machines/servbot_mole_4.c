#include "effects_small.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"

/* 0x800F5D8C */
void ServbotMole_RecoilBack(Actor *self)
{
    int floorResult;
    uint32_t seed;
    switch (self->phase) {
        case 0:
            self->acceleration.z = -52;
            self->velocity.z = -self->velocity.z;
            self->phase++;
        case 1:
            if (self->velocity.z != 0) {
                self->velocity.z += self->acceleration.z;
                if (self->velocity.z <= 0) {
                    self->velocity.z = 0;
                }
            } else {
                seed = NEXT_RANDOM2();
                g_servbotMoleData->timer = (seed & 0xf) + 30;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            floorResult = ServbotMole_StickToFloor(self, 2);
            if (floorResult == 2) {
                self->tint = ENTITY_TINT_FLASH;
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
                g_servbotMoleData->statusData.status |= 3;
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}
