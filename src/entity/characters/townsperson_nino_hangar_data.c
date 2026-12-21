#include "state_tables.h"

void Townsperson_NinoHangar_IdleAndLookAtPlayer(Actor *self);
void Townsperson_NinoHangar_TalkToPlayer(Actor *self);
void Townsperson_NinoHangar_WatchPlayerAfterTalk(Actor *self);
void Townsperson_NinoHangar_WaitAfterBump(Actor *self);

/* 0x80107340 in DAT/ST1802T.BIN */
ActorFunc g_townspersonNinoHangarSteps[] = {
    Townsperson_NinoHangar_IdleAndLookAtPlayer, Townsperson_NinoHangar_IdleAndLookAtPlayer,
    Townsperson_NinoHangar_TalkToPlayer,        Townsperson_NinoHangar_WatchPlayerAfterTalk,
    Townsperson_NinoHangar_WaitAfterBump,
};
