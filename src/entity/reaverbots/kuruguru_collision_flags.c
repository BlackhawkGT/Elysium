#include "entity.h"
#include "flag_names.h"
#include "giwan_kuruguru.h"
#include "kuruguru_helpers.h"

/* 0x800EEE78 */
uint32_t Kuruguru_SetWallAndFloorHitFlags(Actor *self)
{
    uint32_t collision;
    KuruguruData *data = KURUGURU_DATA(self);
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & ENTITY_CONTACT_Z) != 0) {
            data->contactData.contact |= KURUGURU_CONTACT_WALL_X;
        }
        if ((collision & ENTITY_CONTACT_X) != 0) {
            data->contactData.contact |= KURUGURU_CONTACT_WALL_Z;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->contactData.contact |= KURUGURU_LANDED;
        }
    }
    return 0;
}
