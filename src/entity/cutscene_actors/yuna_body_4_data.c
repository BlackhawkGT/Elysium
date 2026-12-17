#include "entity_helpers.h"
#include "state_tables.h"
#include "face_animation.h"

void YunaBody_SulphurBottomDeck_Init(Actor *self, struct EventScene *scene);
void YunaBody_SulphurBottomDeck_AnimateOnCues(Actor *self, EventScene *scene);

/* 0x800F9548 */
Handler g_yunaBodySulphurBottomDeckStates[] = {
    YunaBody_SulphurBottomDeck_Init,
    YunaBody_SulphurBottomDeck_AnimateOnCues,
    RemoveActorState,
};

/* 0x800F47E4 */
FaceCue g_yunaBodyStage1CVariant0EyeCues[2] = {
    { 1, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F47EC */
FaceCue g_yunaBodyStage1CVariant0MouthCues[1] = {
    { FACE_CUES_END, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_cutscene_actors_yuna_body_4_data[] = {
    {"DAT/ST1CT.BIN", (void *)&g_yunaBodyStage1CVariant0EyeCues, sizeof(g_yunaBodyStage1CVariant0EyeCues)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaBodyStage1CVariant0MouthCues, sizeof(g_yunaBodyStage1CVariant0MouthCues)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaBodySulphurBottomDeckStates, sizeof(g_yunaBodySulphurBottomDeckStates)},
    {0},
};
