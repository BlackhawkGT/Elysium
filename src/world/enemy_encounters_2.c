#include "encounter_projection.h"
#include "game_globals.h"
#include "spawn_track.h"
#include "angles.h"
#include <INLINE_C.H>
#include "game_functions.h"


/* 0x800DB334 */
int IsSpawnLeftBehind(unsigned char *entity, SpawnTrack *entry, unsigned limit, int reset)
{
    EntityBody *player;
    unsigned flags = entity[1] & ~ENGINE_OUT_OF_VIEW;
    int x, z;
    unsigned distance;
    int angle;

    entity[1] = flags;
    gte_ldv0(&g_spawnProjectionWork.position);
    gte_rtps();
    gte_stsxy(&g_spawnProjectionWork.screen);
    player = &g_playerEntity;
    x = g_spawnProjectionWork.position.x - player->position.components.x.parts.units;
    z = g_spawnProjectionWork.position.z - player->position.components.z.parts.units;
    distance = x * x + z * z;
    if (g_spawnScreenPoint.x >= 320 || g_spawnScreenPoint.y >= 240) {
        entity[1] = flags | ENGINE_OUT_OF_VIEW;
        if (!(flags & ENGINE_ALWAYS_IN_VIEW)) {
            switch (entry->poolAndKind & 0xC) {
                case 0:
                    if (distance > limit) {
                        if (--entry->stageFlagData.framesLeft == 0) {
                            return -1;
                        }
                        return 0;
                    }
                    break;
                case 4:
                    if (distance > limit) {
                        angle =
                            GetHeadingTo(&((EntityBody *)entity)->position.coordinates, &player->position.coordinates);
                        angle = ShortestAngleDelta12(player->rotation.heading, angle);
                        if ((unsigned)(angle + ANGLE_90) <= ANGLE_180) {
                            return 0;
                        }
                        if (--entry->stageFlagData.framesLeft == 0) {
                            return -1;
                        }
                        return 0;
                    }
                    break;
            }
        }
    } else if (!(flags & ENGINE_ALWAYS_IN_VIEW) && distance > 13312 * 13312) {
        if (--entry->stageFlagData.framesLeft == 0) {
            return -1;
        }
        return 0;
    }
    entry->stageFlagData.framesLeft = reset;
    return 0;
}
