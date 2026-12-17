#ifndef MML2_SULPHUR_DECK_SCENE_STEPS_H
#define MML2_SULPHUR_DECK_SCENE_STEPS_H

#include "entity_spawn.h"
#include "event_timeline.h"
#include "scene_script.h"
#include "event_scene.h"

extern EntitySpawn g_sulphurBottomDeckEvent5AGeetz[1];
extern SceneWord g_sulphurBottomDeckEvent5ACameraScript[58];
extern EventStep g_sulphurBottomDeckEvent5ATimeline[6];
extern SceneWord g_sulphurBottomDeckEvent5BCameraScript[60];
extern EventStep g_sulphurBottomDeckEvent5BTimeline[5];

void SulphurBottomDeckEvent5A_FadeInAndStartVoice(EventScene *scene);
void SulphurBottomDeckEvent5A_TiltCamera(EventScene *scene);
void SulphurBottomDeckEvent5B_FadeInAndStartVoice(EventScene *scene);

#endif
