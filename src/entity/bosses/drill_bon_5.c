#include "common_unit_work.h"
#include "drill_bon.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player_record.h"
#include "scalar_types.h"

/* 0x800EC090 */
char DrillBon_ChaseTargetActor(Actor *self)
{
    DrillBonData *data = DRILL_BON_DATA(self);
    EntityPosition targetPosition;
    int heading;
    /* Only the low byte of the facing result is tested. */
    if ((uint32_t)IsInFacingArc((struct EntityBody *)self,
                                &g_actors[data->heightData.target.targetIndex].position.coordinates, 64)
            << 24 !=
        0) {
        self->rotation.heading = GetHeadingTo(&g_actors[data->heightData.target.targetIndex].position.coordinates,
                                              &self->position.coordinates);
        self->phase++;
        self->subPhase = 0;
        self->animation = 10;
        DrillBon_LaunchArcTowardActor(self);
        return 0;
    }
    targetPosition = g_actors[data->heightData.target.targetIndex].position.coordinates;
    heading = GetHeadingTo(&targetPosition, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 32);
    if (self->velocity.z < 0) {
        self->velocity.z += 4;
        MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
        MoveEntityWithMapCollision((struct EntityBody *)self);
    } else {
        self->velocity.z = 0;
    }
    return 1;
}
