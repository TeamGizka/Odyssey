///////////////////////////////////////////////////////////////////////////////
//  mgobject.cpp
//
//  CMGObject: the base of every object of the flying mini-game.
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "exobase.h"
#include "../Aurora/aurora.h"
#include "../Aurora/auremitter.h"
#include "../Warriors/cdtree.h"
#include "mgobject.h"
#include "cminigame.h"

extern CAurScene* g_pScene;
CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

char* CMGObject::m_sElementNames[4] = {"NONE", "BODY", "MIND", "SPIRIT"};
//

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00686240
CMGObject::CMGObject()
{
    memset(m_lstPrimWeapHooks.m_pList, 0, m_lstPrimWeapHooks.m_nAllocated);
    memset(m_lstSecWeapHooks.m_pList, 0, m_lstSecWeapHooks.m_nAllocated);

    m_nState = MGOBJECT_STATE_INACTIVE;
    m_fSpeed = 0.0f;
    m_fRadius = 0.0f;
    m_pModel = NULL;
    m_bOnScreen = false;
    m_pCdTree = NULL;
    m_nDamage = 0;
    m_nMaxDamage = 0;
    m_pDoneDieCallBack = NULL;
    m_pDoneSpawnCallBack = NULL;
    m_nHitDamage = 0;
    m_nTeam = 0;
    m_sDeathSound = NULL;
    m_eElement = MG_ELEMENT_NONE;
    m_nFlashTime = 0;
    m_nDamageLevel = -1;
    m_bOwnsModel = true;
}

// PC 0x00685D80
CMGObject::~CMGObject()
{
    if (m_pModel != NULL)
    {
        delete m_pModel;
        m_pModel = NULL;
    }
    if (m_pCdTree != NULL)
    {
        delete m_pCdTree;
        m_pCdTree = NULL;
    }
}

// PC 0x00685AA0
inline int CMGObject::EnumPrimWeapHooks(CAurPart* pPart)
{
    return strnicmp("WeapHook_prim", pPart->Name(), 13) == 0;
}

// PC 0x00685AD0
inline int CMGObject::EnumSecWeapHooks(CAurPart* pPart)
{
    return strncmp("WeapHook_sec", pPart->Name(), 12) == 0;
}

// PC 0x00686340
int CMGObject::Spawn(char* sModel, Vector& vPosition, float fSpeed, int nMaxDamage, int nHitDamage, int nTeam, CMGElement eElement)
{
    int nResult;

    if (m_pModel != NULL)
    {
        delete m_pModel;
        m_pModel = NULL;
    }
    if (m_pCdTree != NULL)
    {
        delete m_pCdTree;
        m_pCdTree = NULL;
    }

    m_pModel = NewCAurObject(sModel, "", NULL, NULL, NULL);
    m_pCdTree = new CCdTree();
    m_pCdTree->BuildUnknown((Gob*)m_pModel, FALSE);

    if (m_pModel != NULL)
    {
        m_pModel->SetPosition(vPosition);
        m_pModel->AnimateExternal(0.000001f);
        Activate();
        m_fSpeed = fSpeed;

        Vector vMinimum;
        Vector vMaximum;
        m_pModel->GetLooseBoundingBox(vMinimum, vMaximum);
        m_fRadius = (magnitude(vMaximum - vMinimum) * 0.5f);

        m_cResRef = sModel;
        m_nMaxDamage = nMaxDamage;
        m_nHitDamage = nHitDamage;
        m_nTeam = nTeam;
        m_nDamage = 0;

        m_lstPrimWeapHooks.SetSize(0);
        m_lstSecWeapHooks.SetSize(0);
        m_pModel->EnumParts(EnumPrimWeapHooks, &m_lstPrimWeapHooks);
        m_pModel->EnumParts(EnumSecWeapHooks, &m_lstSecWeapHooks);
        qsort(m_lstPrimWeapHooks.m_pList, m_lstPrimWeapHooks.m_nCount, sizeof(CAurPart*), CompAurPart);
        qsort(m_lstSecWeapHooks.m_pList, m_lstSecWeapHooks.m_nCount, sizeof(CAurPart*), CompAurPart);

        m_cSoundCue.Stop(TRUE);
        m_eElement = eElement;
        nResult = 1;
    }
    else
    {
        delete m_pCdTree;
        m_pCdTree = NULL;
        m_cResRef = "";
        nResult = 0;
    }
    return nResult;
}

// PC 0x00685B00
void CMGObject::Update(float fDeltaTime)
{
    if (m_pModel != NULL)
    {
        m_bOnScreen = g_pMiniGame->InScreen(m_pModel->GetPosition(), m_fRadius);
        if (m_nState == MGOBJECT_STATE_ACTIVE)
        {
            if (!m_bOnScreen)
            {
                Deactivate();
                return;
            }
        }
        if (m_bOnScreen)
        {
            m_nState = MGOBJECT_STATE_ACTIVE;
        }

        if (m_nFlashTime > 0)
        {
            if (--m_nFlashTime <= 0)
            {
                m_pModel->DeleteLocalMaterial();
            }
        }
    }
    else
    {
        m_nState = MGOBJECT_STATE_INACTIVE;
    }
}

// PC 0x00685E20
void CMGObject::Activate()
{
    m_pModel->AttachToScene(g_pScene, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    m_pDoneSpawnCallBack = NULL;
    m_pDoneDieCallBack = m_pModel->RegisterStringCallBack(DoneDie, "donedie", this, 10.0f, true);
    if (!m_pModel->PlayAnimation("spawn", 1.0f, 1, 0.0f, -1.0f, NULL))
    {
        m_pModel->PlayAnimation("pause", 1.0f, 0, 0.0f, -1.0f, NULL);
    }
    else
    {
        m_pDoneSpawnCallBack = m_pModel->RegisterStringCallBack(DoneSpawn, "donespawn", this, 10.0f, true);
    }
    m_nDamageLevel = 0;
    m_nState = MGOBJECT_STATE_SPAWNING;
}

// PC 0x00685B90
void CMGObject::Deactivate()
{
    if (m_nState != MGOBJECT_STATE_INACTIVE)
    {
        m_nState = MGOBJECT_STATE_INACTIVE;
        if (m_pModel != NULL)
        {
            m_pModel->AttachToScene(NULL, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
        }
        if (m_bOwnsModel)
        {
            if (g_pMiniGame != NULL && g_pMiniGame->m_pPlayerShips != NULL)
            {
                if (m_pModel != NULL)
                {
                    delete m_pModel;
                    m_pModel = NULL;
                }
            }
            if (m_pCdTree != NULL)
            {
                delete m_pCdTree;
                m_pCdTree = NULL;
            }
        }
    }
}

// PC 0x00686610
CMGProjectile* CMGObject::Fire(CMGWeaponDef nWeapon, CMGWeaponId eWeaponId, int nHook)
{
    CMGProjectile* pResult = NULL;
    if (nWeapon != -1)
    {
        pResult = g_pMiniGame->SpawnWeapon(nWeapon, GetWeaponHook(eWeaponId, nHook), m_nTeam, m_eElement);
        switch (eWeaponId)
        {
        case MG_WEAPON_PRIMARY:
            m_pModel->PlayAnimation("Fire_prim", 1.0f, 1, 0.0f, -1.0f, NULL);
            break;
        case MG_WEAPON_SECONDARY:
            m_pModel->PlayAnimation("fire_sec", 1.0f, 1, 0.0f, -1.0f, NULL);
            break;
        }
    }
    return pResult;
}

// PC 0x00685EE0
Vector& CMGObject::GetWeaponHook(CMGWeaponId eWeaponId, int nHook)
{
    static Vector rv;
    Quaternion qOrientation;
    CAurPart* pHook;

    switch (eWeaponId)
    {
    case MG_WEAPON_PRIMARY:
        pHook = m_lstPrimWeapHooks[nHook];
        break;
    case MG_WEAPON_SECONDARY:
        pHook = m_lstSecWeapHooks[nHook];
        break;
    default:
        EXOWARNING(FALSE, "CMGObject::GetWeaponHook(): Unknown weapon id");
        rv.m_fX = rv.m_fY = rv.m_fZ = 0.0f;
        return rv;
    }

    if (pHook == NULL)
    {
        rv.m_fX = rv.m_fY = rv.m_fZ = 0.0f;
        return rv;
    }

    pHook->GetWorld(rv, qOrientation);
    return rv;
}

// PC 0x00685FC0
bool CMGObject::TakeDamage(int nDamage)
{
    bool bResult;
    if (m_nMaxDamage == MGOBJECT_INDESTRUCTIBLE)
    {
        bResult = false;
    }
    else
    {
        m_nDamage += nDamage;
        if (m_nDamage >= m_nMaxDamage)
        {
            m_cSoundCue.Stop(TRUE);
            g_pExoSound->Play3DCue(&m_cSoundCue, m_sDeathSound, GetPosition(), SOUND_CUE_DEFAULT_FLAGS);
            if (m_pDoneSpawnCallBack != NULL)
            {
                m_pModel->DeregisterStringCallback(m_pDoneSpawnCallBack);
                m_pDoneSpawnCallBack = NULL;
            }
            if (m_cResRef == "C_SiegeSAM_")
            {
                m_pModel->PlayAnimation("die", 0.66f, 1, 0.0f, -1.0f, NULL);
                m_nState = MGOBJECT_STATE_DYING;
            }
            else
            {
                m_pModel->DeleteLocalMaterial();
                if (!m_pModel->PlayAnimation("die", 1.0f, 1, 0.0f, -1.0f, NULL))
                {
                    Deactivate();
                }
                else
                {
                    m_nState = MGOBJECT_STATE_DYING;
                }
            }
            bResult = true;
        }
        else
        {
            int nDamageLevel = (int)((float)m_nDamage / (float)m_nMaxDamage * 100.0f) / 25;
            if (nDamageLevel != m_nDamageLevel)
            {
                static char sAnimName[] = "damage0 ";
                sAnimName[7] = '0' + nDamageLevel;
                m_pModel->PlayAnimation(sAnimName, 1.0f, 1, 0.0f, -1.0f, NULL);
                m_nDamageLevel = nDamageLevel;
            }

            if ((!IsProjectile() || IsShield()) && !(m_cResRef == "MG_095_SpiritS"))
            {
                m_nFlashTime = 2;
                m_pModel->SetLocalMaterial("om_MGFlash");
            }
            bResult = false;
        }
    }
    return bResult;
}

// PC 0x006861C0
bool CMGObject::InRange(CMGObject* pOther)
{
    Vector vDelta = pOther->GetPosition() - GetPosition();
    float fRange = pOther->m_fRadius + m_fRadius;
    if (magnitude(vDelta) < fRange)
    {
        return true;
    }
    return false;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00685C00
Vector CMGObject::GetPosition()
{
    if (m_pModel != NULL)
    {
        return m_pModel->GetPosition();
    }

    Vector vPosition(0.0f, 0.0f, 0.0f);
    EXOWARNING(FALSE, "CMGObject::GetPosition(): The model for this CMGObject is NULL.");
    return vPosition;
}

// PC 0x00685C80
void CMGObject::DoneSpawn(CAurObject* pObject, char* sEvent, void* pData, void* pUserData)
{
    CMGObject* pThis = (CMGObject*)pData;

    if (pThis->m_nState == MGOBJECT_STATE_SPAWNING ||
        pThis->m_nState == MGOBJECT_STATE_ACTIVE ||
        pThis->m_nState == MGOBJECT_STATE_INVULNERABLE)
    {
        if (!pThis->m_pModel->PlayAnimation("pause", 1.0f, 0, 0.0f, -1.0f, NULL))
        {
            pThis->TakeDamage(MG_DESTROY_DAMAGE);
        }
    }
}

// PC 0x00685CD0
void CMGObject::DoneDie(CAurObject* pObject, char* sEvent, void* pData, void* pUserData)
{
    CMGObject* pThis = (CMGObject*)pData;

    if (pThis->m_cResRef != "C_SiegeSAM_")
    {
        pThis->Deactivate();
    }
}

void CMGObject::DoneExplode(CAurObject* pObject, char* sEvent, void* pData, void* pUserData)
{
    pObject->ClearObjectFlags(Gob::GOB_FLAG_TEST_VISIBILITY);
}

// PC 0x00685CF0
bool CMGObject::IsOnScreen()
{
    return g_pMiniGame->InScreen(m_pModel->GetPosition(), m_fRadius);
}

// PC 0x00685D20
int CMGObject::CompAurPart(const void* pFirst, const void* pSecond)
{
    CAurPart* pFirstPart = *(CAurPart**)pFirst;
    CAurPart* pSecondPart = *(CAurPart**)pSecond;
    char* sFirst = pFirstPart->Name();
    char* sSecond = pSecondPart->Name();
    int nLength = strlen(sFirst);
    int nFirst = atoi(&sFirst[nLength - 2]);
    int nSecond = atoi(&sSecond[nLength - 2]);

    return nFirst - nSecond;
}
