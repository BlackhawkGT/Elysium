#include "entity.h"
#include "entity_allocators.h"
#include "game_functions.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "wojigairon_trail_work.h"

/* 0x800ED9E8 */
void DrawScrollingSegmentTrail(SceneObject *self)
{
    short i;
    short remainder;
    uint32_t left;
    uint32_t right;
    uint32_t *packet;
    WojigaironTrailWork *trail;
    ShortVector point;
    uint32_t top;
    uint32_t bottom;
    trail = WOJIGAIRON_TRAIL_WORK(self);
    top = 64;
    bottom = top + 31;
    i = 0;
    do {
        remainder = i % 3;
        left = trail->textureOffset;
        right = left + 31;
        if (remainder == 0) {
            trail->textureOffset += 32;
            if (trail->width > 1 && trail->age > trail->initialTextureOffset + 20) {
                trail->width--;
            }
        }
        self->position.components.x.parts.units = trail->points[i].position.x;
        self->position.components.y.parts.units = trail->points[i].position.y;
        self->position.components.z.parts.units = trail->points[i].position.z;
        if (self->position.components.y.parts.units < 0) {
            MovePositionAtHeading(&self->position.coordinates, trail->points[i].heading, 0, trail->verticalSpeeds[i],
                                  trail->forwardSpeeds[i]);
            trail->verticalSpeeds[i] += self->acceleration.y;
        }
        point.x = trail->points[i].position.x = self->position.components.x.parts.units;
        point.y = trail->points[i].position.y = self->position.components.y.parts.units;
        point.z = trail->points[i].position.z = self->position.components.z.parts.units;
        packet = g_nextEffectPacket;
        packet[1] = 0x2e606060;
        packet[2] = ((uint16_t)point.y << 16) | (uint16_t)point.x;
        packet[4] = (uint16_t)point.z;
        packet[3] = (0x7cd2 << 16) | (top << 8) | left;
        packet[5] = (0x2f << 16) | (top << 8) | right;
        packet[7] = (bottom << 8) | left;
        packet[9] = (bottom << 8) | right;
        packet[6] = trail->width;
        packet[8] = 0;
        g_nextEffectPacket = packet + 10;
        i++;
    } while (i < 8);
    trail->age++;
}

/* 0x800F8500 */
void WojigaironShot_SpawnImpactTrail(SceneObject *self)
{
    SceneObject *object = CreateStageObject();
    if (object) {
        object->flags = 1;
        object->type = 0xf;
        object->spawnFlags |= 2;
        object->subtype = 0;
        object->variant = 1;
        object->statsRow = 0;
        self->rotation.roll = 0;
        object->rotation.pitch = 0;
        object->rotation.heading = self->rotation.heading;
        object->position.components.x.value = self->position.components.x.value;
        object->position.components.y.value = self->position.components.y.value;
        object->position.components.z.value = self->position.components.z.value;
    }
}
