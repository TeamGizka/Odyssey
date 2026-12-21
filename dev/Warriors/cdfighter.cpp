///////////////////////////////////////////////////////////////////////////////
//  cdfighter.cpp
//
//  The collision parts of a fighting creature, by the kind of its skeleton.
///////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include "cdfighter.h"
#include "CCreature.h"

// The parts of the nine kinds of skeleton
static char* s_apszSkeletonParts0[] =
{
    "BLArmUppeL01_Collision",
    "UlnaL01_Collision",
    "BLArmUppeR01_Collision",
    "UlnaR01_Collision",
    "LegUppeL_Collision",
    "LegLoweL_Collision",
    "LegUppeR_Collision",
    "LegLoweR_Collision",
    "SpinBone1_Collision",
    "SpinBone2_Collision",
    "HeadBone_Collision"
};

static char* s_apszSkeletonParts1[] =
{
    "ArmUppeL_Collision",
    "ArmLoweL_Collision",
    "ArmUppeR_Collision",
    "ArmLoweR_Collision",
    "LegUppeL_Collision",
    "LegLoweL_Collision",
    "LegUppeR_Collision",
    "LegLoweR_Collision",
    "SpinBone0_Collision",
    "SpinBone1_Collision",
    "HeadBone_Collision",
    "HandL_Collision",
    "HandR_Collision"
};

static char* s_apszSkeletonParts2[] =
{
    "BLArmUppeL01_Collision",
    "UlnaL01_Collision",
    "BLArmUppeR01_Collision",
    "UlnaR01_Collision",
    "LegUppeL_Collision",
    "LegLoweL_Collision",
    "LegUppeR_Collision",
    "LegLoweR_Collision",
    "SpinBone0_Collision",
    "SpinBone3_Collision",
    "HeadBone_Collision"
};

static char* s_apszSkeletonParts3[] =
{
    "BLArmUppeL01_Collision",
    "UlnaL01_Collision",
    "BLArmUppeR01_Collision",
    "UlnaR01_Collision",
    "LegUppeL_Collision",
    "LegLoweL_Collision",
    "LegUppeR_Collision",
    "LegLoweR_Collision",
    "SpinBone1_Collision",
    "SpinBone2_Collision",
    "HeadBone_Collision",
    "Tong1_Collision",
    "Tong2_Collision",
    "Tong3_Collision"
};

static char* s_apszSkeletonParts4[] =
{
    "BLArmUppeL01_Collision",
    "UlnaL01_Collision",
    "BLArmUppeR01_Collision",
    "UlnaR01_Collision",
    "LegUppeL_Collision",
    "LegLoweL_Collision",
    "LegUppeR_Collision",
    "LegLoweR_Collision",
    "SpinBone1_Collision",
    "SpinBone2_Collision",
    "HeadBone_Collision",
    "FaceTrun0_Collision"
};

static char* s_apszSkeletonParts5[] =
{
    "BLArmUppeL01_Collision",
    "UlnaL01_Collision",
    "BLArmUppeR01_Collision",
    "UlnaR01_Collision",
    "LegUppeL_Collision",
    "FootBallL_Collision",
    "LegUppeR_Collision",
    "FootBallR_Collision",
    "SpinBone0_Collision",
    "SpinBone2_Collision",
    "HeadBone_Collision"
};

static char* s_apszSkeletonParts6[] =
{
    "BLArmUppeL01_Collision",
    "UlnaL01_Collision",
    "BLArmUppeR01_Collision",
    "UlnaR01_Collision",
    "LegUppeL_Collision",
    "FootBallL_Collision",
    "LegUppeR_Collision",
    "FootBallR_Collision",
    "SpinBone0_Collision",
    "SpinBone3_Collision",
    "HeadBone_Collision"
};

static char* s_apszSkeletonParts7[] =
{
    "BLArmUppeL01_Collision",
    "UlnaL01_Collision",
    "BLArmUppeR01_Collision",
    "UlnaR01_Collision",
    "LegUppeL_Collision",
    "FootBallL_Collision",
    "LegUppeR_Collision",
    "FootBallR_Collision",
    "SpinBone0_Collision",
    "SpinBone3_Collision",
    "HeadBone_Collision",
    "LegLoweL_Collision",
    "LegLoweR_Collision"
};

static char* s_apszSkeletonParts8[] =
{
    "BLArmUppeL01_Collision",
    "UlnaL01_Collision",
    "BLArmUppeR01_Collision",
    "UlnaR01_Collision",
    "SpinBone0_Collision",
    "SpinBone1_Collision",
    "SpinBone2_Collision",
    "SpinBone3_Collision",
    "NeckBone0_Collision",
    "HeadBone_Collision"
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
//
//
//
//
//
//
//

// PC 0x00453850
CCdFighter::CCdFighter(CCreature* pCreature, int nSkeleton)
{
    memset(m_apFighterParts, 0, sizeof(m_apFighterParts));
    m_ppParts = m_apFighterParts;
    switch (nSkeleton)
    {
        case 0:
            m_nParts = 11;
            m_ppNames = s_apszSkeletonParts0;
            break;
        case 1:
            m_nParts = 13;
            m_ppNames = s_apszSkeletonParts1;
            break;
        case 2:
            m_nParts = 11;
            m_ppNames = s_apszSkeletonParts2;
            break;
        case 3:
            m_nParts = 14;
            m_ppNames = s_apszSkeletonParts3;
            break;
        case 4:
            m_nParts = 12;
            m_ppNames = s_apszSkeletonParts4;
            break;
        case 5:
            m_nParts = 11;
            m_ppNames = s_apszSkeletonParts5;
            break;
        case 6:
            m_nParts = 11;
            m_ppNames = s_apszSkeletonParts6;
            break;
        case 7:
            m_nParts = 13;
            m_ppNames = s_apszSkeletonParts7;
            break;
        case 8:
            m_nParts = 10;
            m_ppNames = s_apszSkeletonParts8;
            break;
        default:
            m_nParts = 0;
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CCdFighter::CCdFighter(): Unrecognized skeleton type");
            break;
    }
    Build(pCreature->GetAnimBase());
}

// PC 0x004539B0
void CCdTree::SetAppendages(CCdTree* pTrees, int nTrees)
{
    m_lTrees.num = 0;
    FreeWeapons();
    for (int i = 0; i < nTrees; i++)
    {
        m_lTrees.Add(&pTrees[i]);
    }
}

// PC 0x00453A30
void CCdTree::AddAppendages(CCdTree* pTrees, int nTrees)
{
    for (int i = 0; i < nTrees; i++)
    {
        m_lTrees.Add(&pTrees[i]);
    }
}

// PC 0x00453AA0
void CCdFighter::AttachWeapons(CCdTree* pRight, int nRight, CCdTree* pLeft, int nLeft)
{
    SetAppendages(pRight, nRight);
    AddAppendages(pLeft, nLeft);
}
