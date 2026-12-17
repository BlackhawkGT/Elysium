#include "scene_event_steps.h"
#include "state_tables.h"
#include "sulphur_bottom_deck_event_59_steps.h"
#include "face_animation.h"
#include "position_spot.h"
#include "scalar_types.h"

void Stage54Event6F_LoadVoiceAndStart(EventScene *scene);
void Stage54Event6F_RunSkippableTimeline(EventScene *scene);
void Stage54Event6F_FadeOutAndFinish(EventScene *scene);

void SulphurBottomDeckEvent59_ClearFourthKeyAndStart(EventScene *scene);
void SulphurBottomDeckEvent59_RunSkippableTimeline(EventScene *scene);
void SulphurBottomDeckEvent59_StartGeetzBattle(EventScene *scene);

/* 0x800FAA40 */
EventSceneStepFunc g_sulphurBottomDeckEvent59Steps[] = {
    SulphurBottomDeckEvent59_ClearFourthKeyAndStart,
    SulphurBottomDeckEvent59_RunSkippableTimeline,
    SulphurBottomDeckEvent59_StartGeetzBattle,
};

/* 0x800F65EC in DAT/ST54T.BIN */
EventSceneStepFunc g_stage54Event6FSteps[] = {
    Stage54Event6F_LoadVoiceAndStart,
    Stage54Event6F_RunSkippableTimeline,
    Stage54Event6F_FadeOutAndFinish,
};

/* 0x800FA97C */
FaceCue g_sulphurBottomDeckEvent59Part0Cue1EyeCues[4] = {
    { 0, 0, 0 },
    { 373, 1, 0 },
    { 1088, 2, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800FA98C */
FaceCue g_sulphurBottomDeckEvent59Part0Cue1MouthCues[5] = {
    { 0, 0, 0 }, { 373, 1, 0 }, { 403, 0, 0 }, { 1088, 2, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x800FA9A0 */
FaceCue g_sulphurBottomDeckEvent59Part7Cue1EyeCues[4] = {
    { 0, 0, 0 },
    { 10, 4, 0 },
    { 90, 2, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800FA9B0 */
FaceCue g_sulphurBottomDeckEvent59Part7Cue1MouthCues[6] = {
    { 0, 0, 0 }, { 10, 4, 0 }, { 20, 1, 0 }, { 50, 0, 0 }, { 90, 2, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x800FA9C8 */
FaceCue g_sulphurBottomDeckEvent59Part7Cue2EyeCues[7] = {
    { 0, 5, 0 }, { 70, 6, 0 }, { 130, 6, 0 }, { 270, 6, 0 }, { 460, 6, 0 }, { 570, 6, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x800FA9E4 */
FaceCue g_sulphurBottomDeckEvent59Part7Cue2MouthCues[3] = {
    { 0, 3, 0 },
    { 70, 2, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800FA9F0 */
FaceCue g_sulphurBottomDeckEvent59Part7Cue4EyeCues[8] = {
    { 0, 5, 0 },   { 10, 6, 0 },  { 100, 6, 0 }, { 330, 6, 0 },
    { 470, 6, 0 }, { 558, 8, 0 }, { 764, 6, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x800FAA10 */
FaceCue g_sulphurBottomDeckEvent59Part7Cue4MouthCues[6] = {
    { 0, 7, 0 }, { 558, 5, 0 }, { 579, 2, 0 }, { 764, 6, 0 }, { 822, 3, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x800FAAEC */
PositionSpot g_sulphurBottomDeckEvent59SideUnitSpots[8] = {
    { -13568, 4864, -6016, 1 },  { -12736, 8192, -5888, 0 },  { -12288, 12800, -8192, 2 }, { -13824, 16128, -6656, 0 },
    { -12800, 18432, -7168, 1 }, { -11264, 20992, -6144, 2 }, { -13568, 23040, -6912, 1 }, { -12288, 25088, -7680, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_sulphur_bottom_deck_event_59_data[] = {
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckEvent59Part0Cue1EyeCues, sizeof(g_sulphurBottomDeckEvent59Part0Cue1EyeCues)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckEvent59Part0Cue1MouthCues, sizeof(g_sulphurBottomDeckEvent59Part0Cue1MouthCues)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckEvent59Part7Cue1EyeCues, sizeof(g_sulphurBottomDeckEvent59Part7Cue1EyeCues)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckEvent59Part7Cue1MouthCues, sizeof(g_sulphurBottomDeckEvent59Part7Cue1MouthCues)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckEvent59Part7Cue2EyeCues, sizeof(g_sulphurBottomDeckEvent59Part7Cue2EyeCues)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckEvent59Part7Cue2MouthCues, sizeof(g_sulphurBottomDeckEvent59Part7Cue2MouthCues)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckEvent59Part7Cue4EyeCues, sizeof(g_sulphurBottomDeckEvent59Part7Cue4EyeCues)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckEvent59Part7Cue4MouthCues, sizeof(g_sulphurBottomDeckEvent59Part7Cue4MouthCues)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckEvent59SideUnitSpots, sizeof(g_sulphurBottomDeckEvent59SideUnitSpots)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckEvent59Steps, sizeof(g_sulphurBottomDeckEvent59Steps)},
    {"DAT/ST54T.BIN", (void *)&g_stage54Event6FSteps, sizeof(g_stage54Event6FSteps)},
    {0},
};
