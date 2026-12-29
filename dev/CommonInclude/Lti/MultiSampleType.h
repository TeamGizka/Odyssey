#ifndef MULTISAMPLETYPE_H
#define MULTISAMPLETYPE_H

#include <d3d9.h>
#include "linklist2.h"

// A multisample type of a display mode (20 bytes).
class MultiSampleType : public LinkList2<MultiSampleType>
{
public:
    D3DMULTISAMPLE_TYPE m_eType;            // +16
};

#endif
