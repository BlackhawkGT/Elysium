#include <INLINE_C.H>

#include "draw_buffer_setup.h"
#include "libgte.h"
#include "render_functions.h"
#include "runtime_startup.h"

/* 0x8005F688. Loads the rotation part of matrix into the geometry chip. */
void SetRotMatrix(MATRIX *matrix)
{
    gte_SetRotMatrix(matrix);
}

/* 0x8005F6B8. Loads the translation of matrix into the geometry chip. */
void SetTransMatrix(MATRIX *matrix)
{
    gte_SetTransMatrix(matrix);
}

/* 0x8005F6F8. The screen position the geometry chip puts the view's center at. */
void SetGeomOffset(long x, long y)
{
    gte_SetGeomOffset(x, y);
}

/* 0x8005F718. The distance from the eye to the screen, which sets how wide the view is. */
void SetGeomScreen(long distance)
{
    gte_SetGeomScreen(distance);
}

/* 0x8005F6D8. The color the depth cue fades toward. */
void SetFarColor(long red, long green, long blue)
{
    gte_SetFarColor(red, green, blue);
}

void SetDQA(int iDqa);
void SetDQB(int iDqb);

/* 0x8005ECA8. Sets the depth cue so fog starts at nearDistance, for the screen distance projectionDistance. The depth
   cue base 0x1400000 is 1.25 in 24-bit fractions. */
void SetFogNear(long nearDistance, long projectionDistance)
{
    SetDQA(-(nearDistance * 320) / projectionDistance);
    SetDQB(0x1400000);
}
