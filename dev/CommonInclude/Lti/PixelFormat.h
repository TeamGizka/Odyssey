#ifndef PIXELFORMAT_H
#define PIXELFORMAT_H

#include <d3d9.h>
#include "linklist2.h"

// What a pixel format of a display mode can be used for
#define PIXEL_FORMAT_RGB                0x001
#define PIXEL_FORMAT_ALPHA              0x002
#define PIXEL_FORMAT_DEPTH              0x004
#define PIXEL_FORMAT_STENCIL            0x008
#define PIXEL_FORMAT_DEPTHSTENCIL       0x200
#define PIXEL_FORMAT_TEXTURE            0x400
#define PIXEL_FORMAT_RENDERTARGET       0x800

// A texture or depth format of a display mode (28 bytes).
class PixelFormat : public LinkList2<PixelFormat>
{
public:
    D3DFORMAT m_eFormat;                    // +16
    BYTE m_nRgbBits;                        // +20
    BYTE m_nAlphaBits;                      // +21
    BYTE m_nDepthBits;                      // +22
    BYTE m_nStencilBits;                    // +23
    DWORD m_dwFlags;                        // +24
};

#endif
