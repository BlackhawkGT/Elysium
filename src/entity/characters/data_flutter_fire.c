#include "character_functions.h"
#include "data_flutter_fire.h"
#include "data_flutter_fire_data.h"
#include "entity.h"
#include "game_globals.h"
#include "random.h"
#include "scene_entity_functions.h"
#include "angles.h"
#include "data_flutter_fire_motion.h"
#include "data_flutter_fire_steps.h"
#include "flag_names.h"
#include "game_functions.h"
#include "player_struct.h"
#include "struct_copies.h"

/* 0x800E87BC */
void Data_FlutterFire_RunAlongRandomPath(Actor *self)
{
    switch (self->phase) {
        case 0:
            g_dataFlutterFireData->path = NEXT_RANDOM2() & 3;
            g_dataFlutterFireData->point = 0;
            g_dataFlutterFireData->waitTimer = NEXT_RANDOM2() & 3;
            self->phase++;
        case 1:
            g_dataPathMoves[(g_dataPathPoints[g_dataFlutterFireData->path][g_dataFlutterFireData->point].link &
                             0x3000) >>
                            12](self);
            break;
        case 2:
            if ((g_dataFlutterFireData->flagData.flagsWord & 2) == 0) {
                self->rotation.pitch = 0;
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                break;
            }
            if ((short)g_dataPathPoints[g_dataFlutterFireData->path][g_dataFlutterFireData->point].link < 0) {
                g_dataFlutterFireData->point =
                    g_dataPathPoints[g_dataFlutterFireData->path][g_dataFlutterFireData->point].link & 0xf;
                if (g_dataFlutterFireData->waitTimer != 0) {
                    g_dataFlutterFireData->waitTimer--;
                    self->phase = 1;
                    break;
                }
                self->rotation.pitch = 0;
                self->step = 6;
                ENTITY_RESET_PHASE(self);
                break;
            }
            g_dataFlutterFireData->point++;
            self->phase = 1;
            break;
    }
    PlayDataIdleSound(self);
}

/* 0x800E8EF8 */
void Data_FlutterFire_JumpAtPlayer(Actor *self)
{
    EntityPosition target;
    int chatterSounds[16] = { 0x156, 0x159, 0x15b, 0x156, 0x159, 0x15b, 0x156, 0x159,
                              0x15b, 0x156, 0x159, 0x15b, 0x156, 0x159, 0x15b, 0x159 };
    int stickResult;

    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            PlaySoundAt(chatterSounds[NEXT_RANDOM2() & 0xf], &self->position.coordinates);
            self->phase++;
        case 1:
            self->rotation.heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 256) {
                self->velocity.y = -400;
                self->airborne = 1;
                self->phase++;
            }
            Data_FlutterFire_StickToFloor(self, 2);
            break;
        case 2:
            if (g_dataFlutterFireData->hit.flags & HIT_TOUCH) {
                self->rotation.heading += ANGLE_180;
                self->phase++;
            } else {
                self->velocity.y += self->acceleration.y;
                MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                stickResult = Data_FlutterFire_StickToFloor(self, 2);
                if (self->airborne == 0) {
                    self->velocity.y = 0;
                    self->phase += 2;
                } else if (stickResult == 2) {
                    ReflectAnglesOnCollision(&self->rotation, self->mapCollision);
                    self->phase++;
                }
            }
            break;
        case 3:
            self->velocity.y += self->acceleration.y;
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            Data_FlutterFire_StickToFloor(self, 2);
            if (self->airborne == 0) {
                self->velocity.y = 0;
                self->phase++;
            }
            break;
        case 4:
            g_dataOrbitOffset = BuildScaledAngleVector(ANGLE_180, 1792);
            target.x.value = g_dataOrbitOffset.x + (g_dataHomeSpot[0] << 16);
            target.y.value = 0;
            target.z.value = g_dataOrbitOffset.z + (g_dataHomeSpot[2] << 16);
            if (Data_MoveTowardTarget(self, &target, 1) != 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            } else {
                Data_FlutterFire_StickToFloor(self, 2);
                if (self->airborne != 0) {
                    self->phase = 3;
                }
            }
            break;
    }
    if ((g_dataFlutterFireData->flagData.flagsWord & 2) == 0 && self->airborne == 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}
