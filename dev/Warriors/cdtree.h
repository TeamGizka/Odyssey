#ifndef _CDTREE_H_
#define _CDTREE_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

class PartCollision;
class Gob;
class CAnimBase;

// The collision parts of a creature
#define CDTREE_PART_FOOT_LEFT   5
#define CDTREE_PART_FOOT_RIGHT  7

///////////////////////////////////////////////////////////////////////////////
//  CCdTree
//
//  The collision parts of a model (44 bytes), of one part or of a list of
//  names, and the trees of the weapons it holds.
///////////////////////////////////////////////////////////////////////////////

class CCdTree
{
public:
    CCdTree();
    virtual ~CCdTree();

    virtual void SetIdle();

    int Build(CAnimBase* pAnimBase);
    int BuildUnknown(PartCollision* pPart);
    int BuildUnknown(Gob* pModel, BOOL bSort);
    int BuildUnknown(CAnimBase* pAnimBase, BOOL bSort);
    void FreeWeapons();
    // PC 0x004539B0
    void SetAppendages(CCdTree* pTrees, int nTrees)
    {
        m_lTrees.num = 0;
        FreeWeapons();
        for (int i = 0; i < nTrees; i++)
        {
            m_lTrees.Add(&pTrees[i]);
        }
    }
    void AddAppendages(CCdTree* pTrees, int nTrees);
    int Attack(CCdTree& cOther, unsigned int nParts, float fRange);
    int AttackViciously(CCdTree& cOther, float fRange);
    PartCollision* FindCollider(Gob* pModel, char* szName);
    static int CompPartCollision(const void* pFirst, const void* pSecond);
    int AttackSphereViciously(Vector& vCenter, float fRadius);
    BOOL BuildUnknownOnePart(PartCollision*);

    int* m_pnWeaponReferences;              // +4, the trees that share the weapons
    CAnimBase* m_pWeaponModels;             // +8
    CCdTree* m_pWeaponTrees;                // +12
    bool m_bOwnPart;                        // +16
    PartCollision** m_ppParts;              // +20
    PartCollision** GetPartList() const { return m_ppParts; }
    int m_nParts;                           // +24
    int GetParts() const { return m_nParts; }
    CExoArrayList<CCdTree*> m_lTrees;       // +28
    char** m_ppNames;                       // +40, the parts Build looks for
};

#endif
