#ifndef MML2_SCENE_EVENT_CONTROL_H
#define MML2_SCENE_EVENT_CONTROL_H

#include "scalar_types.h"
#include "camera.h"

void EndDialogueEvent(void);

struct Camera;
void RestoreCameraAfterDialogue(struct Camera *camera);
struct EventScene;
void ProcessSceneCommandStream(struct EventScene *scene);
void SetMapRenderScaleLevel(uint8_t level);
extern SceneCamera g_sceneCamera;
void UpdateSceneCommandVectorTrack(SceneCamera *camera, int trackIndex);

#endif
