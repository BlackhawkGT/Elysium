#include "camera.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "scene_event_control.h"

/* 0x800F7864 */
void SulphurBottomDeckEvent5A_TiltCamera(EventScene *scene)
{
    if (scene->cueTime == 0) {
        FICameraCut(); /* frame interpolation */
        g_sceneCameraRoll = -48;
    }
}
