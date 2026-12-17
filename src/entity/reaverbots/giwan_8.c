#include "entity.h"
#include "entity_views.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "giwan_kuruguru.h"
#include "giwan_movement.h"
#include "giwan_sight.h"
#include "player_struct.h"
#include "random.h"

/* 0x800EB00C */
void Giwan_AttackOrTurnFromWall(Actor *self)
{
    int flags;
    uint32_t actionChances;
    EntityPosition goal;
    GiwanData *data = GIWAN_DATA(self);
    if (self->phase == 0) {
        data->status |= GIWAN_ALERTED;
        flags = Giwan_CheckSeesPlayer(self, 768) & 0xf;
        if (flags != 0) {
            actionChances = 0xfd77;
            if ((unsigned)GetDistance3D(&self->position.coordinates, &g_player.position.coordinates) > 1000 ||
                flags < 2) {
                actionChances = 0x288;
            }
            if ((actionChances & 1u << (NEXT_RANDOM2() & 0xf)) == 0)
                goto turnAway;
        }
        if (data->hitCooldown == 0) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
            data->status |= GIWAN_SKIP_ATTACK_PAUSE;
            goto checkSight;
        }
    turnAway:
        flags = self->entityCollision;
        ENTITY_START_PHASE(self, 1);
        self->animation = 3;
        if (flags == 0) {
            flags = self->mapCollision;
        }
        goal.z.value = 0;
        goal.x.value = 0;
        if ((flags & 0x100) != 0) {
            goal.x.value = -0x1000000;
        }
        if ((flags & 0x200) != 0) {
            goal.x.value = 0x1000000;
        }
        if ((flags & 0x400) != 0) {
            goal.z.value = -0x1000000;
        }
        if ((flags & 0x800) != 0) {
            goal.z.value = 0x1000000;
        }
        goal.x.value += self->position.components.x.value;
        goal.z.value += self->position.components.z.value;
        if (ShortestAngleDelta12((int)self->rotation.heading, GetHeadingTo(&goal, &self->position.coordinates)) < 0) {
            self->turnSpeed = -32;
        } else {
            self->turnSpeed = 32;
        }
        data->modeData.mode = 2;
        data->lostSightTimer += 15;
    } else {
        self->rotation.heading += self->turnSpeed;
        if ((data->wallHits & GIWAN_HIT_WALL) == 0) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
checkSight:
    Giwan_CheckSightWhileChasing(self, 768);
}
