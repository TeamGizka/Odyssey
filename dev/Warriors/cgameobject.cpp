///////////////////////////////////////////////////////////////////////////////
//  cgameobject.cpp
//
//  The base of every object of the game world.
///////////////////////////////////////////////////////////////////////////////

#include "cgameobject.h"

// PC 0x004D8030
CGameObject::CGameObject()
{
    m_aBitArray[0] = 0;
    m_sTag = "";
    m_oidLastAttacker.Invalidate();
    m_oidLastTarget.Invalidate();
    m_bClearingEffects = FALSE;
    m_pStaticCResObject = NULL;
    m_pnLastDamageAmount = NULL;
    m_nRoom = GAMEOBJECT_ROOM_UNKNOWN;
}

// PC 0x004D80D0
void CGameObject::Init()
{
    m_aBitArray[0] = 0;
    m_nRoom = GAMEOBJECT_ROOM_UNKNOWN;
    m_oidSelf.Invalidate();
    m_pStaticCResObject = NULL;
    SetBit(GAMEOBJECT_BIT_UNTARGETABLE);

    m_pnLastDamageAmount = new int[GAMEOBJECT_NUM_DAMAGE_TYPES];
    int i = 0;
    do
    {
        m_pnLastDamageAmount[i] = 0;
        i++;
    } while (i < GAMEOBJECT_NUM_DAMAGE_TYPES);
}

// PC 0x004D8120
void CGameObject::SetParents()
{
    CGameObject_Positional* pPositional = GetCGameObject_Positional();
    if (pPositional)
    {
        pPositional->m_pParent = this;
    }

    CGameObject_Inventory* pInventory = GetCGameObject_Inventory();
    if (pInventory)
    {
        pInventory->m_pParent = this;
    }

    CGameObject_AI* pAI = GetCGameObject_AI();
    if (pAI)
    {
        pAI->m_pParent = this;
    }

    CGameObject_Effects* pEffects = GetCGameObject_Effects();
    if (pEffects)
    {
        pEffects->m_pParent = this;
    }

    CGameObject_VisualEffects* pVisualEffects = GetCGameObject_VisualEffects();
    if (pVisualEffects)
    {
        pVisualEffects->m_pParent = this;
    }

    CGameObject_SoundSource* pSoundSource = GetCGameObject_SoundSource();
    if (pSoundSource)
    {
        pSoundSource->m_pParent = this;
    }
}

// PC 0x004D8A20
void CGameObject::Activate()
{
    SetBit(GAMEOBJECT_BIT_ACTIVE);

    if (GetCGameObject_AI())
    {
        GetCGameObject_AI()->ActivateAI();
    }
}

// PC 0x004D8A50
void CGameObject::Deactivate(int bKeepActive)
{
    if (!bKeepActive)
    {
        ClearBit(GAMEOBJECT_BIT_ACTIVE);
    }

    if (GetCGameObject_AI())
    {
        GetCGameObject_AI()->DeactivateAI();
    }

    if (GetCGameObject_SoundSource())
    {
        GetCGameObject_SoundSource()->CleanUp();
    }

    if (GetCGameObject_Inventory())
    {
        GetCGameObject_Inventory()->RemoveAll();
    }
}

// PC 0x004D8AC0
int CGameObject::GetLastDamageAmountByType(int nDamageType)
{
    if (nDamageType >= 0 && nDamageType < GAMEOBJECT_NUM_DAMAGE_TYPES)
    {
        return m_pnLastDamageAmount[nDamageType];
    }
    return 0;
}

// PC 0x004D8AE0
void CGameObject::SetLastDamageAmount(int nDamageType, int nAmount)
{
    if (nDamageType >= 0 && nDamageType < GAMEOBJECT_NUM_DAMAGE_TYPES)
    {
        for (int i = 0; i < GAMEOBJECT_NUM_DAMAGE_TYPES; i++)
        {
            m_pnLastDamageAmount[i] = 0;
        }
        m_pnLastDamageAmount[nDamageType] = nAmount;
    }
}

// PC 0x004D8DA0
CGameObject::~CGameObject()
{
    Clean();
}
