#include "ps1_libgte.h"
#include "angles.h"
#include "camera.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "map_render_settings.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "scene_script.h"
#include "game_bin_flags.h"
#include "gameplay_state_views.h"
#include "map_render_state.h"
#include "player_struct.h"
#include "render_functions.h"
#include "scene_event_control.h"
#include "scene_functions.h"

/* 0x800C1C1C */
void UpdateSceneCommandVectorTrack(SceneCamera *camera, int trackIndex)
{
    CameraGlide *glide;
    int frame;
    int value[4];
    glide = &camera->focusGlide + trackIndex;
    frame = glide->time;
    if (frame == 0) {
        value[0] = glide->from[0];
        value[1] = glide->from[1];
        value[2] = glide->from[2];
        glide->time++;
    } else if (frame == glide->length - 1) {
        value[0] = glide->to[0];
        value[1] = glide->to[1];
        value[2] = glide->to[2];
        glide->length = 0;
        glide->time = 0;
        glide->from[2] = 0;
        glide->from[1] = 0;
        glide->from[0] = 0;
        glide->to[2] = 0;
        glide->to[1] = 0;
        glide->to[0] = 0;
        camera->glides &= ~(0xf << (trackIndex << 2));
    } else {
        g_sceneTrackEasings[camera->glides >> (trackIndex << 2) & 7](glide, value);
        FISceneCameraGlide(trackIndex, glide, value, camera->glides >> (trackIndex << 2) & 7); /* frame interpolation */
        glide->time++;
    }
    if (trackIndex == 0) {
        if (camera->follow == 0) {
            camera->focus[0] = value[0];
            camera->focus[1] = value[1];
            camera->focus[2] = value[2];
        } else {
            camera->focusShift[0] = value[0];
            camera->focusShift[1] = value[1];
            camera->focusShift[2] = value[2];
        }
        return;
    }
    if (camera->usesPosition == 0) {
        camera->heading = value[0];
        camera->pitch = value[1];
        camera->distance = value[2];
    } else {
        camera->position[0] = value[0];
        camera->position[1] = value[1];
        camera->position[2] = value[2];
    }
}

/* 0x800C2250 */
void InterpolateSceneVectorSpeedUp(CameraGlide *glide, int *result)
{
    int from;
    int to;
    int progress;
    int value;
    progress = (glide->time << 8) / glide->length;
    progress = progress * progress >> 8;
    from = glide->from[0];
    to = glide->to[0];
    if (from == to) {
        value = from;
    } else {
        value = (to - from >> 8) * progress + from;
    }
    result[0] = value;
    from = glide->from[1];
    to = glide->to[1];
    if (from == to) {
        value = from;
    } else {
        value = (to - from >> 8) * progress + from;
    }
    result[1] = value;
    from = glide->from[2];
    to = glide->to[2];
    if (from == to) {
        value = from;
    } else {
        value = (to - from >> 8) * progress + from;
    }
    result[2] = value;
}

#define LERP_FIXED(a, b, t, n)                                       \
    (((((n) - (t)) * ((a) >> 16) + (t) * ((b) >> 16)) / (n) << 16) + \
     (int)(((n) - (t)) * ((a) & 0xffff) + (t) * ((b) & 0xffff)) / (n))

/* 0x800C1DFC */
void InterpolateSceneVectorSteady(CameraGlide *glide, int *result)
{
    result[0] = LERP_FIXED(glide->from[0], glide->to[0], glide->time, glide->length);
    result[1] = LERP_FIXED(glide->from[1], glide->to[1], glide->time, glide->length);
    result[2] = LERP_FIXED(glide->from[2], glide->to[2], glide->time, glide->length);
}
#undef LERP_FIXED

/* 0x800C216C */
void InterpolateSceneVectorSlowDown(CameraGlide *glide, int *result)
{
    int progress;
    int start;
    int end;
    int value;
    progress = (int)(((uint32_t)glide->time - (uint32_t)glide->length) << 8) / glide->length;
    progress = progress * progress >> 8;
    start = glide->from[0];
    end = glide->to[0];
    if (start == end) {
        value = end;
    } else {
        value = (start - end >> 8) * progress + end;
    }
    result[0] = value;
    start = glide->from[1];
    end = glide->to[1];
    if (start == end) {
        value = end;
    } else {
        value = (start - end >> 8) * progress + end;
    }
    result[1] = value;
    {
        int finalStart = glide->from[2];
        int finalEnd = glide->to[2];
        if (finalStart == finalEnd) {
            value = finalEnd;
        } else {
            value = (finalStart - finalEnd >> 8) * progress + finalEnd;
        }
        result[2] = value;
    }
}

/* 0x800C204C */
void InterpolateSceneVectorSmooth(CameraGlide *glide, int *result)
{
    int blend;
    blend = *(rcossin_tbl + 1 + ((glide->time << 11) / glide->length & 0xfff) * 2);
    {
        int start = glide->from[0];
        int end = glide->to[0];
        int value;
        if (start == end) {
            value = end;
        } else {
            value = ((start >> 1) - (end >> 1)) / 4096 * blend + ((start >> 1) + (end >> 1));
        }
        result[0] = value;
    }
    {
        int start = glide->from[1];
        int end = glide->to[1];
        int value;
        if (start == end) {
            value = end;
        } else {
            value = ((start >> 1) - (end >> 1)) / 4096 * blend + ((start >> 1) + (end >> 1));
        }
        result[1] = value;
    }
    {
        int start = glide->from[2];
        int end = glide->to[2];
        int value;
        if (start == end) {
            value = end;
        } else {
            value = ((start >> 1) - (end >> 1)) / 4096 * blend + ((start >> 1) + (end >> 1));
        }
        result[2] = value;
    }
}

/* 0x800C113C */
void ProcessSceneCommandStream(EventScene *scene)
{
    MapRenderSettings *areaFog;
    SceneCamera *camera = &g_sceneCamera;
    CameraGlide *glide;
    int moreCommands = 1;

    areaFog = g_stageRenderSettings;
    if (scene->flags & EVENT_PAUSED) {
        return;
    }
    if (*camera->script != 0xffffffff) {
        do {
            FISceneCameraCommand(); /* frame interpolation */
            switch (*camera->script & 0xff000000) {
                case 0:
                    if (scene->time >= (*camera->script & 0xffffff)) {
                        camera->script++;
                    } else {
                        moreCommands = 0;
                    }
                    break;
                case 0x01000000:
                    if (scene->part == ((*camera->script >> 16) & 0xff) &&
                        scene->partTime == (*camera->script & 0xffff)) {
                        camera->script++;
                    } else {
                        moreCommands = 0;
                    }
                    break;
                case 0x02000000:
                    if (scene->cue == ((*camera->script >> 16) & 0xff) &&
                        scene->cueTime == (*camera->script & 0xffff)) {
                        camera->script++;
                    } else {
                        moreCommands = 0;
                    }
                    break;
                case SCENE_CAMERA_ORBITS:
                    camera->usesPosition = 0;
                    camera->script++;
                    break;
                case SCENE_CAMERA_PLACED:
                    camera->usesPosition = 1;
                    camera->script++;
                    break;
                case SCENE_FOCUS_STAYS:
                    camera->follow = 0;
                    camera->script++;
                    break;
                case SCENE_FOCUS_FOLLOWS_ENTITY:
                    camera->follow = 1;
                    camera->script++;
                    break;
                case SCENE_FOCUS_FOLLOWS_PLAYER:
                    camera->follow = 2;
                    camera->script++;
                    break;
                case 0x10000000:
                    camera->follow = 0;
                    camera->focus[0] = camera->script[1];
                    camera->focus[1] = camera->script[2];
                    camera->focus[2] = camera->script[3];
                    camera->script += 4;
                    break;
                case 0x11000000:
                    camera->follow = 1;
                    camera->followEntity = ((uint8_t *)camera->script)[2];
                    camera->focusShift[0] = camera->script[1];
                    camera->focusShift[1] = camera->script[2];
                    camera->focusShift[2] = camera->script[3];
                    camera->script += 4;
                    break;
                case 0x12000000:
                    camera->follow = 2;
                    camera->focusShift[0] = camera->script[1];
                    camera->focusShift[1] = camera->script[2];
                    camera->focusShift[2] = camera->script[3];
                    camera->script += 4;
                    break;
                case 0x13000000:
                    camera->heading = camera->script[1];
                    camera->pitch = camera->script[2];
                    camera->distance = camera->script[3];
                    camera->script += 4;
                    break;
                case 0x14000000:
                    camera->position[0] = camera->script[1];
                    camera->position[1] = camera->script[2];
                    camera->position[2] = camera->script[3];
                    camera->script += 4;
                    break;
                case 0x15000000:
                    camera->glides &= SCENE_CAMERA_VIEW_GLIDE;
                    camera->focusSpeed[0] = camera->script[1];
                    camera->focusSpeed[1] = camera->script[2];
                    camera->focusSpeed[2] = camera->script[3];
                    camera->script += 4;
                    break;
                case 0x16000000:
                    camera->glides &= SCENE_CAMERA_FOCUS_GLIDE;
                    camera->headingSpeed = camera->script[1];
                    camera->pitchSpeed = camera->script[2];
                    camera->distanceSpeed = camera->script[3];
                    camera->script += 4;
                    break;
                case 0x17000000:
                    camera->glides &= SCENE_CAMERA_FOCUS_GLIDE;
                    camera->positionSpeed[0] = camera->script[1];
                    camera->positionSpeed[1] = camera->script[2];
                    camera->positionSpeed[2] = camera->script[3];
                    camera->script += 4;
                    break;
                case 0x18000000:
                    camera->glides &= SCENE_CAMERA_VIEW_GLIDE;
                    camera->glides |= ((*camera->script & SCENE_COMMAND_GLIDE_CURVE) | SCENE_COMMAND_GLIDING) >> 16;
                    glide = &camera->focusGlide;
                    glide->time = 0;
                    glide->length = *camera->script & 0xffff;
                    if (camera->follow == 0) {
                        glide->from[0] = camera->focus[0];
                        glide->from[1] = camera->focus[1];
                        glide->from[2] = camera->focus[2];
                    } else {
                        glide->from[0] = camera->focusShift[0];
                        glide->from[1] = camera->focusShift[1];
                        glide->from[2] = camera->focusShift[2];
                    }
                    glide->to[0] = camera->script[1];
                    glide->to[1] = camera->script[2];
                    glide->to[2] = camera->script[3];
                    camera->script += 4;
                    camera->focusSpeed[0] = camera->focusSpeed[1] = camera->focusSpeed[2] = 0;
                    break;
                case 0x19000000:
                    camera->glides &= SCENE_CAMERA_FOCUS_GLIDE;
                    camera->glides |= ((*camera->script & SCENE_COMMAND_GLIDE_CURVE) | SCENE_COMMAND_GLIDING) >> 12;
                    glide = &camera->viewGlide;
                    glide->time = 0;
                    glide->length = *camera->script & 0xffff;
                    glide->from[0] = camera->heading;
                    glide->from[1] = camera->pitch;
                    glide->from[2] = camera->distance;
                    glide->to[0] = camera->script[1];
                    glide->to[1] = camera->script[2];
                    glide->to[2] = camera->script[3];
                    camera->script += 4;
                    camera->headingSpeed = camera->pitchSpeed = camera->distanceSpeed = 0;
                    break;
                case 0x1a000000:
                    camera->glides &= SCENE_CAMERA_FOCUS_GLIDE;
                    camera->glides |= ((*camera->script & SCENE_COMMAND_GLIDE_CURVE) | SCENE_COMMAND_GLIDING) >> 12;
                    glide = &camera->viewGlide;
                    glide->time = 0;
                    glide->length = *camera->script & 0xffff;
                    glide->from[0] = camera->position[0];
                    glide->from[1] = camera->position[1];
                    glide->from[2] = camera->position[2];
                    glide->to[0] = camera->script[1];
                    glide->to[1] = camera->script[2];
                    glide->to[2] = camera->script[3];
                    camera->script += 4;
                    camera->positionSpeed[0] = camera->positionSpeed[1] = camera->positionSpeed[2] = 0;
                    break;
                case 0x1b000000:
                    camera->roll = camera->script[1];
                    camera->script += 2;
                    break;
                case 0x20000000:
                    SetMapRenderScaleLevel(0);
                    camera->script++;
                    break;
                case 0x21000000:
                    SetMapRenderScaleLevel(1);
                    camera->script++;
                    break;
                case 0x22000000:
                    SetMapRenderScaleLevel(2);
                    camera->script++;
                    break;
                case 0x30000000:
                    ToggleSceneCommandPauseFlag();
                    camera->script++;
                    return;
                case 0x31000000:
                    scene->flags &= ~EVENT_SKIP_LOCKED;
                    camera->script++;
                    return;
                case 0x32000000:
                    scene->flags |= EVENT_SKIP_LOCKED;
                    camera->script++;
                    return;
                case 0x40000000:
                    SpawnEventEntity((void *)camera->script[1]);
                    camera->script += 2;
                    break;
                case 0x41000000:
                    RemoveEventEntity((void *)camera->script[1]);
                    camera->script += 2;
                    break;
                case 0x42000000:
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    g_player.position.components.x.value = camera->script[1];
                    g_player.position.components.y.value = camera->script[2];
                    g_player.position.components.z.value = camera->script[3];
                    g_player.rotation.heading = camera->script[4];
                    camera->script += 5;
                    break;
                case 0x50000000:
                    g_nearDrawDistance = areaFog->nearDraw;
                    camera->script++;
                    break;
                case 0x51000000:
                    g_drawDistance = g_drawDistances[g_mapScaleShift];
                    camera->script++;
                    break;
                case 0x52000000:
                    SetFogNear(areaFog->fogNear, 384);
                    camera->script++;
                    break;
                case 0x53000000:
                    SetFarColor(areaFog->fogColor[0], areaFog->fogColor[1], areaFog->fogColor[2]);
                    camera->script++;
                    break;
                case 0x54000000:
                    g_nearDrawDistance = *camera->script;
                    camera->script++;
                    break;
                case 0x55000000:
                    g_drawDistance = *camera->script;
                    camera->script++;
                    break;
                case 0x56000000:
                    SetFogNear((uint16_t)*camera->script, 384);
                    camera->script++;
                    break;
                case 0x57000000:
                    SetFarColor((uint8_t)*camera->script, (*camera->script & 0xff00) >> 8,
                                (*camera->script >> 16) & 0xff);
                    camera->script++;
                    break;
                case 0xff000000:
                    moreCommands = 0;
                    break;
            }
        } while (moreCommands);
    }
    if (camera->glides & SCENE_CAMERA_FOCUS_GLIDING) {
        UpdateSceneCommandVectorTrack(camera, 0);
    } else if (camera->follow == 0) {
        camera->focus[0] += camera->focusSpeed[0];
        camera->focus[1] += camera->focusSpeed[1];
        camera->focus[2] += camera->focusSpeed[2];
    } else {
        camera->focusShift[0] += camera->focusSpeed[0];
        camera->focusShift[1] += camera->focusSpeed[1];
        camera->focusShift[2] += camera->focusSpeed[2];
    }
    if (camera->glides & SCENE_CAMERA_VIEW_GLIDING) {
        UpdateSceneCommandVectorTrack(camera, 1);
        return;
    }
    if (camera->usesPosition == 0) {
        camera->heading += camera->headingSpeed;
        camera->pitch += camera->pitchSpeed;
        camera->distance += camera->distanceSpeed;
    } else {
        camera->position[0] += camera->positionSpeed[0];
        camera->position[1] += camera->positionSpeed[1];
        camera->position[2] += camera->positionSpeed[2];
    }
}
