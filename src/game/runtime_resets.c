#include "auto_nav.h"
#include "auto_nav_runtime.h"
#include "dialogue_event.h"
#include "game_runtime_records.h"

/* 0x800BDAF8 */
void ResetSecondaryFlowState(void)
{
    *(uint32_t *)&g_dialogueEvent = 0;
    *(uint32_t *)&g_dialogueEvent.window = 0;
    g_dialogueEvent.targetPos = 0;
    g_dialogueEvent.targetRot = 0;
}

/* 0x800C2CB4 */
void CancelAutoNav(void)
{
    AutoNav *autoNav = &g_autoNav;
    autoNav->routeState.bytes.flags = 0;
    autoNav->routeState.bytes.stage = 0xff;
    autoNav->routeState.bytes.area = 0xff;
    autoNav->nextMarker = 0xff;
    g_targetResolvedPtr = 0;
}
