#ifndef IMMRENDER_H
#define IMMRENDER_H

#include <d3d9.h>
#include "../../Aurora/aurrenderdx.h"

// Immediate-mode primitives drawn through a dynamic vertex buffer.
class ImmRender
{
public:
    virtual void SetData2f(Aurora::AuroraStreamMode nMode, float f0, float f1) = 0;
    virtual void SetData4f(Aurora::AuroraStreamMode nMode, float f0, float f1, float f2, float f3) = 0;
    virtual void SetData3f(Aurora::AuroraStreamMode nMode, float f0, float f1, float f2) = 0;
    ~ImmRender() {}

    void Init(unsigned long nVertices);
    void Destroy();
    void Begin(Aurora::AuroraPrimitiveTypes nType);
    void End(unsigned long nFlags);
};

#endif
