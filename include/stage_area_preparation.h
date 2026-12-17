#ifndef MML2_STAGE_AREA_PREPARATION_H
#define MML2_STAGE_AREA_PREPARATION_H

/* Manda Ruins A's area code is built into two stage files. Its call to this name reaches PrepareMandaRuinsA_Area in
   ST12T and ResetStageAreaEvents in ST5CT, so the shared source keeps one name for both. */
void PrepareStageArea(void);

#endif
