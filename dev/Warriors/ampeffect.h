#ifndef _AMPEFFECT_H_
#define _AMPEFFECT_H_

#include "exoresman.h"

class CInterpNodeBase;

#define RESTYPE_AMP                 3024

#define AMPEFFECT_MAX_EFFECTS       8
#define AMP_CURVE_SIZE              256

///////////////////////////////////////////////////////////////////////////////
//  CAmpEffect
//
//  The stack of AMP files: the brighten curves of the screen.
///////////////////////////////////////////////////////////////////////////////
class CAmpEffect
{
public:
    static BOOL LoadAmpFileToArrays(const CResRef& cResRef, unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue);
    static BOOL Create(const CResRef& cResRef, float fBlendTime);
    static void ClearAll();
    static void Remove(CResRef& cResRef);
    static void RemoveTop();

    static float m_fEffectStackBlendTimes[AMPEFFECT_MAX_EFFECTS];
    static int m_nNumActive;
    static CInterpNodeBase* m_pInterpOff;
    static CResRef m_rrEffectStack[AMPEFFECT_MAX_EFFECTS];
};

#endif
