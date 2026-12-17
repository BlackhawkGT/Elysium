#include "state_tables.h"

void Bluecher_SulphurBottom_WalkInAndTalk(Actor *self, EventScene *scene);
void Bluecher_SulphurBottom_TalkOnCues(Actor *self, EventScene *scene);
void Bluecher_SulphurBottom_StepInAndTalk(Actor *self, EventScene *scene);

/* 0x800F9098 */
ActorSceneFunc g_bluecherSulphurBottomVariants[] = {
    Bluecher_SulphurBottom_WalkInAndTalk,
    Bluecher_SulphurBottom_TalkOnCues,
    Bluecher_SulphurBottom_StepInAndTalk,
};
