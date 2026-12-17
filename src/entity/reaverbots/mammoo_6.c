#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "mammoo.h"
#include "models_misc.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "save_data.h"
#include "scalar_types.h"
#include "small_actors.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "world_units.h"
#include "entity_allocators.h"
#include "mammoo_actions.h"


/* 0x800F071C */
void Mammoo_SpawnDustAround(Actor *self)
{
    Unit *effect;
    ResidualVector *point;
    NEXT_RANDOM2();
    point = &g_workPoint.parts;
    *point = MakeHeadingVectorXZ(g_randomSeed & 0xfff, (g_randomSeed >> 12 & 0x1f) + 256);
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 0;
        effect->spawnFlags |= 5;
        effect->variant = 3;
        effect->position.x = self->position.components.x.parts.units + point->x;
        effect->position.y = self->position.components.y.parts.units - (uint16_t)(g_randomSeed >> 17 & 0xff);
        effect->position.z = self->position.components.z.parts.units + point->z;
        effect->spawn.values.spawnValue = (g_randomSeed >> 25 & 0x1f) + 0x180;
    }
}

/* 0x800EC18C */
void NinoGunCrewman_HoldWhileLifted(Actor *self)
{
    Player *player = &g_player;
    NinoGunCrewmanData *data = NINO_GUN_CREWMAN_DATA(self);
    int release;
    uint16_t playerHeading;
    LongVector throwVelocity;
    if (self->phase == 0) {
        data->status = 8;
        self->animation = 4;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -192, -768);
            self->velocity.x = 0;
            self->velocity.y = (short)throwVelocity.y;
            self->velocity.z = (short)throwVelocity.z;
            data->status = 0xb;
        } else {
            self->velocity.y = -448;
            self->velocity.z = -256;
            data->status = 9;
        }
        self->animation = 1;
        self->acceleration.y = 64;
        playerHeading = player->rotation.heading;
        self->rotation.pitch = 0;
        self->airborne = 1;
        self->rotation.heading = playerHeading;
        self->headPitchData.travelHeading = playerHeading;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        NinoGunCrewman_MoveAndBounce(self);
    }
}

/* 0x800EEAB0 */
void Mammoo_Variant0_SlowToStop(Actor *self)
{
    uint8_t currentPhase;
    int floorResult;
    MammooData *data = (MammooData *)&self->data;
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            data->work.charger.status &= ~(MAMMOO_CHARGING | MAMMOO_HIT);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 4;
                self->velocity.z = 0;
                self->phase++;
            }
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                break;
            }
            if ((data->work.charger.status & MAMMOO_LEAP_NEXT) != 0) {
                data->work.charger.status &= ~MAMMOO_LEAP_NEXT;
                Mammoo_JumpWhenPlayerNear(self);
            } else {
                data->work.charger.timer = 0;
                self->animation = 0;
                self->phase++;
            }
            if ((data->work.charger.status & MAMMOO_HIT) != 0) {
                self->turnSpeed = 112;
                self->velocity.z = 0;
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 2:
            if ((data->work.charger.status & MAMMOO_HIT) != 0) {
                self->turnSpeed = 112;
                self->velocity.z = 0;
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            } else {
                data->work.charger.timer++;
                if (30 <= data->work.charger.timer) {
                    Mammoo_JumpWhenPlayerNear(self);
                }
            }
            break;
    }
    floorResult = Mammoo_Variant0_StickToFloor(self, 2);
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 5;
        self->step = 5;
        ENTITY_RESET_PHASE(self);
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
    } else if (floorResult == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}
