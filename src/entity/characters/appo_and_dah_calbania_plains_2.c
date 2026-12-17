#include "appo_and_dah.h"
#include "appo_collision_flags.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "cached_player_position.h"
#include "sound_names.h"

/* 0x800EC2C4 */
void AppoAndDah_CalbaniaPlains_HopAtRouteEnd(Actor *self)
{
    uint32_t landed;
    int distanceXZ;
    uint32_t heading;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->frontOfBaseData.calbania.fallFlags = APPO_AND_DAH_NO_FALL;
            self->velocity.z = 0;
            self->animation = 32;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 33;
                self->phase = 2;
                self->airborne = 1;
                self->velocity.y = -512;
                self->acceleration.y = 64;
                if (self->variant == 0) {
                    PlaySoundAt(SOUND_APPO_JUMP, &self->position.coordinates);
                } else {
                    PlaySoundAt(SOUND_DAH_JUMP, &self->position.coordinates);
                }
            }
            break;
        case 2:
            landed = AppoAndDah_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->animation = 34;
                self->airborne = 0;
                self->velocity.y = 0;
                self->phase = 3;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 32;
                self->phase = 1;
                distanceXZ = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
                if ((int)distanceXZ < 3072) {
                    ENTITY_START_STATE(self, 0x202);
                } else if (6144 < (int)distanceXZ) {
                    self->step = 1;
                    ENTITY_RESET_PHASE(self);
                }
            }
    }
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((EntityBody *)self, (uint32_t)heading, 256);
}

/* 0x800EC0E4 */
void AppoAndDah_CalbaniaPlains_HopUntilPlayerFollows(Actor *self)
{
    uint32_t landed;
    int difference;
    int distanceXZ;
    int playerDistance;
    uint32_t heading;
    EntityPosition spot = {0}; /* original stack */

    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->frontOfBaseData.calbania.fallFlags = APPO_AND_DAH_NO_FALL;
            self->velocity.z = 0;
            self->animation = 32;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->velocity.y = -512;
                self->acceleration.y = 64;
                self->animation = 33;
                self->airborne = 1;
                self->phase = 2;
                if (self->variant == 0) {
                    PlaySoundAt(SOUND_APPO_JUMP, &self->position.coordinates);
                } else {
                    PlaySoundAt(SOUND_DAH_JUMP, &self->position.coordinates);
                }
            }
            break;
        case 2:
            landed = AppoAndDah_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->animation = 34;
                self->airborne = 0;
                self->velocity.y = 0;
                self->phase = 3;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 32;
                self->phase = 1;
                spot.x.parts.units =
                    data->routeData.route[data->frontOfBaseData.calbania.pointCount].x[self->variant];
                spot.z.parts.units =
                    data->routeData.route[data->frontOfBaseData.calbania.pointCount].z[self->variant];
                playerDistance = GetDistanceXZ(&g_cachedPlayerPosition, &spot);
                distanceXZ = GetDistanceXZ(&self->position.coordinates, &spot);
                difference = playerDistance - distanceXZ;
                if (difference < 3072 || difference > 6144) {
                    self->step = 1;
                    ENTITY_RESET_PHASE(self);
                }
            }
    }
    heading = GetHeadingTo(&g_cachedPlayerPosition, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 256);
}

/* 0x800ECAF0 */
void AppoAndDah_CalbaniaPlains_StandAtEndSpot(Actor *self)
{
    uint32_t heading;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);

    if (self->phase == 0) {
        data->frontOfBaseData.calbania.fallFlags = APPO_AND_DAH_STICKS_TO_FLOOR;
        ENTITY_START_PHASE(self, 1);
        self->airborne = 0;
        self->animation = 0;
        self->position.components.x.parts.units =
            data->routeData.route[data->frontOfBaseData.calbania.pointCount + 1].x[self->variant];
        self->position.components.z.parts.units =
            data->routeData.route[data->frontOfBaseData.calbania.pointCount + 1].z[self->variant];
    }
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        self->position.components.y.parts.units = -320;
    } else {
        self->position.components.y.parts.units = -544;
    }
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 256);
}
