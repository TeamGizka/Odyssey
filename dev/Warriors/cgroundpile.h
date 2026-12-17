#ifndef _CGROUNDPILE_H_
#define _CGROUNDPILE_H_

#include "cgameobject.h"

class CGameObject_Inventory;

///////////////////////////////////////////////////////////////////////////////
//  CGroundPile
//
//  Items lying on the ground: the declaration the script commands need.
///////////////////////////////////////////////////////////////////////////////

class CGroundPile : public CGameObject
{
public:
    CGroundPile();

    virtual void CreateStaticCResObject();

    void Init(CGameObject_Inventory* pInventory, const Vector& vPosition, const Vector& vOrientation);
    void Init(int nItem, int nCount, const Vector& vPosition, const Vector& vOrientation, unsigned char nCondition, unsigned int nTimeout);
    void Activate();
    void Hide();
    void UnHide();

    unsigned char m_pReserved64[72];        // +64, not named yet
};

#endif
