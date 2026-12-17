#include "ps1_libgte.h"
#include "angles.h"
#include "data_flutter_fire_motion.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_struct.h"
#include "world_functions.h"

/* 0x800E9B6C */
void Data_FlutterFire_HopAroundPlayer(Actor *self)
{
    EntityPosition *position;
    int playerDistance;

    switch (self->phase) {
        case 0:
            self->airborne = 1;
            self->velocity.y = -256;
            self->phase++;
        case 1:
            if (self->airborne != 0) {
                self->velocity.y += self->acceleration.y;
            }
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            position = &self->position.coordinates;
            self->rotation.heading = GetHeadingTo(position, &g_player.position.coordinates) - ANGLE_90;
            playerDistance = GetDistanceXZ(&g_player.position.coordinates, position);
            if (playerDistance > 128) {
                g_dataOrbitOffset.x =
                    self->position.coordinates.x.parts.units - g_player.position.coordinates.x.parts.units;
                g_dataOrbitOffset.y = 0;
                g_dataOrbitOffset.z =
                    self->position.coordinates.z.parts.units - g_player.position.coordinates.z.parts.units;
                VectorNormal(&g_dataOrbitOffset, &g_dataOrbitDirection);
                position->x.value = ((uint32_t)g_player.position.coordinates.x.parts.units << 16) +
                                    ((uint32_t)g_dataOrbitDirection.x << 11);
                self->position.coordinates.z.value = ((uint32_t)g_player.position.coordinates.z.parts.units << 16) +
                                                     ((uint32_t)g_dataOrbitDirection.z << 11);
            }
            if (self->airborne == 0) {
                self->velocity.y = -256;
                self->airborne = 1;
                return;
            }
            if (self->position.coordinates.y.value >= 0) {
                self->position.coordinates.y.value = 0;
                self->velocity.y = 0;
                self->airborne = 0;
            }
    }
}
