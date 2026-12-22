#include "flutter_event_74_steps.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void FlutterEvent74_StartDiary(EventScene *scene);
void FlutterEvent74_RunDiaryUntilClosed(EventScene *scene);
void FlutterEvent74_CloseDiaryAndFinish(EventScene *scene);

/* JP 0x800EB6E8; US 0x800EBEFC. Roll's diary. */
EventSceneStepFunc g_flutterEvent74Steps[3] = {
    FlutterEvent74_StartDiary,
    FlutterEvent74_RunDiaryUntilClosed,
    FlutterEvent74_CloseDiaryAndFinish,
};

/* JP 0x800EB6F4; US 0x800EBF08 */
DiaryMenuStep g_diaryMenuSteps[2] = {
    FlutterEvent74_ChooseDiaryEntry,
    FlutterEvent74_ReadDiaryEntry,
};

/* 0x800EB8F8 */
uint8_t g_diaryMenuEntries[36] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EB6FC */
signed char g_diaryCursorBob[16] = {
    2, 2, 2, 1, 1, 0, -1, -1, -2, -2, -2, -1, -1, 0, 1, 1,
};

/* 0x800EB8E8 */
DiaryMenuStateWord g_diaryMenu = { { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0 }, 0, { 0, 0 } } };

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_flutter_event_74_data[] = {
    {"DAT/ST05T.BIN", &g_diaryMenu, sizeof(g_diaryMenu)},
    {"DAT/ST05T.BIN", &g_diaryMenuEntries, sizeof(g_diaryMenuEntries)},
    {0},
};
