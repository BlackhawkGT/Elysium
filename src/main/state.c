#include "main_functions.h"
#include "main_draw_commands.h"
#include "main_video_task.h"

/* 0x80011344 */
void SetPrimPacketBank(int bank)
{
    int enabled = g_screenFadeDirection;

    g_primPacketBank = bank;
    if (enabled != 0) {
        g_savedPrimPacketBank = bank;
    }
}

/* 0x80011E54 */
void IncrementVSyncCounter(void)
{
    g_vsyncCounter++;
}

/* 0x800128FC */
void SuspendTask(unsigned int index)
{
    g_cooperativeTasks[index].flags |= COOPERATIVE_TASK_SUSPENDED;
}

/* 0x80012920 */
void ResumeTask(unsigned int index)
{
    g_cooperativeTasks[index].flags &= ~COOPERATIVE_TASK_SUSPENDED;
}

/* 0x800160E8 */
void InitializeCameraState(void)
{
    CameraStateWords *data = CAMERA_STATE_DATA(&g_cameraState);

    data->initialization.state = 1;
    data->initialization.unusedStateByte = 0;
    data->initialization.unusedBlendByteAndBlendMode = 0;
    data->initialization.modeWord = 0;
    data->initialization.blendFramesWord = 0;
}

/* 0x80016B0C */
void SetCameraMode(int mode)
{
    g_cameraState.yawMode = mode;
}
