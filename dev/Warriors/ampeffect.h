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
    static int LoadAmpFileToArrays(const CResRef& cResRef, unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue);
    static int Create(const CResRef& cResRef, float fBlendTime);
    static void ClearAll();
    static void Remove(CResRef& cResRef);
    static void RemoveTop();
    static void RemoveInterpNode();

    static float m_fBlendTimes[AMPEFFECT_MAX_EFFECTS];
    static int m_nNumEffects;
    static CInterpNodeBase* m_pInterpNode;
    static CResRef m_cResRefs[AMPEFFECT_MAX_EFFECTS];
};

#endif
