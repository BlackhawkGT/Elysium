#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "small_actors.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800ED258 */
void NinoDefenseGun_ExplodeAndReleaseCrewman(Actor *self)
{
    NinoDefenseGunData *data = NINO_DEFENSE_GUN_DATA(self);
    int explodeTimer;
    Actor *spawnedActor;
    Model *spawnedModel;
    Unit *spawnedUnit;
    int i;
    int again;
    if (self->phase == 0) {
        data->timer = 45;
        i = 1;
        do {
            spawnedModel = CreateCommonModel();
            if (spawnedModel != 0) {
                spawnedModel->flags = 1;
                spawnedModel->type = 8;
                spawnedModel->variant = 0;
                spawnedModel->spawnFlags |= 2;
                spawnedModel->position.components.x.parts.units = self->position.components.x.parts.units;
                spawnedModel->position.components.y.parts.units = self->position.components.y.parts.units - 96;
                spawnedModel->position.components.z.parts.units = self->position.components.z.parts.units;
                spawnedModel->spawn.values.spawnValue = 128;
                spawnedModel->spawn.values.spawnValue2 = 45;
            }
            again = i;
            i--;
        } while (again != 0);
        ENTITY_START_PHASE(self, 1);
    }
    NinoDefenseGun_TurnAimToward(self, 384, 128);
    explodeTimer = (uint8_t)data->timer - 1;
    data->timer = explodeTimer;
    if ((uint8_t)explodeTimer == 0) {
        spawnedModel = CreateCommonModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->type = 7;
            spawnedModel->variant = 0;
            spawnedModel->spawnFlags |= 2;
            spawnedModel->position.components.x.parts.units = self->position.components.x.parts.units;
            spawnedModel->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            spawnedModel->position.components.z.parts.units = self->position.components.z.parts.units;
            spawnedModel->spawn.values.spawnValue = 192;
            spawnedModel->spawn.values.spawnValue2 = 0;
        }
        spawnedUnit = CreateCommonUnit();
        if (spawnedUnit != 0) {
            spawnedUnit->flags = 1;
            spawnedUnit->type = 3;
            spawnedUnit->variant = 0x11;
            spawnedUnit->position.x = self->position.components.x.parts.units;
            spawnedUnit->position.y = self->position.components.y.parts.units - 48;
            spawnedUnit->position.z = self->position.components.z.parts.units;
            spawnedUnit->spawn.values.spawnValue = 0;
        }
        ClearCollisionLinksForOwner(self);
        spawnedActor = CreateActor();
        if (spawnedActor != 0) {
            spawnedActor->flags = 1;
            spawnedActor->type = 0x32;
            spawnedActor->subtype = 0;
            spawnedActor->variant = 0;
            spawnedActor->position.components.x.parts.units = self->position.components.x.parts.units;
            spawnedActor->position.components.y.parts.units = self->position.components.y.parts.units - 80;
            spawnedActor->position.components.z.parts.units = self->position.components.z.parts.units;
            spawnedActor->rotation.heading = self->rotation.heading;
        }
        PlaySoundAt(SOUND_NINO_DEFENSE_GUN_DESTROYED, &self->position.coordinates);
        AdjustReputation(-1500);
        RemoveActor(self);
    }
}
