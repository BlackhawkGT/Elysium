#ifndef MML2_ENTITY_ALLOCATORS_H
#define MML2_ENTITY_ALLOCATORS_H

void *CreateObject(unsigned flag);
void *CreateModel(unsigned flag);
void *CreateUnit(unsigned flag);

void *CreateStageObject(void);
void *CreateCommonObject(void);
void *CreateStageModel(void);
void *CreateCommonModel(void);
void *CreateStageUnit(void);
void *CreateCommonUnit(void);
void *CreateMenuActor(void);

#endif
