#include "camera.h"
#include "scene_script.h"

void InterpolateSceneVectorSteady(CameraGlide *glide, int *result);
void InterpolateSceneVectorSmooth(CameraGlide *glide, int *result);
void InterpolateSceneVectorSlowDown(CameraGlide *glide, int *result);
void InterpolateSceneVectorSpeedUp(CameraGlide *glide, int *result);

/* 0x800DC578 */
/* Kinds 4-7 repeat the steady glide. */
SceneTrackEasing *g_sceneTrackEasings[] = {
    InterpolateSceneVectorSteady,  InterpolateSceneVectorSmooth, InterpolateSceneVectorSlowDown,
    InterpolateSceneVectorSpeedUp, InterpolateSceneVectorSteady, InterpolateSceneVectorSteady,
    InterpolateSceneVectorSteady,  InterpolateSceneVectorSteady,
};
