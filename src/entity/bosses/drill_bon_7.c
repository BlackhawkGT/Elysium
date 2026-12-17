#include "drill_bon_arc.h"
#include "angles.h"
#include "drill_bon.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "struct_copies.h"

/* 0x800EBF14 */
/* The target's fractional halves are left uninitialized. */
void DrillBon_LaunchArcTowardActor(Actor *self)
{
    TargetSpot targetSpot;
    ArcVelocity arc;
    EntityPosition *position;
    int launchPitch;
    DrillBonData *data;
    data = DRILL_BON_DATA(self);
    targetSpot.position.x.parts.units = g_actors[data->heightData.target.targetIndex].position.components.x.parts.units;
    targetSpot.position.y.parts.units = -992;
    targetSpot.position.z.parts.units = g_actors[data->heightData.target.targetIndex].position.components.z.parts.units;
    position = (EntityPosition *)&self->position;
    launchPitch = ANGLE_180 - GetPitchTo(&targetSpot.position, position);
    targetSpot.v = *(WorldPoint *)&position->x;
    MoveEntityLocal(
        (struct EntityBody *)self, 0, 0,
        -(GetDistanceXZ(position, &g_actors[data->heightData.target.targetIndex].position.coordinates) << 5));
    arc = CalcArcVelocityAtAngle((EntityPosition *)&targetSpot, position, (short)launchPitch, 20, -1);
    *(WorldPoint *)&position->x = targetSpot.v;
    self->velocity.y = -arc.y;
    self->velocity.z = -arc.z;
}
