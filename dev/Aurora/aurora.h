#ifndef AURORA_H
#define AURORA_H

extern float DeltaT;

void safestrcpy(char* sDest, const char* sSource, int nSize);
void safesprintf(char* sDest, int nSize, const char* sFormat, ...);

#endif
