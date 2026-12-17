#ifndef MML2_MAIN_FLOW_BOOT_H
#define MML2_MAIN_FLOW_BOOT_H

#include "main_flow.h"
#include "main_memory_card.h"

void SetScreenMode(int mode);
void BuildMainFlowOverlay(MainFlowState *mainFlow);
int ScanMemoryCardClearRecords(MainFlowState *mainFlow, MainMemoryCardState *card);
void MainFlowBootSequence(MainFlowState *mainFlow);

#endif
