#include "entity.h"
#include "libgte.h"
#include "map_render_state.h"
#include "sky_effects.h"
#include <INLINE_C.H>

/* 0x800F6054 */
int CullEntityPoint(const EntityBody *self)
{
    struct {
        union {
            SVECTOR position;
            struct {
                uint16_t x;
                uint16_t y;
            } screen;
        } point;
        uint32_t depth;
    } work;

    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    work.point.position.x = self->position.components.x.parts.units;
    work.point.position.y = self->position.components.y.parts.units;
    work.point.position.z = self->position.components.z.parts.units;
    gte_ldv0(&work.point.position);
    gte_rtps();
    gte_stsxy(&work.point.screen);
    if (work.point.screen.x < 320 && work.point.screen.y < 240) {
        gte_stszotz(&work.depth);
        if (work.depth < g_drawDistance) {
            return 0;
        }
    }
    return -1;
}
