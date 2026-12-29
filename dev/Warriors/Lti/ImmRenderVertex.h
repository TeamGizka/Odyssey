#ifndef IMMRENDERVERTEX_H
#define IMMRENDERVERTEX_H

#include "Lti/ImmRender.h"

///////////////////////////////////////////////////////////////////////////////
//  The kinds of vertices the immediate mode sends: a position with a texture
//  coordinate and a colour, or with one to four texture coordinates.
///////////////////////////////////////////////////////////////////////////////

// The streams of the texture coordinates after the first
#define IMMRENDER_STREAM_TEXCOORD1      4
#define IMMRENDER_STREAM_TEXCOORD2      5
#define IMMRENDER_STREAM_TEXCOORD3      6

#define IMMRENDER_STRIDE_VTC            24
#define IMMRENDER_STRIDE_VT             20
#define IMMRENDER_STRIDE_VT2            28
#define IMMRENDER_STRIDE_VT3            36
#define IMMRENDER_STRIDE_VT4            44

class ImmRenderVTC : public ImmRender
{
public:
    ImmRenderVTC();
    virtual void SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1);
    virtual void SetVertexData4f(Aurora::AuroraStreamMode nMode, float f0, float f1, float f2, float f3);
    virtual void SetVertexDataDW(Aurora::AuroraStreamMode nMode, DWORD dwValue);
};

class ImmRenderVT : public ImmRender
{
public:
    ImmRenderVT();
    virtual void SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1);
    virtual void SetVertexData4f(Aurora::AuroraStreamMode nMode, float f0, float f1, float f2, float f3);
    virtual void SetVertexDataDW(Aurora::AuroraStreamMode nMode, DWORD dwValue) {}
};

class ImmRenderVT2 : public ImmRender
{
public:
    ImmRenderVT2();
    virtual void SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1);
    virtual void SetVertexData4f(Aurora::AuroraStreamMode nMode, float f0, float f1, float f2, float f3);
    virtual void SetVertexDataDW(Aurora::AuroraStreamMode nMode, DWORD dwValue) {}
};

class ImmRenderVT3 : public ImmRender
{
public:
    ImmRenderVT3();
    virtual void SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1);
    virtual void SetVertexData4f(Aurora::AuroraStreamMode nMode, float f0, float f1, float f2, float f3);
    virtual void SetVertexDataDW(Aurora::AuroraStreamMode nMode, DWORD dwValue) {}
};

class ImmRenderVT4 : public ImmRender
{
public:
    ImmRenderVT4();
    virtual void SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1);
    virtual void SetVertexData4f(Aurora::AuroraStreamMode nMode, float f0, float f1, float f2, float f3);
    virtual void SetVertexDataDW(Aurora::AuroraStreamMode nMode, DWORD dwValue) {}
};

#endif
