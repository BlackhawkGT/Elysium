#include "ps1_libsn.h"
#include "ps1_libapi.h"
#include "main_thread_images.h"

/* 0x80012944 */
void LoadTaskExecutable(uint32_t index, char *filename)
{
    uint8_t header[16];
    uint8_t *destination;
    int descriptor;

    descriptor = PCopen(filename, 0, 0);
    PCread(descriptor, (char *)header, 16);
    PCread(descriptor, (char *)&g_cooperativeTasks[index].image.executable, 60);
    PCread(descriptor, (char *)g_cooperativeTasks[index].image.executable.loadAddress, 1972);
    destination = g_cooperativeTasks[index].image.executable.loadAddress;
    while (PCread(descriptor, (char *)destination, 2048) == 2048)
        destination += 2048;
    PCclose(descriptor);
    FlushCache();
    CreateCooperativeTask(index, g_cooperativeTasks[index].image.executable.entryPoint);
}
