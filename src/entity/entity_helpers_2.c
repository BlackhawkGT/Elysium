#include "player_struct.h"
#include "entity_sight_checks.h"
#include "entity_sight_line.h"
#include "entity_link_helpers.h"
#include "game_functions.h"
#include "entity.h"
#include "fixed_point.h"
#include "angles.h"

/* 0x800457AC */
uint32_t StoreEntityLink(uint16_t *link, uint32_t sphereId)
{
    uint32_t encoded;
    sphereId >>= 24;
    *link = *link & 0x80ff;
    encoded = EncodeEntityIdForLink(sphereId);
    *link = *link | (uint16_t)encoded;
    return sphereId;
}

/* 0x80044F10 */
SmallEntity *StartSightCheckToPlayer(Actor *entity, uint32_t height, const PartPosition *from, uint32_t range,
                                     uint8_t *result, uint32_t maxSteps)
{
    return StartSightCheck(entity, height, from, range, 0, result, maxSteps);
}

extern Player g_player;

/* 0x80044DEC */
int TestLineOfSightToPlayer(uint32_t flags, const int16_t *from, uint32_t settings)
{
    return TestLineOfSight(flags, from, (const void *)&g_player.partPositions[0], settings);
}

/* 0x800456E8 */
int GetFlankHeading(Actor *entity, EntityBody *target, uint16_t *side, int closeRange)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int dx;
    int dz;
    int heading;

    closeRange *= closeRange;
    heading = GetHeadingTo(&target->position.coordinates, &entity->position.coordinates);
    dx = entity->position.components.x.parts.units - target->position.components.x.parts.units;
    dz = entity->position.components.z.parts.units - target->position.components.z.parts.units;
    if (dx * dx + dz * dz < closeRange) {
        heading = -heading;
    } else if (*side & 1) {
        heading += ANGLE_90;
    } else {
        heading -= ANGLE_90;
    }
    return heading;
}
