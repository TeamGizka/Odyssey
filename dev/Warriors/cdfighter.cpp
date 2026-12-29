///////////////////////////////////////////////////////////////////////////////
//  cdfighter.cpp
//
//  The collision parts of a fighting creature, by the kind of its skeleton.
///////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include "cdfighter.h"
#include "CCreature.h"

// The parts of the nine kinds of skeleton
char* CCdFighter::m_PartNamesAux[] =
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

char* CCdFighter::m_PartNamesAuxGolem[] =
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

char* CCdFighter::m_PartNamesAuxRat[] =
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

char* CCdFighter::m_PartNamesAuxToad[] =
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

char* CCdFighter::m_PartNamesAuxElephant[] =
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

char* CCdFighter::m_PartNamesAuxBull[] =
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

char* CCdFighter::m_PartNamesAuxHorse[] =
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

char* CCdFighter::m_PartNamesAuxFox[] =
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

char* CCdFighter::m_PartNamesAuxDweller[] =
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

CCdFighter::CCdFighter()
{
    m_ppParts = m_apFighterParts;
    m_nParts = 11;
    m_ppNames = m_PartNamesAux;
    memset(m_apFighterParts, 0, sizeof(m_apFighterParts));
}

// PC 0x00453850
CCdFighter::CCdFighter(CCreature* pCreature, int nSkeleton)
{
    memset(m_apFighterParts, 0, sizeof(m_apFighterParts));
    m_ppParts = m_apFighterParts;
    switch (nSkeleton)
    {
        case 0:
            m_nParts = 11;
            m_ppNames = m_PartNamesAux;
            break;
        case 1:
            m_nParts = 13;
            m_ppNames = m_PartNamesAuxGolem;
            break;
        case 2:
            m_nParts = 11;
            m_ppNames = m_PartNamesAuxRat;
            break;
        case 3:
            m_nParts = 14;
            m_ppNames = m_PartNamesAuxToad;
            break;
        case 4:
            m_nParts = 12;
            m_ppNames = m_PartNamesAuxElephant;
            break;
        case 5:
            m_nParts = 11;
            m_ppNames = m_PartNamesAuxBull;
            break;
        case 6:
            m_nParts = 11;
            m_ppNames = m_PartNamesAuxHorse;
            break;
        case 7:
            m_nParts = 13;
            m_ppNames = m_PartNamesAuxFox;
            break;
        case 8:
            m_nParts = 10;
            m_ppNames = m_PartNamesAuxDweller;
            break;
        default:
            m_nParts = 0;
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CCdFighter::CCdFighter(): Unrecognized skeleton type");
            break;
    }
    Build(pCreature->GetAnimBase());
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

void CCdFighter::Init(CCreature* pCreature)
{
    Build(pCreature->GetAnimBase());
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
