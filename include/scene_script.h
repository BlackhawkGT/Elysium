#ifndef MML2_SCENE_SCRIPT_H
#define MML2_SCENE_SCRIPT_H

#include "scalar_types.h"

typedef uintptr_t SceneWord;

struct CameraGlide;
typedef void SceneTrackEasing(struct CameraGlide *glide, int *result);

/* a whole number of world units (or angle units) as a 16.16 fixed-point word */
#define SCENE_UNITS(n) ((SceneWord)((n) * 0x10000))

/* how a glide moves (g_sceneTrackEasings) */
#define GLIDE_STEADY 0

#define GLIDE_SMOOTH 1 /* starts and stops gently (cosine) */

#define GLIDE_SLOW_DOWN 2 /* fast at first, slowing down to the end */

#define GLIDE_SPEED_UP 3 /* slow at first, speeding up to the end */

/* Waits. The script goes on once the moment has come; the scene's part and cue come from its timeline. */
#define SCENE_AT_FRAME(frame) ((SceneWord)(frame)) /* the scene has run `frame` frames (or more) */

#define SCENE_AT_PART(part, frame) \
    (0x01000000 | ((part) << 16) | (frame)) /* timeline part `part`, exactly `frame` frames into it */

#define SCENE_AT_CUE(cue, frame) \
    (0x02000000 | ((cue) << 16) | (frame)) /* timeline cue `cue`, exactly `frame` frames into it */

/* How the camera is placed. */
#define SCENE_CAMERA_ORBITS 0x03000000 /* the camera circles the focus (SCENE_CAMERA_ANGLE) */

#define SCENE_CAMERA_PLACED 0x04000000 /* the camera stands at a point and looks at the focus (SCENE_CAMERA_AT) */

#define SCENE_FOCUS_STAYS 0x05000000 /* the focus is a fixed point */

#define SCENE_FOCUS_FOLLOWS_ENTITY 0x06000000 /* the focus follows the event entity chosen last */

#define SCENE_FOCUS_FOLLOWS_PLAYER 0x07000000

#define SCENE_FOCUS_AT(x, y, z) 0x10000000, SCENE_UNITS(x), SCENE_UNITS(y), SCENE_UNITS(z)

/* puts the focus on event entity `slot` (g_eventEntities), shifted by x, y, z */
#define SCENE_FOCUS_ON_ENTITY(slot, x, y, z) \
    (0x11000000 | ((slot) << 16)), SCENE_UNITS(x), SCENE_UNITS(y), SCENE_UNITS(z)

/* puts the focus on the player, shifted by x, y, z */
#define SCENE_FOCUS_ON_PLAYER(x, y, z) 0x12000000, SCENE_UNITS(x), SCENE_UNITS(y), SCENE_UNITS(z)

/* an orbiting camera's heading, pitch and distance from the focus */
#define SCENE_CAMERA_ANGLE(heading, pitch, distance) \
    0x13000000, SCENE_UNITS(heading), SCENE_UNITS(pitch), SCENE_UNITS(distance)

#define SCENE_CAMERA_AT(x, y, z) 0x14000000, SCENE_UNITS(x), SCENE_UNITS(y), SCENE_UNITS(z)

/* per-frame drifts (each also stops a glide of the same thing; 0, 0, 0 stops the drift) */
#define SCENE_FOCUS_DRIFT(x, y, z) 0x15000000, SCENE_UNITS(x), SCENE_UNITS(y), SCENE_UNITS(z)

#define SCENE_ANGLE_DRIFT(heading, pitch, distance) \
    0x16000000, SCENE_UNITS(heading), SCENE_UNITS(pitch), SCENE_UNITS(distance)

/* glides the focus (its shift while it follows something), an orbiting camera's angle or a placed camera's position
   over `frames` frames */
#define SCENE_GLIDE_FOCUS(glide, frames, x, y, z) \
    (0x18000000 | ((glide) << 16) | (frames)), SCENE_UNITS(x), SCENE_UNITS(y), SCENE_UNITS(z)

#define SCENE_GLIDE_ANGLE(glide, frames, heading, pitch, distance) \
    (0x19000000 | ((glide) << 16) | (frames)), SCENE_UNITS(heading), SCENE_UNITS(pitch), SCENE_UNITS(distance)

#define SCENE_GLIDE_CAMERA(glide, frames, x, y, z) \
    (0x1A000000 | ((glide) << 16) | (frames)), SCENE_UNITS(x), SCENE_UNITS(y), SCENE_UNITS(z)

/* sets the map's scale level to 0, 1 or 2 (SetMapRenderScaleLevel) */
#define SCENE_MAP_SCALE(level) ((SceneWord)(0x20 + (level)) << 24)

/* Entities and the player. */
#define SCENE_SPAWN(records) 0x40000000, (SceneWord)(records)

#define SCENE_REMOVE(records) 0x41000000, (SceneWord)(records) /* RemoveEventEntity removes what they spawned */

/* puts the player at x, y, z, turned to `heading` (4096ths of a turn, stored as it is) */
#define SCENE_PLACE_PLAYER(x, y, z, heading) \
    0x42000000, SCENE_UNITS(x), SCENE_UNITS(y), SCENE_UNITS(z), (SceneWord)(heading)

#define SCENE_STAGE_FOG 0x52000000

#define SCENE_FOG_NEAR(n) (0x56000000 | (n)) /* SetFogNear(n) (0..0xFFFF) */

/* ends the script; the camera keeps doing what it was told last */
#define SCENE_END 0xFFFFFFFF

#endif
