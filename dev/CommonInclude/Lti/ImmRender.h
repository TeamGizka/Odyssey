#ifndef IMMRENDER_H
#define IMMRENDER_H

#include <d3d9.h>
#include "../../Aurora/aurrenderdx.h"

// Immediate-mode primitives drawn through a dynamic vertex buffer.
class ImmRender
{
public:
    virtual void SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1) = 0;
    virtual void SetVertexData4f(Aurora::AuroraStreamMode nMode, float f0, float f1, float f2, float f3) = 0;
    virtual void SetVertexDataDW(Aurora::AuroraStreamMode nMode, DWORD dwValue) = 0;
    ImmRender()
    {
        m_pBuffer = NULL;
        m_pVertex = NULL;
    }
    ~ImmRender() { Destroy(); }

    void Init(unsigned long nVertices);
    void Destroy();
    bool Begin(Aurora::AuroraPrimitiveTypes nType);
    void End(unsigned long nVertices);
    void advanceVertex();

    IDirect3DVertexBuffer9* m_pBuffer;      // +4
    BYTE* m_pVertex;                        // +8, the next vertex of the locked buffer
    UINT m_nStride;                         // +12
    UINT m_nVertices;                       // +16
    UINT m_nMaxVertices;                    // +20
    Aurora::AuroraPrimitiveTypes m_nType;   // +24

    static DWORD dwDefColor;                // the colour of a vertex that is sent without one
};

#endif
