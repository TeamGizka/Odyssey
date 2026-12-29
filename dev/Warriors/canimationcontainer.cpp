///////////////////////////////////////////////////////////////////////////////
//  canimationcontainer.cpp
//
//  The table of the animations: speeds, priorities, the versions other states
//  of a creature use, the modifications and the twitch groups.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "exobase.h"
#include "exoresman.h"
#include "exo2da.h"
#include "../Math3D/math3d.h"
#include "canimationcontainer.h"
#include "CCreature.h"

// Columns of animations.2da
#define ANIMATIONS_COL_NAME             1
#define ANIMATIONS_COL_SPEED            2
#define ANIMATIONS_COL_NEUTRAL          3
#define ANIMATIONS_COL_INJURED          4
#define ANIMATIONS_COL_PRIORITY         5
#define ANIMATIONS_COL_LOOPING          6
#define ANIMATIONS_COL_NOLOOKAT         8
#define ANIMATIONS_COL_TRANSTIME        9
#define ANIMATIONS_COL_MALE             10
#define ANIMATIONS_COL_FEMALE           11
#define ANIMATIONS_COL_TWITCHGROUP      12
#define ANIMATIONS_COL_MODIFIES         16
#define ANIMATIONS_COL_MODFLAGS         17
#define ANIMATIONS_COL_TWITCHWEIGHT     18
#define ANIMATIONS_COL_MOVESPEED        20
#define ANIMATIONS_COL_IGNOREWALKMESH   26

// What Load keeps of a row while it links the rows.
struct CAnimationLoadStruct
{
    int m_nPrevModification;                // +0
    BOOL m_bLinked;                          // +4
    int m_nTwitchGroup;                     // +8
    int m_nNumModified;                     // +12
};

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

// PC 0x004053A0
CAnimationContainer::CAnimationContainer()
{
}

// PC 0x004053B0
CAnimationContainer::~CAnimationContainer()
{
    delete[] m_pAnimations;
}

// PC 0x00405430
void CAnimationContainer::Load()
{
    int nModified;
    int i;
    int nValue;
    float fValue;
    CExoString sValue;

    C2DA* pTable = new C2DA("animations", FALSE);
    pTable->Load2DArray();
    m_nNumAnimations = pTable->GetNumRows();
    m_pAnimations = new CAnimationStruct[m_nNumAnimations];
    CAnimationLoadStruct* pLoad = new CAnimationLoadStruct[m_nNumAnimations];

    for (i = 0; i < m_nNumAnimations; i++)
    {
        pLoad[i].m_nPrevModification = -1;
        pLoad[i].m_bLinked = FALSE;
        pLoad[i].m_nTwitchGroup = 0;
        pLoad[i].m_nNumModified = 0;
        m_pAnimations[i].m_nNextModification = -1;
        m_pAnimations[i].m_bTwitchOverplayed = FALSE;

        pTable->GetCExoStringEntry(i, ANIMATIONS_COL_NAME, &sValue);
        m_pAnimations[i].m_sName = sValue;
        m_pAnimations[i].m_fSpeed = 1.0f;
        if (pTable->GetFLOATEntry(i, ANIMATIONS_COL_SPEED, &fValue))
        {
            m_pAnimations[i].m_fSpeed = fValue;
        }
        m_pAnimations[i].m_nNeutralVersion = -1;
        if (pTable->GetINTEntry(i, ANIMATIONS_COL_NEUTRAL, &nValue))
        {
            m_pAnimations[i].m_nNeutralVersion = nValue;
        }
        m_pAnimations[i].m_nInjuredVersion = -1;
        if (pTable->GetINTEntry(i, ANIMATIONS_COL_INJURED, &nValue))
        {
            m_pAnimations[i].m_nInjuredVersion = nValue;
        }
        m_pAnimations[i].m_nPriorityType = 0;
        if (pTable->GetINTEntry(i, ANIMATIONS_COL_PRIORITY, &nValue))
        {
            m_pAnimations[i].m_nPriorityType = nValue;
        }
        m_pAnimations[i].m_bLooping = FALSE;
        if (pTable->GetINTEntry(i, ANIMATIONS_COL_LOOPING, &nValue) && nValue)
        {
            m_pAnimations[i].m_bLooping = TRUE;
        }
        m_pAnimations[i].m_bNoLookAt = FALSE;
        if (pTable->GetINTEntry(i, ANIMATIONS_COL_NOLOOKAT, &nValue) && nValue)
        {
            m_pAnimations[i].m_bNoLookAt = TRUE;
        }
        m_pAnimations[i].m_bIgnoreWalkmesh = FALSE;
        if (pTable->GetINTEntry(i, ANIMATIONS_COL_IGNOREWALKMESH, &nValue) && nValue)
        {
            m_pAnimations[i].m_bIgnoreWalkmesh = TRUE;
        }
        m_pAnimations[i].m_fTransTime = -1.0f;
        if (pTable->GetFLOATEntry(i, ANIMATIONS_COL_TRANSTIME, &fValue))
        {
            m_pAnimations[i].m_fTransTime = fValue;
        }
        m_pAnimations[i].m_bMale = FALSE;
        if (pTable->GetINTEntry(i, ANIMATIONS_COL_MALE, &nValue) && nValue)
        {
            m_pAnimations[i].m_bMale = TRUE;
        }
        m_pAnimations[i].m_bFemale = FALSE;
        if (pTable->GetINTEntry(i, ANIMATIONS_COL_FEMALE, &nValue) && nValue)
        {
            m_pAnimations[i].m_bFemale = TRUE;
        }
        if (pTable->GetINTEntry(i, ANIMATIONS_COL_TWITCHGROUP, &nValue))
        {
            pLoad[i].m_nTwitchGroup = nValue;
        }
        m_pAnimations[i].m_nModFlags = 0;
        if (pTable->GetINTEntry(i, ANIMATIONS_COL_MODFLAGS, &nValue))
        {
            m_pAnimations[i].m_nModFlags = nValue;
        }

        // the animations this one modifies
        pTable->GetCExoStringEntry(i, ANIMATIONS_COL_MODIFIES, &sValue);

        int nRead = 0;
        int nOffset = 0;
        while (sscanf(sValue.CStr() + nOffset, "%d%n", &nModified, &nRead) == 1)
        {
            if (nModified < 0)
            {
                break;
            }
            nOffset += nRead;
            if (sValue.CStr()[nOffset] != 0)
            {
                nOffset++;
            }
            pLoad[i].m_nNumModified++;
            EXOASSERT(nModified < i);

            // the modifications of an animation hang on it as a list, the
            // one with the most flags first
            int nPrev = nModified;
            while (pLoad[nPrev].m_nPrevModification >= 0)
            {
                if (m_pAnimations[nPrev].m_nModFlags <= m_pAnimations[i].m_nModFlags)
                {
                    break;
                }
                nPrev = pLoad[nPrev].m_nPrevModification;
            }

            // put this one between
            int nNext = m_pAnimations[nPrev].m_nNextModification;
            m_pAnimations[nPrev].m_nNextModification = i;
            pLoad[i].m_nPrevModification = nPrev;
            m_pAnimations[i].m_nNextModification = nNext;

            if (nNext >= 0)
            {
                pLoad[nNext].m_nPrevModification = i;
            }

            // an animation that modifies several others can not be
            // modified itself
            EXOASSERT(pLoad[nPrev].m_nNumModified < 2 || nModified == nPrev);
        }

        m_pAnimations[i].m_fTwitchWeight = 0.0f;
        if (pTable->GetFLOATEntry(i, ANIMATIONS_COL_TWITCHWEIGHT, &fValue))
        {
            m_pAnimations[i].m_fTwitchWeight = fValue;
        }
        m_pAnimations[i].m_fMoveSpeedFactor = 1.0f;
        if (pTable->GetFLOATEntry(i, ANIMATIONS_COL_MOVESPEED, &fValue))
        {
            m_pAnimations[i].m_fMoveSpeedFactor = fValue;
        }
    }
    delete pTable;

    // link the animations of each twitch group
    for (i = 0; i < m_nNumAnimations; i++)
    {
        while (i < m_nNumAnimations && pLoad[i].m_bLinked)
        {
            i++;
        }
        if (i >= m_nNumAnimations)
        {
            break;
        }
        float fTotalWeight = 0.0f;
        int nGroup = pLoad[i].m_nTwitchGroup;
        int nFirst = -1;
        for (int j = i; j < m_nNumAnimations; j++)
        {
            if (pLoad[j].m_nTwitchGroup == nGroup && m_pAnimations[j].m_fTwitchWeight > 0.0f)
            {
                fTotalWeight += m_pAnimations[j].m_fTwitchWeight;
                if (nFirst < 0)
                {
                    nFirst = j;
                }
            }
        }
        int nLast = -1;
        for (int j = i; j < m_nNumAnimations; j++)
        {
            if (pLoad[j].m_nTwitchGroup == nGroup)
            {
                pLoad[j].m_bLinked = TRUE;
                if (m_pAnimations[j].m_fTwitchWeight > 0.0f)
                {
                    if (nLast >= 0)
                    {
                        m_pAnimations[nLast].m_nNextTwitchAnim = j;
                    }
                    nLast = j;
                }
                else
                {
                    m_pAnimations[j].m_nNextTwitchAnim = nFirst;
                }
            }
        }
        if (fTotalWeight > 0.0f)
        {
            CTwitchGroupStruct cGroup;
            cGroup.m_nGroup = nGroup;
            cGroup.m_fTotalWeight = fTotalWeight;
            cGroup.m_nFirstAnim = nFirst;
            m_lTwitchGroups.Add(cGroup);
        }
    }
    delete[] pLoad;
}

int CAnimationContainer::GetFemale(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_bFemale;
    }
    return m_pAnimations[0].m_bFemale;
}

// PC 0x004050B0
CExoString& CAnimationContainer::GetAnimName(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_sName;
    }
    return m_pAnimations[0].m_sName;
}

// PC 0x004050E0
float CAnimationContainer::GetAnimSpeed(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_fSpeed;
    }
    return m_pAnimations[0].m_fSpeed;
}

// PC 0x00405120
float CAnimationContainer::GetTransTime(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_fTransTime;
    }
    return m_pAnimations[0].m_fSpeed;
}

// PC 0x00405160
int CAnimationContainer::GetPriorityType(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_nPriorityType;
    }
    return m_pAnimations[0].m_nPriorityType;
}

// PC 0x004051A0
int CAnimationContainer::GetLooping(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_bLooping;
    }
    return m_pAnimations[0].m_bLooping;
}

// PC 0x004051E0
int CAnimationContainer::GetNoLookAt(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_bNoLookAt;
    }
    return m_pAnimations[0].m_bNoLookAt;
}

// PC 0x00405220
int CAnimationContainer::GetIgnoreWalkmesh(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_bIgnoreWalkmesh;
    }
    return m_pAnimations[0].m_bIgnoreWalkmesh;
}

int CAnimationContainer::GetMale(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_bMale;
    }
    return m_pAnimations[0].m_bMale;
}

// PC 0x00405260
int CAnimationContainer::GetNextModification(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_nNextModification;
    }
    return m_pAnimations[0].m_nNextModification;
}

// PC 0x004052A0
int CAnimationContainer::GetModFlags(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_nModFlags;
    }
    return m_pAnimations[0].m_nModFlags;
}

// PC 0x004052E0
int CAnimationContainer::GetNextTwitchAnim(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_nNextTwitchAnim;
    }
    return m_pAnimations[0].m_nNextTwitchAnim;
}

// PC 0x00405320
float CAnimationContainer::GetTwitchWeight(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_fTwitchWeight;
    }
    return m_pAnimations[0].m_fTwitchWeight;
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

// PC 0x00404E80
int CAnimationContainer::GetTwitchOverplayed(int nAnimation)
{
    EXOASSERT(nAnimation >= 0 && nAnimation < m_nNumAnimations);
    return m_pAnimations[nAnimation].m_bTwitchOverplayed;
}

// PC 0x00404EC0
void CAnimationContainer::SetTwitchOverplayed(int nAnimation, BOOL bOverplayed)
{
    EXOASSERT(nAnimation >= 0 && nAnimation < m_nNumAnimations);
    m_pAnimations[nAnimation].m_bTwitchOverplayed = bOverplayed;
}

// PC 0x00405360
float CAnimationContainer::GetMoveSpeedFactor(int nAnimation, CCreature* pCreature)
{
    nAnimation = ConvertAnimVersion(nAnimation, pCreature);
    if (nAnimation >= 0 && nAnimation < m_nNumAnimations)
    {
        return m_pAnimations[nAnimation].m_fMoveSpeedFactor;
    }
    return m_pAnimations[0].m_fMoveSpeedFactor;
}

// PC 0x00405020
int CAnimationContainer::ConvertAnimVersion(int nAnimation, CCreature* pCreature)
{
    if (pCreature == NULL)
    {
        return nAnimation;
    }
    if (nAnimation < 0 || nAnimation >= m_nNumAnimations)
    {
        return -1;
    }
    if (pCreature->GetCombatState() && pCreature->GetNeutralCombatWalk())
    {
        int nVersion = m_pAnimations[nAnimation].m_nNeutralVersion;
        if (nVersion != -1)
        {
            nAnimation = ConvertAnimVersion(nVersion, pCreature);
        }
    }
    if (pCreature->IsBadlyInjured())
    {
        int nVersion = m_pAnimations[nAnimation].m_nInjuredVersion;
        if (nVersion != -1)
        {
            nAnimation = ConvertAnimVersion(nVersion, pCreature);
        }
    }
    return nAnimation;
}
