#ifndef AURDRAW_H
#define AURDRAW_H

class Vector;

// [INFERRED] compiled-out debug lines, as K2's aurdraw.h
static inline void AurDrawLine(const Vector& vStart, const Vector& vEnd)
{
}

static inline void AurDrawLine(const Vector& vStart, const Vector& vEnd, int nColor)
{
}

// [INFERRED] The Android build names AurDrawSphere(float, Vector const&, Vector const&) and holds no caller of it.
static inline void AurDrawSphere(float fRadius, const Vector& vCenter, const Vector& vColor)
{
}

// [INFERRED] The Android build keeps AurPrintf(char const*, ...) with an empty body and no caller; the PC release
// holds neither the function nor a call. Its lines compile out here (K2: aurora.h AurPrintf, aurfont.cpp).
static inline void AurPrintf(const char* szFormat, ...)
{
}

#endif
