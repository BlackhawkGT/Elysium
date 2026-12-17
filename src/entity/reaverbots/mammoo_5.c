#include "ps1_libc.h"
#include "angles.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "mammoo.h"
#include "mammoo_pits_steps.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map_work_view.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "sound_names.h"

/* 0x800EF38C */
void Mammoo_CalincaRuinsPits_WalkOutOfCorner(Actor *self)
{
    int turnLeft;
    uint32_t centerHeading;
    int centerTurnLeft;
    int result;
    MammooData *data = (MammooData *)&self->data;
    switch (self->phase) {
        case 0:
            result = Mammoo_PickHeadingByPosition(self);
            if (result < 0) {
                self->phase = 3;
            } else {
                self->animation = 9;
                self->turnSpeed = 64;
                data->work.pits.goalHeading = (short)result;
                self->phase++;
            }
            break;
        case 1:
            turnLeft =
                TurnEntityToward((struct EntityBody *)self, (int)data->work.pits.goalHeading, (int)self->turnSpeed);
            if (turnLeft == 0) {
                self->velocity.z = -512;
                self->animation = 1;
                self->phase++;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            result = Mammoo_PickHeadingByPosition(self);
            if (result < 0) {
                self->phase++;
            }
            break;
        case 3:
            centerHeading = GetMammooHeadingToCenter(self);
            if (0 <= (int)centerHeading) {
                self->phase++;
                data->work.pits.goalHeading = (short)centerHeading;
                self->animation = 9;
                self->turnSpeed = 64;
                break;
            }
            self->animation = 6;
            self->step = 5;
            ENTITY_RESET_PHASE(self);
            break;
        case 4:
            centerTurnLeft =
                TurnEntityToward((struct EntityBody *)self, (int)data->work.pits.goalHeading, (int)self->turnSpeed);
            if (centerTurnLeft == 0) {
                self->velocity.z = -512;
                self->animation = 1;
                self->phase++;
                result = rand();
                data->work.home.y = ((uint16_t)result & 0x1f) + 30;
            }
            break;
        case 5:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            data->work.home.y--;
            if (data->work.home.y != 0)
                break;
            self->animation = 6;
            self->step = 5;
            ENTITY_RESET_PHASE(self);
    }
    result = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (result == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
    } else if (result == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF5CC */
void Mammoo_CalincaRuinsPits_SkidToStop(Actor *self)
{
    uint32_t waypointHeading;
    int turnLeft;
    int speed;
    int floorResult;
    MammooData *data = (MammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->acceleration.z = 24;
            self->phase++;
            data->work.pits.status &= ~(MAMMOO_CHARGING | MAMMOO_HIT);
            PlaySoundAt(SOUND_MAMMOO_SKID, &self->position.coordinates);
        case 1:
            speed = self->velocity.z;
            speed += self->acceleration.z;
            if (0 <= speed) {
                speed = 0;
                self->animation = 7;
                self->phase++;
            }
            self->velocity.z = (short)speed;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, speed);
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            if (Mammoo_PickClosestTarget(self, 384, 768) == 0) {
                if ((data->work.pits.status & MAMMOO_LEAP_NEXT) != 0) {
                    data->work.pits.status &= ~MAMMOO_LEAP_NEXT;
                    Mammoo_CalincaRuinsPits_ChooseHeadingOrLeap(self);
                } else {
                    data->work.home.y = 0;
                    self->animation = 0;
                    self->phase++;
                }
                Mammoo_CalincaRuinsPits_PickWaypointHeading(self, 384);
                break;
            }
            self->phase = 4;
            self->animation = 0;
            data->work.home.y = 50;
            break;
        case 3:
            if ((data->work.pits.status & MAMMOO_HIT) != 0) {
                waypointHeading = Mammoo_CalincaRuinsPits_PickWaypointHeading(self, 384);
                if (waypointHeading != 0)
                    break;
                self->phase = 4;
                self->animation = 0;
                data->work.home.y = 50;
            } else {
                data->work.home.y++;
                if (30 <= data->work.home.y) {
                    Mammoo_CalincaRuinsPits_ChooseHeadingOrLeap(self);
                }
            }
            break;
        case 4:
            self->phase++;
        case 5:
            turnLeft =
                TurnEntityToward((struct EntityBody *)self, (int)data->work.pits.goalHeading, (int)self->turnSpeed);
            if (turnLeft == 0) {
                self->velocity.z = -512;
                self->animation = 0;
                self->step = 12;
                ENTITY_RESET_PHASE(self);
            }
        default:
            break;
    }
    floorResult = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
    } else if (floorResult == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EEC28 */
void Mammoo_CalincaRuinsPits_ChargeAtPlayer(Actor *self)
{
    short headingToPlayer;
    int floorResult;
    MammooData *data = (MammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 4;
            data->work.pits.status |= MAMMOO_CHARGING;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                data->work.pits.goalHeading = headingToPlayer;
                if ((uint16_t)(headingToPlayer - self->rotation.heading) + 64 < 128) {
                    self->velocity.z = -960;
                    self->animation = 2;
                    PlaySoundAt(SOUND_MAMMOO_CHARGE, &self->position.coordinates);
                    self->phase += 2;
                } else {
                    TurnEntityToward((struct EntityBody *)self, headingToPlayer, self->turnSpeed);
                    self->animation = 10;
                    self->phase++;
                }
            }
            break;
        case 2:
            data->work.pits.goalHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            if ((uint32_t)(TurnEntityToward((struct EntityBody *)self, data->work.pits.goalHeading, self->turnSpeed) +
                           self->turnSpeed) < (uint32_t)(self->turnSpeed * 2)) {
                self->velocity.z = -960;
                self->animation = 2;
                PlaySoundAt(SOUND_MAMMOO_CHARGE, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 3;
                self->phase++;
            }
            break;
        case 4:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (Mammoo_PickClosestTarget(self, 384, 1792) == 0) {
                if (CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560) ==
                    1) {
                    data->work.home.y = 0;
                    self->phase++;
                }
                break;
            }
            self->animation = 6;
            self->step = 5;
            ENTITY_RESET_PHASE(self);
            break;
        case 5:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (Mammoo_PickClosestTarget(self, 384, 1792) == 0 && ++data->work.home.y != 30) {
                break;
            }
            self->animation = 6;
            self->step = 5;
            ENTITY_RESET_PHASE(self);
            break;
    }
    floorResult = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (FindEntityInNearbyCells((EntityBody *)self, &data->work.pits.nearbyLink, 1) != 0) {
        self->turnSpeed = 112;
        self->velocity.z = 0;
        self->step = 10;
        ENTITY_RESET_PHASE(self);
    }
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        ENTITY_RESET_PHASE(self);
        if (CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560) == 1) {
            self->step = 3;
        } else {
            self->step = 8;
        }
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (floorResult == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EE390 */
void Mammoo_Variant0_TurnAndWander(Actor *self)
{
    int floorResult;
    int turnAmount;
    int goalHeading;
    MammooData *data = (MammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 8;
            turnAmount = (NEXT_RANDOM2() & 0x3ff) + 512;
            goalHeading = data->work.charger.goalHeading;
            turnAmount = (turnAmount & 1) == 0 ? goalHeading - turnAmount : goalHeading + turnAmount;
            data->work.charger.goalHeading = turnAmount & ANGLE_MASK;
            self->phase++;
            break;
        case 1:
            if ((data->work.charger.status & MAMMOO_HIT) != 0) {
                self->turnSpeed = 112;
                self->velocity.z = 0;
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
            if ((uint32_t)(TurnEntityToward((struct EntityBody *)self, data->work.charger.goalHeading,
                                            self->turnSpeed) +
                           self->turnSpeed) < (uint32_t)(self->turnSpeed * 2)) {
                data->work.charger.timer = 0;
                self->velocity.z = -512;
                self->animation = 2;
                self->phase++;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (++data->work.charger.timer == 60 || (data->work.charger.status & MAMMOO_HIT) != 0) {
                self->velocity.z = -160;
                self->animation = 3;
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    floorResult = Mammoo_Variant0_StickToFloor(self, 2);
    if (FindEntityInNearbyCells((EntityBody *)self, &data->work.pits.goalHeading, 1) != 0) {
        self->turnSpeed = 112;
        self->velocity.z = 0;
        self->step = 12;
        ENTITY_RESET_PHASE(self);
    }
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 5;
        self->step = 5;
        ENTITY_RESET_PHASE(self);
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (floorResult == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EE5C8 */
void Mammoo_Variant0_ChargeAtPlayer(Actor *self)
{
    short headingToPlayer;
    int floorResult;
    MammooData *data = (MammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 6;
            data->work.charger.status |= MAMMOO_CHARGING;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                data->work.charger.goalHeading = headingToPlayer;
                if ((uint16_t)(headingToPlayer - self->rotation.heading) + 64 < 128) {
                    self->velocity.z = -960;
                    self->animation = 14;
                    PlaySoundAt(SOUND_MAMMOO_CHARGE, &self->position.coordinates);
                    self->phase += 2;
                } else {
                    TurnEntityToward((struct EntityBody *)self, headingToPlayer, self->turnSpeed);
                    self->animation = 9;
                    self->phase++;
                }
            }
            break;
        case 2:
            data->work.charger.goalHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            if ((uint32_t)(TurnEntityToward((struct EntityBody *)self, data->work.charger.goalHeading,
                                            self->turnSpeed) +
                           self->turnSpeed) < (uint32_t)(self->turnSpeed * 2)) {
                self->velocity.z = -960;
                self->animation = 14;
                PlaySoundAt(SOUND_MAMMOO_CHARGE, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 1;
                self->phase++;
            }
            break;
        case 4:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560) == 1) {
                data->work.charger.timer = 0;
                self->phase++;
            }
            break;
        case 5:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (++data->work.charger.timer == 30) {
                self->velocity.z = -160;
                self->animation = 3;
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    floorResult = Mammoo_Variant0_StickToFloor(self, 2);
    if (FindEntityInNearbyCells((EntityBody *)self, &data->work.pits.goalHeading, 1) != 0) {
        self->turnSpeed = 112;
        self->velocity.z = 0;
        self->step = 12;
        ENTITY_RESET_PHASE(self);
    }
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 5;
        ENTITY_RESET_PHASE(self);
        if (CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560) == 1) {
            self->step = 5;
        } else {
            self->step = 10;
        }
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (floorResult == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF034 */
void Mammoo_Variant0_TurnAroundAndRun(Actor *self)
{
    int turnLeft;
    int result;
    int turnAmount;
    int heading;
    int16_t goalHeading;
    MammooData *data = MAMMOO_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 6;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 9;
                turnAmount = (NEXT_RANDOM2() & 0xff) + 896;
                heading = self->rotation.heading;
                if (((g_randomSeed >> 8) & 1) == 0) {
                    goalHeading = heading - turnAmount;
                } else {
                    goalHeading = heading + turnAmount;
                }
                data->work.charger.goalHeading = goalHeading & ANGLE_MASK;
                self->phase++;
            }
            break;
        case 2:
            turnLeft = TurnEntityToward((struct EntityBody *)self, data->work.charger.goalHeading, self->turnSpeed);
            if ((uint32_t)(turnLeft + self->turnSpeed) < (uint32_t)(self->turnSpeed * 2)) {
                data->work.charger.timer = 0;
                self->animation = 1;
                self->velocity.z = -960;
                self->phase++;
            }
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            data->work.charger.timer++;
            if (data->work.charger.timer == 20) {
                data->work.charger.status |= MAMMOO_LEAP_NEXT;
                self->velocity.z = -160;
                self->animation = 3;
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
    }
    result = Mammoo_Variant0_StickToFloor(self, 2);
    if (result == 2) {
        self->velocity.z = 256;
        self->animation = 5;
        ENTITY_RESET_PHASE(self);
        result = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560);
        if (result == 1) {
            self->step = 5;
        } else {
            self->step = 10;
        }
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
    } else if (result == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EFD2C */
void Mammoo_CalincaRuinsPits_TurnAroundAndRun(Actor *self)
{
    short turnRate;
    int turnLeft;
    int result;
    int turnAmount;
    MammooData *data = (MammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 4;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 10;
                NEXT_RANDOM2();
                turnAmount = (g_randomSeed & 0xff) + 896;
                data->work.pits.goalHeading =
                    self->rotation.heading + (((g_randomSeed >> 8) & 1) ? turnAmount : -turnAmount) & ANGLE_MASK;
                self->phase++;
            }
            break;
        case 2:
            turnLeft =
                TurnEntityToward((struct EntityBody *)self, (int)data->work.pits.goalHeading, (int)self->turnSpeed);
            turnRate = self->turnSpeed;
            if ((uint32_t)(turnLeft + turnRate) < (uint32_t)(turnRate * 2)) {
                data->work.home.y = 0;
                self->animation = 3;
                self->velocity.z = -960;
                self->phase++;
            }
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            data->work.home.y++;
            if (data->work.home.y == 20) {
                data->work.pits.status |= MAMMOO_LEAP_NEXT;
                self->animation = 6;
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
    }
    result = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (result == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        ENTITY_RESET_PHASE(self);
        result = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560);
        if (result == 1) {
            self->step = 3;
        } else {
            self->step = 8;
        }
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
    } else if (result == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}
