#include "collision_probe.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "collision_state.h"
#include "collision_resolution.h"
#include "player.h"

/* 0x800B89CC */
void QueueCollisionProbe(void *object, int16_t kind, int16_t argument, uint32_t contactDamage)
{
    EntityBody *body = object;
    if (body->flags & (ENTITY_ACTIVE | ENTITY_VISIBLE)) {
        g_collisionProbeWrite->entity = object;
        g_collisionProbeWrite->kind = kind;
        g_collisionProbeWrite->argument = argument;
        g_collisionProbeWrite->contactDamage = contactDamage;
        HookPlatform(object, kind); /* frame interpolation */
        g_collisionProbeWrite++;
    }
    body->touchedEntity = 0;
}

/* 0x800B8A08 */
void QueueCollisionBody(void *object)
{
    EntityBody **write;
    if (((EntityBody *)object)->flags & (ENTITY_ACTIVE | ENTITY_VISIBLE)) {
        write = g_collisionBodyWrite;
        *write = object;
        g_collisionBodyWrite = write + 1;
    }
    ((EntityBody *)object)->entityCollision = 0;
}

/* 0x800BB028 */
void LoadVisitedMapCells(int useTemplate)
{
    if (useTemplate == 0) {
        ZeroWordRange(g_collisionWorkspace, g_visitedMapCellsEnd);
    } else {
        Copy32ByteUnits(g_savedVisitedMapCells, g_collisionWorkspace, 48);
    }
}

/* 0x800BB074 */
void ResetHud(void)
{
    g_hudState.unused[0] = 0;
    g_hudState.unused[1] = 0;
    g_lifeGaugeFrame = 0;
    ResetGauges();
    g_dangerWarning = 0;
}

/* 0x800B8A38 */
void ResolveCollisionContacts(void)
{
    EntityBody **body;
    CollisionProbe *probe;
    uint32_t contact;
    int count;
    int kind;
    int argument;
    uint32_t contactDamage;

    count = 0;
    body = g_collisionBodyQueue;
    while (body != g_collisionBodyWrite) {
        contact = 0;
        probe = g_collisionProbeQueue;
        while (probe != g_collisionProbeWrite) {
            contact = 0;
            if (probe->entity == *body) {
                probe++;
                continue;
            }
            kind = probe->kind;
            argument = probe->argument;
            contactDamage = probe->contactDamage;
            switch (kind) {
                case 0:
                    contact = TestCollisionPair(probe->entity, *body, argument, 0);
                    break;
                case 1:
                    contact =
                        ResolveEntityPlatformCollision(probe->entity, *body, probe->entity, argument, contactDamage, 0);
                    break;
                case 2:
                    contact = TestCollisionPair(probe->entity, *body, argument, 1);
                    break;
                case 3:
                    contact =
                        ResolveEntityPlatformCollision(probe->entity, *body, probe->entity, argument, contactDamage, 1);
                    break;
                default:
                    contact = 0;
                    break;
            }
            if (contact != 0) {
                break;
            }
            probe++;
        }
        if (contact != 0) {
            (*body)->entityCollision = contact;
            count++;
            probe->entity->touchedEntity = *body;
            if (count < 9) {
                continue;
            }
        }
        count = 0;
        body++;
    }
    g_collisionProbeWrite = g_collisionProbeQueue;
    g_collisionBodyWrite = g_collisionBodyQueue;
}
