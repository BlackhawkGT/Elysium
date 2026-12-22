#include "angles.h"
#include "callbacks.h"
#include "camera.h"
#include "collision_shape.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_functions.h"
#include "math_macros.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_interaction.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sine_cosine_table.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800CF604 */
void RunPlayerMotion49Sequence(Player *player)
{
    int phase;
    phase = (signed char)player->throwPhase;
    switch (phase) {
        case 0:
            ClearPlayerActionFlags(player);
            player->upperBodyTurn = 0;
            player->upperBodyTurnTarget = 0;
            if ((player->carryFlags & 3) != 0) {
                player->secondaryAnimation = 73;
                player->secondaryPose = 2;
            }
            player->throwPhase++;
            break;
        case 1:
            if (player->secondaryAnimationEvents != 0) {
                player->carryFlags |= PLAYER_THROW_RELEASED;
                player->interactTarget = 0;
                player->throwPhase++;
                PlaySoundAtPlayer(SOUND_PLAYER_THROW);
                return;
            }
            break;
        case 2:
            player->carryFlags &= ~PLAYER_THROW_RELEASED;
            if (*(signed char *)&player->secondaryAnimationStatus == -1) {
                UpdateWeaponEnergyFlags(player);
                player->carryFlags = 0;
                if (player->action != 7 && player->action != 8) {
                    player->action = 0;
                    PLAYER_START_ACTION_STEP(player, 0);
                    return;
                }
                player->secondaryAnimation = player->animation;
                player->secondaryPose = player->animationPose;
                return;
            }
            break;
    }
}

/* 0x800CF854 */
uint32_t TryPlayerLiftEntity(void *entity, int anim)
{
    Player *player = &g_player;
    if (*(signed char *)&player->airborne != 0)
        return 0;
    if ((player->interactTarget & INTERACT_ENTITY_MASK) == ((uintptr_t)entity & INTERACT_ENTITY_MASK) &&
        ((player->interactTarget >> 24) & (INTERACT_LIFT >> 24))) {
        if (anim != 0x80) {
            player->liftJumpBoost = (uint8_t)anim;
            player->action = PLAYER_ACTION_LIFT;
            PLAYER_DATA(player)->action.state.halfword = 0;
        }
        return 1;
    }
    return 0;
}

/* 0x800CF8BC */
void PlaceLiftedEntity(EntityBody *entity, int side, int height, int forward)
{
    Player *player = &g_player;
    int sine;
    int cosine;
    int dx;
    int dz;
    sine = rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2];
    cosine = *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1);
    if (player->action == 16) {
        dx = ((side * cosine + forward * sine) * (12 - (signed char)player->animationPose) / 12) << 4;
        /* The original adds side here instead of multiplying it by the sine. */
        dz = ((side + sine + forward * cosine) * (12 - (signed char)player->animationPose) / 12) << 4;
    } else {
        dx = 0;
        dz = 0;
    }
    entity->position.components.x.value =
        (player->partPositions[4].x + player->partPositions[7].x << (15 - g_mapScaleShift)) + dx;
    entity->position.components.y.value =
        (player->partPositions[4].y + player->partPositions[7].y << (15 - g_mapScaleShift)) -
        (entity->collisionShape->maxY << 15) + (height << 16);
    entity->position.components.z.value =
        (player->partPositions[4].z + player->partPositions[7].z << (15 - g_mapScaleShift)) + dz;
    entity->rotation.heading = player->rotation.heading - player->rotationOffset.heading;
}

/* 0x800CFC54 */
void PlacePlayerRelativeToModel(Model *model, int keepHeading, int side, int height, int forward)
{
    Player *player = &g_player;
    int sine;
    int cosine;
    if (keepHeading != 0) {
        model->rotation.heading = player->rotation.heading - player->rotationOffset.heading;
    } else {
        player->rotation.heading = (model->rotation.heading + ANGLE_180) & ANGLE_MASK;
    }
    sine = rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2];
    cosine = (rcossin_tbl + 1)[(player->rotation.heading & ANGLE_MASK) * 2];
    player->position.components.x.value = model->position.components.x.value + ((side * cosine + forward * sine) << 4);
    player->position.components.y.value = model->position.components.y.value + ((height + 180) << 16);
    /* The original adds side here instead of multiplying it by the sine. */
    player->position.components.z.value = model->position.components.z.value + ((side + sine + forward * cosine) << 4);
}

/* 0x800CF77C */
void SetEntityPrevPositionToPlayer(EntityBody *entity)
{
    Player *player = &g_player;
    short playerRight = player->collisionShape->maxX;
    short entityRight = entity->collisionShape->maxX;
    int offsetX;
    int offsetZ;

    if (playerRight < entityRight || player->collisionShape->maxZ < entity->collisionShape->maxZ) {
        offsetX = (entityRight - playerRight) << 16;
        entity->previousPosition.x.value = player->position.coordinates.x.value +
                                           ((player->rotation.heading & ANGLE_MASK) >= ANGLE_180 ? -offsetX : offsetX);
        offsetZ = (entity->collisionShape->maxZ - player->collisionShape->maxZ) << 16;
        entity->previousPosition.z.value =
            player->position.coordinates.z.value +
            (((player->rotation.heading - ANGLE_90) & ANGLE_MASK) >= ANGLE_180 ? offsetZ : -offsetZ);
    } else {
        entity->previousPosition.x.value = player->position.coordinates.x.value;
        entity->previousPosition.z.value = player->position.coordinates.z.value;
    }
    entity->previousPosition.y.value = entity->position.coordinates.y.value;
}

/* 0x800CFD20 */
unsigned int SnapPlayerToActorIfNear(Actor *actor, int range, int fromStart)
{
    Player *player = &g_player;
    if ((signed char)player->airborne != 0)
        return 0;
    if (player->position.components.x.parts.units - actor->position.components.x.parts.units >= 0
            ? player->position.components.x.parts.units - actor->position.components.x.parts.units < range
            : actor->position.components.x.parts.units - player->position.components.x.parts.units < range) {
        if (player->position.components.y.parts.units - actor->position.components.y.parts.units >= 0
                ? player->position.components.y.parts.units - actor->position.components.y.parts.units < range
                : actor->position.components.y.parts.units - player->position.components.y.parts.units < range) {
            if (player->position.components.z.parts.units - actor->position.components.z.parts.units >= 0
                    ? player->position.components.z.parts.units - actor->position.components.z.parts.units < range
                    : actor->position.components.z.parts.units - player->position.components.z.parts.units < range) {
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.coordinates = actor->position.coordinates;
                player->action = 17;
                if (fromStart != 0)
                    PLAYER_DATA(player)->action.state.halfword = 0;
                else
                    PLAYER_DATA(player)->action.state.halfword = 3;
                return 1;
            }
        }
    }
    return 0;
}

/* 0x800CFA38 */
uint32_t TryPlayerInteractWithModel(Model *model)
{
    Player *player = &g_player;
    CollisionCylinder *box;
    uint32_t angleIndex;
    int x, z;
    int cosine, sine;
    int distance;
    int action;
    if (ClassifyPlayerMotionFlags(player) == 0) {
        action = player->action;
        if ((player->interactTarget & INTERACT_ENTITY_MASK) == ((uintptr_t)model & INTERACT_ENTITY_MASK) &&
            ((player->interactTarget >> 24) & (INTERACT_HANG >> 24)) != 0) {
            if ((player->mapCollision & (COLLISION_WALL | COLLISION_FLOOR | COLLISION_CEILING)) == 0) {
                if (action == 11) {
                    return 2;
                }
            } else {
                player->interactTarget = 0;
            }
        } else if ((action == 7 || action == 8 || action == 9) && (signed char)player->airborne == 1) {
            angleIndex = (model->rotation.heading & ANGLE_MASK) * 2;
            box = model->extraCollisionShapes;
            x = box->x;
            cosine = (rcossin_tbl + 1)[angleIndex];
            z = box->z;
            sine = rcossin_tbl[angleIndex];
            distance = ABS(player->position.components.x.parts.units - model->position.components.x.parts.units -
                           (x * cosine >> 12) - (z * sine >> 12));
            if (distance <= box->radius) {
                distance = ABS(player->position.components.z.parts.units - model->position.components.z.parts.units -
                               (x * sine >> 12) - (z * cosine >> 12));
                if (distance <= box->radius) {
                    distance = player->position.components.y.parts.units - model->position.components.y.parts.units +
                               box->y - 180;
                    if (distance >= box->minY && distance <= box->maxY) {
                        SetCameraMode(1);
                        player->rotation.heading -= player->rotationOffset.heading;
                        player->rotationOffset.heading = 0;
                        player->interactTarget = ((uintptr_t)model & INTERACT_ENTITY_MASK) | INTERACT_HANG;
                        player->turnQuarter = 0;
                        player->action = 11;
                        PLAYER_START_ACTION_STEP(player, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/* 0x800CFE24 */
int HoldPlayerUntilMashedFree(Actor *self, short *mashesLeft, int hidePlayer)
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
