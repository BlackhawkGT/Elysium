#include "audio_listener.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machines_small.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "shoebafun.h"
#include "shoebafun_steps.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F0A04 */
void Shoebafun_Init(Actor *self, ShoebafunData *data)
{
    uint16_t coordinate;
    int modelAttached;
    int16_t coordinateZ;
    modelAttached = AttachEntityModelVariant(self, &self->statsRow);
    if (modelAttached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = &g_shoebafunCollisionShape;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->scale.x = 0;
    self->scale.y = 0;
    self->scale.z = 0;
    self->animation = 0;
    self->animationPose = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->flags &= ~ENTITY_VISIBLE;
    coordinate = self->previousPosition.x.parts.units;
    data->hit.x = coordinate;
    coordinateZ = self->previousPosition.z.parts.units;
    coordinate = coordinateZ;
    data->hit.flags = 0;
    data->hit.z = coordinate;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F11D8 */
void Shoebafun_SinkIntoGround(Actor *self, ShoebafunData *data)
{
    if (self->phase == 0) {
        data->timer = 16;
        self->phase++;
    }
    data->timer--;
    if (data->timer == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    self->scale.y = (uint16_t)data->timer * 32 + 16;
    self->scale.z = (uint16_t)data->timer * 32 + 16;
}

/* 0x800F0AF0 */
void Shoebafun_WaitForPlayer(Actor *self)
{
    int playerSnapped;
    uint16_t heading;
    Player *player = &g_player;
    if (self->phase == 0) {
        self->animation = 0;
        self->animationPose = 0;
        self->flags &= ~ENTITY_VISIBLE;
        self->scale.x = 0;
        self->scale.y = 0;
        self->scale.z = 0;
        self->phase++;
        return;
    }
    playerSnapped = SnapPlayerToActorIfNear(self, 64, 1);
    if (playerSnapped != 0) {
        PlaySoundAt(SOUND_SHOEBAFUN_GRAB, &self->position.coordinates);
        heading = player->rotation.heading;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        self->rotation.heading = heading;
    }
}

/* 0x800CFE24 */
int Shoebafun_HoldPlayerUntilMashedFree(Actor *self, short *mashesLeft, int hidePlayer)
{
    Player *player = &g_player;
    player->position = self->position;
    if (((player->forwardButton | player->backButton | (player->turnLeftButton | player->turnRightButton) |
          player->jumpButton) &
         player->buttonsPressed) != 0 &&
        mashesLeft != 0) {
        if (--*mashesLeft == 0) {
            SetPlayerMotionSequences(player, 0, 0);
            player->appliedTint = 0;
            player->action = 0;
            PLAYER_START_ACTION_STEP(player, 0);
            return 1;
        }
        if (hidePlayer != 0) {
            player->hiddenParts = 0x7ffc;
        }
        return 0;
    }
    if (hidePlayer != 0) {
        player->hiddenParts = 0x7ffc;
    }
    return 0;
}

/* 0x800F0AB4 */
void Shoebafun_RunStep(Actor *self, ShoebafunData *data)
{
    g_shoebafunTrapSteps[self->step](self, data);
}

/* 0x800F11B4 */
void Shoebafun_ReleasePlayer(Actor *self)
{
    if ((signed char)self->animationStatus == -1) {
        self->scale.x = 0;
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0D5C */
void Shoebafun_TryToCatchPlayer(Actor *self)
{
    Player *player = &g_player;
    if (self->phase == 0) {
        if (player->action == 0xe || player->action == 0xf) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        } else if (player->action != 0x11) {
            self->phase++;
        }
    } else if (SnapPlayerToActorIfNear(self, 64, 0) != 0) {
        self->animation = 1;
        self->animationPose = 0;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    } else if ((signed char)player->airborne == 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0B90 */
void Shoebafun_RiseFromGround(Actor *self, ShoebafunData *data)
{
    Unit *particle;
    Player *player = &g_player;
    if (self->phase == 0) {
        self->flags |= ENTITY_VISIBLE;
        data->timer = 16;
        self->phase++;
    }
    data->timer--;
    if (data->timer == 0) {
        if (player->action == 0x11) {
            player->actionStep++;
            self->animation = 1;
            self->animationPose = 0;
            self->step = 3;
        } else {
            self->step = 2;
        }
        ENTITY_RESET_PHASE(self);
    }
    particle = CreateStageUnit();
    if (particle != 0) {
        particle->flags = 1;
        particle->type = 0x14;
        particle->spawnFlags |= 6;
        particle->variant = 0;
        particle->position.x =
            ((short)*(rcossin_tbl + (NEXT_RANDOM2() & 0xfff) * 2 + 1) >> 6) + self->position.components.x.parts.units;
        particle->position.y = self->position.components.y.parts.units - (NEXT_RANDOM2() & 0x7f);
        particle->position.z =
            ((short)rcossin_tbl[(NEXT_RANDOM2() & 0xfff) * 2] >> 6) + self->position.components.z.parts.units;
    }
    self->scale.y = 528 - (uint16_t)data->timer * 32;
    self->scale.z = 528 - (uint16_t)data->timer * 32;
}

CollisionShape g_shoebafunCollisionShape = { -48, 48, -96, 0, -48, 48 };
