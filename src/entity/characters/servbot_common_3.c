#include "angles.h"
#include "carryable_actor_data.h"
#include "entity.h"
#include "entity_views.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_macros.h"
#include "player_struct.h"
#include "servbot_shooter_steps.h"

/* 0x800EB79C */
int Servbot_TakeDamageAndPickFall(Actor *self)
{
    int hitHeading;
    CarryableActorData *data = PIG_DATA(self);
    uint32_t hit = data->parentData.shooter.hit.flags;
    if ((hit & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -(hit & HIT_DAMAGE)) != 0) {
            data->headingData.heading = (short)data->parentData.shooter.hitDirection;
            hitHeading = data->headingData.heading;
            if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, hitHeading) + ANGLE_90) < ANGLE_180) {
                self->step = 6;
            } else {
                self->step = 7;
            }
            ENTITY_RESET_PHASE(self);
            data->shooterFlagsData.shooter.shooterPhase = 2;
            data->shooterFlagsData.shooter.shooterFlags |= SERVBOT_SHOOTER_KNOCKED_DOWN;
            PlaySoundAt((signed char)self->spawn.settings.spawnSetting + 0x220, &self->position.coordinates);
            return -1;
        }
        data->headingData.heading = (short)data->parentData.shooter.hitDirection;
    }
    return 0;
}

/* 0x800EC994 */
void Servbot_Common_WatchPlayer(Actor *self)
{
    EntityPosition *position;
    int turn;
    int turning;
    int offScreen;
    uint32_t heading;
    int distance3D;
    CarryableActorData *data = PIG_DATA(self);
    Player *player = &g_player;
    if (self->subPhase == 0) {
        self->animation = 0;
        ACTOR_DATA(self)->velocity.xy = 0;
        ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
        SetEyesFrame(self, 0);
        data->animationStartFrameData.animation.animationStartFrame = 32;
        data->moodData.behavior.mood = 1;
        data->moodData.behavior.startled = 0;
        data->moveHeadingData.stateTimer = 60;
        self->subPhase = 1;
    }
    heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    turn = ShortestAngleDelta12(self->rotation.heading, heading);
    if (turn + 128U > 256) {
        data->headingData.heading = (short)heading;
        self->animation = 1;
    } else {
        data->headingData.heading = self->rotation.heading;
    }
    turning = TurnEntityToward((EntityBody *)self, data->headingData.heading, 16);
    if (turning == 0) {
        self->animation = 0;
    }
    position = &self->position.coordinates;
    offScreen = IsOffScreenAndFar(position, 0);
    if (offScreen == 0) {
        data->moveHeadingData.stateTimer--;
        if (data->moveHeadingData.stateTimer == 0) {
            data->headingData.heading = 0;
            ENTITY_START_PHASE(self, 1);
        }
        distance3D = GetDistance3D(&player->position.coordinates, position);
        if ((uint32_t)distance3D < 1024) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
        }
    } else {
        data->moveHeadingData.stateTimer++;
        if (60 < data->moveHeadingData.stateTimer) {
            data->moveHeadingData.stateTimer = 60;
        }
    }
}
