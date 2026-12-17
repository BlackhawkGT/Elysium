#ifndef MML2_AUTO_NAV_FUNCTIONS_H
#define MML2_AUTO_NAV_FUNCTIONS_H

#include "scalar_types.h"

struct AutoNav;

void FinishAutoNav(void);
int GetAutoNavState(void);
void *FindAutoNavMarker(unsigned stage, unsigned area);
uint32_t FindAutoNavArea(struct AutoNav *autoNav, unsigned packedId);
int IsAreaOffRoute(unsigned id);
uint32_t GetAreaVisitedFlag(struct AutoNav *autoNav, unsigned packedId);
int IsAreaVisited(uint32_t stage, uint32_t area);
void PlanAutoNavRoute(struct AutoNav *table, uint32_t start, uint32_t target);
void SetAutoNavDestination(uint32_t stage, uint32_t area);
void MarkAreaVisited(uint32_t stage, uint32_t area);
void ClearAreaVisited(uint32_t stage, uint32_t area);

#endif
