#include "entity_spawn.h"
#include "face_animation.h"
#include "player.h"
#include "position_spot.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "state_tables.h"
#include "sulphur_bottom_deck_event_59_spawns.h"
#include "sulphur_bottom_deck_event_59_steps.h"

void SulphurBottomDeckEvent59_ClearFourthKeyAndStart(EventScene *scene);
void SulphurBottomDeckEvent59_RunSkippableTimeline(EventScene *scene);
void SulphurBottomDeckEvent59_StartGeetzBattle(EventScene *scene);

/* 0x800FAA40 */
EventSceneStepFunc g_sulphurBottomDeckEvent59Steps[] = {
    SulphurBottomDeckEvent59_ClearFourthKeyAndStart,
    SulphurBottomDeckEvent59_RunSkippableTimeline,
    SulphurBottomDeckEvent59_StartGeetzBattle,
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

/* 0x800FAA28 */
FaceCue g_sulphurBottomDeckEvent59Part7Cue8EyeCues[4] = {
    { 0, 10, 0 },
    { 829, 11, 0 },
    { 962, 12, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800FAA38 */
FaceCue g_sulphurBottomDeckEvent59Part7Cue8MouthCues[2] = {
    { 0, 7, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F9D54 */
EntitySpawn g_sulphurBottomDeckEvent59BonneDrache[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_MODEL, 0x08, 0x06, 0, 0, 0, { 0, 0, 0, 0 }, 4608, 1536, -9216, 2048 },
};

/* 0x800FAA4C */
PositionSpot g_sulphurBottomDeckEvent59EffectSpots[11] = {
    { 0, 3840, 0, 256 },       { 1536, 3840, -768, 192 }, { -896, 3872, 768, 384 }, { 768, 3840, 2176, 256 },
    { -256, 3840, 2816, 352 }, { 896, 5072, 448, 288 },   { 256, 3856, 256, 0 },    { 1280, 3824, -1024, 448 },
    { 1664, 3680, 2304, 512 }, { 1024, 3872, 2432, 0 },   { 0, 3856, 3072, 256 },
};

/* 0x800FAAA4 */
SulphurBottomDeckEvent59BlastSpots g_sulphurBottomDeckEvent59BlastSpots = { { 1088, 3808, -3136, 512 },
                                                                            { 1536, 3872, -2880, 320 } };
