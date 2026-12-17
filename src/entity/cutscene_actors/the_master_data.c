#include "state_tables.h"
#include "scalar_types.h"

void UpdateTheMaster_FirstSpeech(Actor *self, EventScene *scene);
void UpdateTheMaster_SecondSpeech(Actor *self, EventScene *scene);
void UpdateTheMaster_TalkThenFadeAway(Actor *self, EventScene *scene);

/* 0x800F1E88 */
ActorSceneFunc g_theMasterVariants[] = {
    UpdateTheMaster_FirstSpeech,
    UpdateTheMaster_SecondSpeech,
    UpdateTheMaster_TalkThenFadeAway,
};

/* 0x800F1E94 */
CollisionShape g_theMasterCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};
