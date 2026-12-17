#include "struct_copies.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drill_bon.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "models_misc.h"
#include "player_record.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800EDC98 */
void JagdKrabbe_LobShotAtPlayer(Actor *self)
{
    SceneObject *shell;
    PartPosition *body;
    Player *player;
    int random;
    EntityPosition target;
    JagdKrabbeData *data = (JagdKrabbeData *)&self->data;
    random = NEXT_RANDOM2();
    player = &g_player;
    shell = CreateStageObject();
    if (shell != 0) {
        body = GetModelPartPosition(self, 0);
        target.x.value = player->position.components.x.value;
        target.y.value = player->position.components.y.value + (random & 0x7f) * -0x10000;
        target.z.value = player->position.components.z.value;
        shell->flags = 1;
        shell->type = 7;
        shell->variant = 0;
        shell->spawnFlags |= 2;
        shell->position.components.x.parts.units = body->x;
        shell->position.components.y.parts.units = body->y;
        shell->position.components.z.parts.units = body->z;
        shell->velocity.x = 0;
        shell->velocity.y = (short)(CalcArcSpeedY(&shell->position.coordinates, &target, 768, 24, 0xffffffff));
        shell->velocity.z = -768;
        shell->acceleration.x = 0;
        shell->acceleration.y = 24;
        shell->acceleration.z = 0;
        shell->rotation.pitch = 0;
        shell->rotation.heading = ((random & 0x7f00) >> 8) + (data->battleData.battle.playerHeading) - 64;
        shell->rotation.roll = 0;
        shell->moveHeading = 64;
        shell->spawn.values.spawnValue = (uint16_t)data->battleData.battle.stats->reputationCost;
        shell->spawn.values.spawnValue2 = 0xffff;
    }
}

/* 0x800ED9C0 */
void JagdKrabbe_MoveWithBounce(Actor *self)
{
    JagdKrabbeData *data = (JagdKrabbeData *)&self->data;
    JagdKrabbeExtra *extra;
    int r;
    int mapHit;
    EntityPosition *position;
    EntityPosition testPoint;
    EntityRotation bounceAngles;
    int random;
    int collision;
    extra = data->battleData.battle.extra;
    r = GetEntityCollisionGroup(self->index);
    position = &self->position.coordinates;
    testPoint = *position;
    testPoint.y.value += self->velocity.y * 4096;
    mapHit = TestLineMapCollision(&testPoint, position, self->collisionShape, r);
    if (mapHit != 0) {
        QueueMapPieceHit(mapHit, 0x30200);
    }
    testPoint = *position;
    MovePositionAtHeading(position, extra->moveHeading, 0, 0, self->velocity.z << 4);
    mapHit = TestLineMapCollision(position, &testPoint, self->collisionShape, r);
    if (mapHit != 0) {
        QueueMapPieceHit(mapHit, 0x30200);
    }
    *position = testPoint;
    mapHit = TestEntityMapCollision((struct EntityBody *)self);
    if (mapHit < 0) {
        QueueMapPieceHit(mapHit, 0x30200);
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((data->battleData.battle.status & JAGD_KRABBE_BOUNCES_OFF_WALLS) != 0 &&
            (collision & COLLISION_WALL) != 0) {
            bounceAngles.pitch = 0;
            bounceAngles.heading = extra->moveHeading;
            bounceAngles.roll = 0;
            ReflectAnglesOnCollision(&bounceAngles, collision);
            if (0 == --extra->bouncesLeft) {
                random = NEXT_RANDOM2();
                extra->moveHeading = data->battleData.battle.playerHeading + (random & 0xff) - 128;
                extra->bouncesLeft = 3;
            } else {
                random = NEXT_RANDOM2();
                extra->moveHeading = bounceAngles.heading + (random & 0xff) - 128;
            }
        }
        if ((int)(0) > collision) {
            self->position.components.x.value = self->previousPosition.x.value;
            self->position.components.z.value = self->previousPosition.z.value;
            self->velocity.z = 0;
            self->velocity.x = 0;
            if ((signed char)self->airborne != 0) {
                self->airborne = 0;
                self->position.components.y.value = self->previousPosition.y.value;
                self->velocity.y = 0;
            }
        }
    }
}
