#include "angles.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "player_record.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"

/* 0x800EF490 */
uint8_t *FireLeopordoShotAtPlayer(Actor *self, short pitchBias)
{
    LongVector muzzle;
    EntityRotation aim;
    SceneObject *shot;
    aim.pitch = self->rotation.pitch;
    aim.heading = self->rotation.heading + self->moveHeading;
    aim.roll = self->rotation.roll;
    muzzle = RotateVectorYXZ(&aim, 0, -4096, 3840);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 9;
        shot->variant = 0;
        shot->spawnFlags |= 2;
        shot->position.components.x.value = self->position.components.x.value + muzzle.x;
        shot->position.components.y.value = self->position.components.y.value - 0x1400000;
        shot->position.components.z.value = self->position.components.z.value + muzzle.z;
        shot->rotation.pitch =
            ANGLE_180 - pitchBias - GetPitchTo(&g_player.position.coordinates, &shot->position.coordinates);
        shot->rotation.heading = self->rotation.heading + self->moveHeading + ANGLE_180;
        shot->rotation.roll = 0;
        shot->spawn.values.spawnValue = 0x2d;
        shot->spawn.values.spawnValue2 = g_entityStats[self->type][self->variant].shotDamage;
    }
    return (uint8_t *)shot;
}

/* 0x800EDA8C */
void BonneTank_IdleUntilPlayerNear(Actor *self)
{
    int distanceToPlayer;
    Player *player = &g_player;
    BonneTank_TurnToPlayerAfterDelay(self);
    distanceToPlayer = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
    if (distanceToPlayer < 6000) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}
