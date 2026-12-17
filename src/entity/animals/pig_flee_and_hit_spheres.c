#include "frame_counter.h"
#include "angles.h"
#include "carryable_actor_data.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_collision_ahead.h"
#include "pig_flee.h"
#include "random.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "hit_record.h"
#include "menu_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "sera.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800F05C4 */
signed char g_pigRunTimes[16] = {
    30, 15, 30, 45, 30, 15, 30, 45, 15, 30, 45, 30, 15, 30, 45, 30,
};

/* 0x800E9CBC */
void Pig_FleeFromPlayer(Actor *self)
{
    CarryableActorData *data;
    int heading;
    int remainingTurn;
    int playerHeading;
    int openSides;
    uint32_t random;
    Unit *spawned;

    data = (CarryableActorData *)&self->data;
    if (self->variant == 2) {
        self->step = 0;
        self->phase = 0;
        return;
    }

    switch (self->phase) {
        case 0:
            self->velocity.z = -960;
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->acceleration.z = -40;
            self->animation = 1;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            NEXT_RANDOM2();
            data->timerData.timer = g_pigRunTimes[g_randomSeed & 0xf];
            if (self->subPhase != 0) {
                self->phase = 2;
            } else {
                self->phase = 1;
            }
            self->subPhase = 0;
            break;
        case 1:
            playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            heading = playerHeading + ANGLE_180;
            random = NEXT_RANDOM_SEED2(g_randomSeed);
            g_randomSeed = random;
            data->headingData.bytes.action = random & 7;
            if ((random & 6) == 0) {
                data->moveHeadingData.moveHeading = heading;
            } else if (random & 1) {
                data->moveHeadingData.moveHeading = playerHeading + ANGLE_180 - ANGLE_45;
            } else {
                data->moveHeadingData.moveHeading = playerHeading + ANGLE_180 + ANGLE_45;
            }
            self->phase = 4;
            break;
        case 2:
            random = NEXT_RANDOM_SEED2(g_randomSeed);
            g_randomSeed = random;
            data->headingData.bytes.action = random & 7;
            if ((random & 6) == 0) {
                data->moveHeadingData.moveHeading = self->rotation.heading;
            } else if (random & 1) {
                data->moveHeadingData.moveHeading = self->rotation.heading - ANGLE_45;
            } else {
                data->moveHeadingData.moveHeading = self->rotation.heading + ANGLE_45;
            }
            self->phase = 4;
            self->subPhase = 1;
            break;
        case 4:
            remainingTurn = TurnEntityTowardNoSnap((struct EntityBody *)self, data->moveHeadingData.moveHeading, 32);
            if (remainingTurn < 0) {
                remainingTurn = -remainingTurn;
            }
            if (remainingTurn < 32) {
                self->velocity.z = -640;
                self->phase = 7;
            }
            break;
        case 5:
            heading = data->moveHeadingData.moveHeading;
            remainingTurn = TurnEntityTowardNoSnap((struct EntityBody *)self, heading, 128);
            if (remainingTurn < 0) {
                remainingTurn = -remainingTurn;
            }
            if (remainingTurn < 128) {
                self->velocity.z = -640;
                self->phase = 7;
            }
            break;
        case 7:
            if ((self->mapCollision & COLLISION_WALL) != 0) {
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) + ANGLE_180;
                NEXT_RANDOM2();
                data->headingData.bytes.action = 1 << (g_randomSeed & 3);
                self->phase = 4;
                openSides = 0;
                if ((TestMoveAhead(self, self->rotation.heading + ANGLE_45, 48) & 0xf00) == 0) {
                    openSides = 1;
                }
                if ((TestMoveAhead(self, self->rotation.heading, 48) & 0xf00) == 0) {
                    openSides |= 2;
                }
                if ((TestMoveAhead(self, self->rotation.heading - ANGLE_45, 48) & 0xf00) == 0) {
                    openSides |= 4;
                }
                if (openSides != 0) {
                    if (openSides == 5) {
                        self->rotation.heading += ANGLE_180;
                        self->velocity.y = -512;
                        self->velocity.z = -256;
                        self->airborne = 1;
                        data->moveHeadingData.moveHeading = self->rotation.heading;
                        self->animation = 8;
                        data->animationStartFrameData.animation.animationStartFrame = 0;
                        self->state = 1;
                        self->step = openSides;
                        self->phase = 1;
                    } else if (openSides & 1) {
                        heading = self->rotation.heading + 768;
                    } else if (openSides & 4) {
                        heading = self->rotation.heading - 768;
                    }
                } else {
                    heading = self->rotation.heading + ((data->headingData.bytes.action & 4) ? 1792 : -1792);
                    self->velocity.z = -80;
                    self->phase = 5;
                    data->timerData.timer = 1;
                }
                data->moveHeadingData.moveHeading = heading;
            } else {
                if (data->timerData.timer-- == 0) {
                    NEXT_RANDOM2();
                    data->timerData.timer = g_pigRunTimes[g_randomSeed & 0xf];
                    self->phase = 2;
                }
                if (self->subPhase != 0 &&
                    GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) > 3072) {
                    self->phase = 10;
                }
            }
            break;
        case 10:
            self->velocity.z -= self->acceleration.z;
            if (self->velocity.z >= -32) {
                self->velocity.z = -32;
                data->moveHeadingData.moveHeading = NEXT_RANDOM2() & ANGLE_MASK;
                self->phase++;
            }
            break;
        case 11:
            remainingTurn = TurnEntityTowardNoSnap((struct EntityBody *)self, data->moveHeadingData.moveHeading, 128);
            if (remainingTurn < 0) {
                remainingTurn = -remainingTurn;
            }
            if (remainingTurn < 128) {
                self->step = 0;
                self->phase = 0;
            }
            break;
    }
    if ((g_frameCounter & 0xf) == 0) {
        NEXT_RANDOM2();
        if (g_randomSeed & 1) {
            PlaySoundAt(SOUND_PIG_FLEEING, &self->position.coordinates);
        }
    }
    switch (self->phase) {
        case 1:
        case 2:
        case 4:
        case 10:
            if (g_frameCounter & 1) {
                spawned = CreateCommonUnit();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 0;
                    spawned->variant = 3;
                    spawned->spawnFlags |= 5;
                    spawned->position.x = self->position.components.x.parts.units;
                    spawned->position.y = self->position.components.y.parts.units;
                    spawned->position.z = self->position.components.z.parts.units;
                    spawned->spawn.values.spawnValue = 0x40;
                }
            }
            break;
    }
    self->rotation.heading &= ANGLE_MASK;
    data->moveHeadingData.moveHeading &= ANGLE_MASK;
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
}

/* 0x800EADC4 */
void Pig_SetHitSpheres(Actor *self)
{
    EntityStats *stats;
    PartPosition *partPosition;
    uint32_t bodyFlags;
    uint32_t sphereHeader;
    uint32_t strengthFlags;
    uint32_t bodySphereKind;
    uint32_t attackKind;
    CarryableActorData *data;
    bodySphereKind = 0;
    data = (CarryableActorData *)&self->data;
    attackKind = 0x40000;
    data->parentData.collision.hit.x = self->previousPosition.x.parts.units;
    data->parentData.collision.hit.z = self->previousPosition.z.parts.units;
    data->parentData.collision.hit.flags = 0;
    if (self->variant == 2) {
        attackKind = 0xc0000;
        bodySphereKind = 0x80000;
    }
    if ((data->headingData.bytes.status & PIG_UNSEEN) != 0) {
        if (CheckOutsideViewOrRange((struct EntityBody *)&g_player, (struct EntityBody *)self, 512, 3072) == 0) {
            data->headingData.bytes.status &= ~PIG_UNSEEN;
        } else {
            bodySphereKind |= 0x80000;
        }
    }
    if ((data->headingData.bytes.status & PIG_NO_HIT_SPHERE) == 0) {
        stats = g_entityStats[self->type];
        if ((data->headingData.bytes.status & PIG_HURTS_ON_TOUCH) == 0) {
            partPosition = GetModelPartPosition(self, 0);
            sphereHeader = (uint32_t)self->index << 24;
            bodyFlags = bodySphereKind | HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY;
            sphereHeader |= bodyFlags;
            strengthFlags = (uint32_t)stats->hitStrength << 9;
            strengthFlags |= HIT_RECORD_ATTACKER_DIRECTION;
            AddHitSphere(&partPosition->x, &data->parentData.collision.hit, sphereHeader | strengthFlags | 0xa,
                         HIT_BODY);
        } else {
            AddHitSphere(&GetModelPartPosition(self, 0)->x, &data->parentData.collision.hit,
                         self->index << 24 | (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0x20000a),
                         attackKind | stats->stunDamage);
        }
    }
}
