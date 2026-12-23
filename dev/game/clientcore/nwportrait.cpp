#include "nwportrait.h"
#include "exobase.h"
#include "exoresman.h"
#include "twodimarray.h"
#include "twodimarrays.h"
#include "nwclass.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientoptions.h"
#include "nwrules.h"
#include "aurora.h"
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
CSWPortrait::~CSWPortrait()
{
}
// PC 0x006CE670 GOG 0x006CE370 Xbox 0x0008E620
CSWPortrait::CSWPortrait()
{
    CResRef::operator=("");
}
// PC 0x006CE6A0 GOG 0x006CE3A0 Xbox 0x0008E650
CResRef CSWPortrait::GetPortrait(unsigned char nSize)
{
    CResRef cPortrait = *this;

    if (*cPortrait.GetResRef() == 0)
    {
        return CResRef("");
    }

    switch (nSize)
    {
    case 1:
        cPortrait += "T";
        break;
    case 2:
        cPortrait += "S";
        break;
    case 3:
        cPortrait += "M";
        break;
    case 4:
        cPortrait += "L";
        break;
    case 5:
        cPortrait += "H";
        break;
    }
    return cPortrait;
}

// Dead code: not in the PC executable
BOOL CSWPortrait::ReplacePortraitTexture(CAurObject* pObject, const CResRef& cResRef)
{
    char szTexture[17];
    cResRef.CopyToString(szTexture);
    pObject->ReplaceTexture("gui_replace01", szTexture);
    pObject->SetTextureAttributes("gui_replace01", "portraits");
    return FALSE;
}

// PC 0x006CE880 GOG 0x006CE580 Xbox 0x0008E800
BOOL CSWPortrait::SetPortraitId(unsigned short nPortraitId)
{
    CExoString sResRef;
    CExoString sPrefix;

    if (nPortraitId >= PORTRAIT_ID_FIRST_RESERVED)
    {
        return FALSE;
    }

    if (g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nGoreLevel ==
        0)
    {
        bool bMissing;
        {
            CExoString sColumn("LowGore");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* p2DA = p2DArrays->m_pPortrait;
            bMissing =
                p2DA->GetCExoStringEntry(nPortraitId, sColumn, &sResRef) == FALSE;
        }
        if (bMissing)
        {
            {
                CExoString sColumn("BaseResRef");
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                C2DA* p2DA = p2DArrays->m_pPortrait;
                bMissing = p2DA->GetCExoStringEntry(nPortraitId, sColumn,
                                                    &sResRef) == FALSE;
            }
            if (bMissing)
            {
                sPrefix = "";
                sResRef = "";
            }
        }
    }
    else
    {
        bool bMissing;
        {
            CExoString sColumn("BaseResRef");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* p2DA = p2DArrays->m_pPortrait;
            bMissing =
                p2DA->GetCExoStringEntry(nPortraitId, sColumn, &sResRef) == FALSE;
        }
        if (bMissing)
        {
            sPrefix = "";
            sResRef = "";
        }
    }

    sResRef = sPrefix + sResRef;
    CResRef::operator=(sResRef);
    return TRUE;
}
