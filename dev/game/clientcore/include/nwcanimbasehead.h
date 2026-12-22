#ifndef __NWCANIMBASEHEAD_H__
#define __NWCANIMBASEHEAD_H__

#include "exoresman.h"
#include "nwcanimbase.h"

class CSWCAnimBaseHead : public virtual CSWCAnimBaseTW
{
public:
    CSWCAnimBaseHead();
    virtual ~CSWCAnimBaseHead();

    virtual CAurObject* GetModel(unsigned char nModel);
    virtual BOOL LoadModel(const CResRef& cModel, unsigned char nModel);
    virtual BOOL ReplaceTexture(unsigned char nModel, const CResRef& cOld,
                                const CResRef& cNew, BOOL bSave);
    virtual BOOL ReplaceTexture(const CResRef& cOld, const CResRef& cNew,
                                BOOL bSave);
    virtual BOOL ReplaceTexture(unsigned char nModel, const CResRef& cOld,
                                const CResRef& cNew, unsigned long nCount,
                                unsigned short* pParts, BOOL bSave,
                                unsigned long nStart);
    virtual BOOL ReplaceTexture(const CResRef& cOld, const CResRef& cNew,
                                unsigned long nCount, unsigned short* pParts,
                                BOOL bSave, unsigned long nStart);
    virtual BOOL RestoreTexture();
    virtual BOOL RestoreTexture(unsigned char nModel);
    virtual int EnableBumpedOutShell(const CResRef& cTexture, float fHeight);
    virtual int DisableBumpedOutShell();
    virtual int SetMotionBlur(BOOL bBlur);
    virtual void UnloadModel();
    virtual void UnloadModel(unsigned char nModel);
    virtual BOOL SetEnvMap(int nType, int nFlags, const CResRef& cEnvMap);
    virtual BOOL SetEnvMap(unsigned char nModel, int nType, int nFlags,
                           const CResRef& cEnvMap);
    virtual BOOL RestoreEnvMap();
    virtual void TurnOnShadows();
    virtual void TurnOffShadows();
    virtual void EnableDistortion();
    virtual void DisableDistortion();
    virtual void SetHeadItem(unsigned long nItemId)  // PC 0x006F36B0 GOG 0x006F3EB0 Xbox 0x000C2E30
    {
        m_nHeadItem = nItemId;
    }

    unsigned short m_anHeadPalette[10];
    unsigned char m_nHeadPaletteCount;
    unsigned char m_nPartStart;
    unsigned short m_nPartMask;
    CResRef m_resHeadTexture;
    BOOL m_bTextureReplaced;
    CResRef m_cEnvMap;
    int m_nEnvMapType;

    CAurObject* m_pHeadModel;
    unsigned long m_nHeadItem;
};

#endif
