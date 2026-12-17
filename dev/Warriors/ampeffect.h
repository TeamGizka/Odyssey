#ifndef _AMPEFFECT_H_
#define _AMPEFFECT_H_

class CResRef;

///////////////////////////////////////////////////////////////////////////////
//  CAmpEffect
//
//  The stack of AMP settings: the declaration the script commands need.
///////////////////////////////////////////////////////////////////////////////

class CAmpEffect
{
public:
    static int Create(const CResRef& cResRef, float fBlendTime);
    static void Remove(CResRef& cResRef);
    static void RemoveTop();
};

#endif
