///////////////////////////////////////////////////////////////////////////////
//  stats.cpp
//
//  The memory and frame rate figures the debug displays read.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>

#include "exobase.h"
#include "../Math3D/math3d.h"

int checkroommem = 0;
int checkroomnum = 0;
FILE* checkroomFile = NULL;
int memoryused = 0;
int memoryusedactual = 0;
int maxmemoryused = 0;
float g_fDisplayFPS = 0.0f;
