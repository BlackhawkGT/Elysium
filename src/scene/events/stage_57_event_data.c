#include "stage57_scene.h"
#include "staff_roll.h"
#include "staff_roll_steps.h"

/* JP 0x800E8410; US 0x800E8400 */
EventSceneStepFunc g_staffRollSteps[3] = {
    Stage57Event_StartStaffRoll,
    Stage57Event_RunStaffRoll,
    Stage57Event_FinishStaffRoll,
};

/* US 0x800E840C. Each overlay row is a texture area, given as u, v, width and height. */
StaffRollPictureTables g_staffRollPictureTables = {
    {
        { Stage57Event_StartPicturesAndMusic, Stage57Event_WaitForPictureBeat, Stage57Event_ShowPicturesToMusic,
          Stage57Event_FadeOutAfterPictures },
        {
            { { 104, 72, 64, 72 } },
        },
    },
};

/* JP 0x800E841C */
StaffRollPictureTables g_staffRollPictureTablesJapanese = {
    {
        { Stage57Event_StartPicturesAndMusic, Stage57Event_WaitForPictureBeat, Stage57Event_ShowPicturesToMusic,
          Stage57Event_FadeOutAfterPictures },
        {
            { { 64, 0, 128, 192 } },
            { { 32, 32, 192, 128 } },
            { { 88, 40, 80, 56 } },
            { { 0, 0, 255, 191 } },
        },
    },
};
