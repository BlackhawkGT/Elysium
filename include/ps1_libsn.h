#ifndef MML2_PS1_LIBSN_H
#define MML2_PS1_LIBSN_H

int PCopen(char *name, int flags, int permissions);
int PCread(int descriptor, char *buffer, int size);
int PCclose(int descriptor);

#endif
