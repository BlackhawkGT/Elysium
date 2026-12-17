/* The C source's file tables (stages, program parts, special weapons), put back as at start when their file loads. */
#include <stdlib.h>
#include <string.h>

extern const FileTable *const g_fileTableLists[];

static unsigned char **s_kept;

void KeepFileTables(void)
{
    const FileTable *const *list;
    const FileTable *table;
    size_t count = 0, n = 0;
    for (list = g_fileTableLists; *list; ++list) {
        for (table = *list; table->file; ++table) {
            ++count;
        }
    }
    s_kept = malloc(count * sizeof(*s_kept));
    for (list = g_fileTableLists; *list; ++list) {
        for (table = *list; table->file; ++table, ++n) {
            s_kept[n] = malloc(table->size);
            memcpy(s_kept[n], table->table, table->size);
        }
    }
}

void PutBackFileTables(const char *file)
{
    const FileTable *const *list;
    const FileTable *table;
    size_t n = 0;
    for (list = g_fileTableLists; *list; ++list) {
        for (table = *list; table->file; ++table, ++n) {
            if (strcmp(table->file, file) == 0) {
                memcpy(table->table, s_kept[n], table->size);
            }
        }
    }
}
