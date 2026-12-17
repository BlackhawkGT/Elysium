#include "ps1_libsn.h"
#include "ps1_libapi.h"
#include "main_thread_images.h"

/* 0x80012A28 */
void LoadCurrentTaskExecutable(char *filename)
{
    uint8_t header[16];
    uint8_t *destination;
    int descriptor;
    int bytesRead;

    descriptor = PCopen(filename, 0, 0);
    PCread(descriptor, (char *)header, 16);
    PCread(descriptor, (char *)&g_currentTask->image.executable, 60);
    PCread(descriptor, (char *)g_currentTask->image.executable.loadAddress, 1972);
    destination = g_currentTask->image.executable.loadAddress;
    do {
        bytesRead = PCread(descriptor, (char *)destination, 2048);
        destination += 2048;
    } while (bytesRead == 2048);
    PCclose(descriptor);
    FlushCache();
    RestartCurrentTask(g_currentTask->image.executable.entryPoint);
}
