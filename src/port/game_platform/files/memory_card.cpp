// The game's memory card calls, answered from the save files, with one card in the first port, always there
#include "game_platform/files/game_data.h"
#include "game_platform/game_prefix.h"

#include <cstdio>
#include <cstring>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
extern "C" {
#include "main_memory_card.h"
#include "main_memory_card_io.h"
#include "main_memory_card_operation.h"
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif

namespace {

// A save takes one 8 KB block of the card
constexpr long kBlockSize = 8192;

// The last save's or load's result, 1 when it was done and 2 for an error, 0 while a save's file is being written
uint32_t s_transfer = 0;

// The PS1 keeps the file's descriptor in the card's state; any number but -1 does here
constexpr long kDescriptor = 1;

}  // namespace

extern "C" {

// The PS1 opens the card's BIOS events and starts the PS1's card library here (US 0x8004743C)
void InitializeMemoryCardSystem(void)
{
}

// The PS1's check (US 0x80047674) takes 4 calls at best. Here the first call answers, 1 for the first port and 4
// (no card) for the second, and stays at phase 12 until the game starts the check over with `card->_00 = 0`.
uint32_t CheckMemoryCard(MainMemoryCardState* object)
{
    MainMemoryCardControl* state = reinterpret_cast<MainMemoryCardControl*>(object);
    if (state->control.phase == 0) {
        g_memoryCardStatus = object->slot == 0 ? 1 : 4;
        state->control.phase = 12;
        if (object->slot != 0) {
            state->control.cardInfoFailed = 1;
        }
    }
    return g_memoryCardStatus;
}

// The save files of the 5 save slots the menus show, as the PS1 lists them from the card (US 0x80047FE0), a block each.
int ScanMemoryCardSaveFiles(MainMemoryCardState* state, struct DIRENTRY* directory)
{
    int count = 0;
    RefreshSaveSlots();
    state->fileSlots = 0;
    for (int slot = 0; slot < MAIN_MEMORY_CARD_FILE_COUNT; ++slot) {
        if (!SaveSlotUsed(slot)) {
            continue;
        }
        DIRENTRY* file = &directory[count++];
        std::memset(file, 0, sizeof(*file));
        std::snprintf(file->name, sizeof(file->name), "BASLUS-01140-DASH2%d", slot);
        file->size = kBlockSize;
        state->fileSlots = uint16_t(state->fileSlots | 1u << slot);
        state->files[slot] = file;
    }
    state->fileCount = uint8_t(count);
    state->totalSizeBytes = uint32_t(count * kBlockSize);
    state->blocksUsed = uint16_t(count);
    return count;
}

long ReadSaveFileBytes(const MainMemoryCardState*, int slot, void* buffer, long size)
{
    return ReadSaveSlot(slot, buffer, uint32_t(size)) ? size : 0;
}

long BeginSaveFileRead(MainMemoryCardState* state, int slot, void* buffer, long size)
{
    s_transfer = ReadSaveSlot(slot, buffer, uint32_t(size)) ? 1 : 2;
    state->descriptor = kDescriptor;
    return kDescriptor;
}

// As on the PS1, a new save shows as used only after the next scan of the card
int BeginSaveFileWrite(MainMemoryCardState* state, int slot, void* buffer, int size)
{
    game_data::write_save(slot, static_cast<const char*>(buffer), uint32_t(size));
    s_transfer = 0;
    state->descriptor = kDescriptor;
    return int(kDescriptor);
}

// 0 until a save's file is written, as the PS1 gives while the card is busy
uint32_t FinishMemoryCardTransfer(const MainMemoryCardState*)
{
    if (s_transfer == 0) {
        const game_data::WriteResult write = game_data::last_write_result();
        s_transfer = write == game_data::WriteResult::kWritten ? 1 : write == game_data::WriteResult::kFailed ? 2 : 0;
    }
    g_memoryCardStatus = s_transfer;
    return g_memoryCardStatus;
}

// The card is always formatted, so the format the save menu offers for an unformatted card never comes
int FormatMemoryCard(const MainMemoryCardState*)
{
    return 1;
}

}  // extern "C"
