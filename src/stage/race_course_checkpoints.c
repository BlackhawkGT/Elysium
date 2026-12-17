#include "entity.h"
#include "game_globals.h"
#include "race_state.h"
#include "scene_data.h"

/* 0x800E8638 */
void UpdateRaceCheckpoint(SmallEntity *self)
{
    RaceState *race = g_currentRace;
    uint8_t checkpoint = race->checkpoint;
    RaceCheckpointBoundary *boundary = &g_raceCheckpoints[race->course * 4] + (checkpoint & 3);
    int reached;
    RaceState *current;
    uint8_t reachedByte;
    switch (boundary->kind) {
        case 0:
            if (g_playerPosXHigh16 > boundary->limit)
                race->checkpoint = checkpoint + 1;
            break;
        case 1:
            if (g_playerPosZHigh16 > boundary->limit)
                race->checkpoint = checkpoint + 1;
            break;
        case 2:
            if (g_playerPosXHigh16 < boundary->limit)
                race->checkpoint = checkpoint + 1;
            break;
        case 3:
            if (g_playerPosZHigh16 < boundary->limit)
                race->checkpoint = checkpoint + 1;
            break;
    }
    /* Crossing the previous boundary backward takes the checkpoint away again. */
    current = g_currentRace;
    reached = current->checkpoint;
    boundary = &g_raceCheckpoints[current->course * 4] + ((reached - 1) & 3);
    reachedByte = current->checkpoint;
    switch ((reached + 2) & 3) {
        case 0:
            if (g_playerPosXHigh16 > boundary->limit)
                current->checkpoint = reachedByte - 1;
            break;
        case 1:
            if (g_playerPosZHigh16 > boundary->limit)
                current->checkpoint = reachedByte - 1;
            break;
        case 2:
            if (g_playerPosXHigh16 < boundary->limit)
                current->checkpoint = reachedByte - 1;
            break;
        case 3:
            if (g_playerPosZHigh16 < boundary->limit)
                current->checkpoint = reachedByte - 1;
            break;
    }
}
