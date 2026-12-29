#ifndef _CANIMBASEHEAD_H_
#define _CANIMBASEHEAD_H_

#include "canimbasecreature.h"

///////////////////////////////////////////////////////////////////////////////
//  CAnimBaseHead
//
//  The animated models of a creature with a separate head (152 bytes): the
//  declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

class CAnimBaseHead : public CAnimBaseCreature
{
public:
    CAnimBaseHead();
    virtual ~CAnimBaseHead();

    virtual void AttachToScene(CAurScene* pScene);
    // PC 0x00500FF0
    virtual char* GetAnimationName(unsigned short nAnimation)
    {
        return CAnimBase::GetAnimationName(nAnimation);
    }
    virtual BOOL SetAnimationVisemes(float* pfWeights, unsigned char* pnVisemes, float* pfTimes, int nCount, float fLength, BOOL bLoop);
    virtual Gob* GetModel(unsigned char nSlot);
    virtual void SaveModelAnimState(CResGFF* pRes, CResStruct* pStruct);
    virtual void LoadModelAnimState(CReplayAnimState* pState);
    virtual BOOL LoadModel(CResRef cResRef, unsigned char nType);
    virtual BOOL ReplaceTexture(CResRef cOld, CResRef cNew, BOOL bAll, unsigned char nModel);
    virtual BOOL RestoreTexture();
    virtual void UnloadModel(unsigned char nSlot);
    virtual BOOL SetEnvMap(int nMap, BOOL bAll, CResRef cResRef, unsigned char nModel);
    virtual BOOL RestoreEnvMap();
    virtual BOOL EnableBumpedOutShell(const CResRef& cShell, float fScale);
    virtual BOOL DisableBumpedOutShell();
    virtual void EnableDistortion();
    virtual void DisableDistortion();
    virtual void FadeAlpha(float fAlpha, float fTime);

    void SetDecalTint(const Vector& vTint);

    unsigned char m_pReserved104[4];        // +104, not named yet
    CResRef m_cHeadResRef;                  // +108
    CAnimBaseEnvMap m_cHeadEnvMap;          // +124
    Gob* m_pHeadModel;                      // +144
    Gob* m_pWeaponModel;                    // +148
};

#endif
