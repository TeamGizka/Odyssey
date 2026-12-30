///////////////////////////////////////////////////////////////////////////////
//  cwaypoint.cpp
//
//  The waypoints of an area and their map notes.
///////////////////////////////////////////////////////////////////////////////

#include "cwaypoint.h"
#include "creswaypoint.h"
#include "crules.h"

// PC 0x004FE8D0
CWaypoint::CWaypoint()
{
    SetParents();
}

// PC 0x004FE940
void CWaypoint::Clean()
{
    CGameObject::Clean();
}

// PC 0x004FE950
void CWaypoint::Init()
{
    CGameObject::Init();
}

// PC 0x004FE960
BOOL CWaypoint::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = TRUE;
    if (!CGameObject::Load(pRes, pStruct))
    {
        return FALSE;
    }
    m_lsMapNote = pRes->ReadFieldCExoLocString(pStruct, "MapNote", bSuccess, CExoLocString());
    m_bMapNoteEnabled = pRes->ReadFieldBYTE(pStruct, "MapNoteEnabled", bSuccess, 0);
    m_bMapNoteDisplay = pRes->ReadFieldBYTE(pStruct, "MapNoteDisplay", bSuccess, 0);
    m_nMapNoteType = pRes->ReadFieldINT(pStruct, "MapNoteType", bSuccess, 0);
    return TRUE;
}

// PC 0x004FEA90
BOOL CWaypoint::Save(CResGFF* pRes, CResStruct* pStruct)
{
    if (!CGameObject::Save(pRes, pStruct))
    {
        return FALSE;
    }
    {
        CExoLocString lsDefault;
        if (!m_lsMapNote.QuickCompare(lsDefault))
        {
            pRes->WriteFieldCExoLocString(pStruct, m_lsMapNote, "MapNote");
        }
    }
    unsigned char nMapNoteEnabled = (unsigned char)m_bMapNoteEnabled;
    if (nMapNoteEnabled)
    {
        pRes->WriteFieldBYTE(pStruct, nMapNoteEnabled, "MapNoteEnabled");
    }
    unsigned char nMapNoteDisplay = (unsigned char)m_bMapNoteDisplay;
    if (nMapNoteDisplay)
    {
        pRes->WriteFieldBYTE(pStruct, nMapNoteDisplay, "MapNoteDisplay");
    }
    if (m_nMapNoteType == 0)
    {
        return TRUE;
    }
    return pRes->WriteFieldINT(pStruct, m_nMapNoteType, "MapNoteType");
}

// PC 0x004FED20
void CWaypoint::CreateStaticCResObject()
{
    m_pStaticCResObject = g_pExoResMan->GetResObject(m_cResRef, RESTYPE_WAY);
    if (!m_pStaticCResObject)
    {
        m_pStaticCResObject = new CResWaypoint();
        strncpy(((CResWaypoint*)m_pStaticCResObject)->m_szFileType, "WAY ", 4);
        g_pExoResMan->SetResObject(m_cResRef, RESTYPE_WAY, m_pStaticCResObject);
    }
    m_pStaticCResObject->Demand();
}

// PC 0x004FEBB0
CExoString CWaypoint::GetMapNoteString()
{
    return m_lsMapNote.GetString(0);
}

// PC 0x004FEBD0
CResRef CWaypoint::GetMapNoteIcon()
{
    C2DA* pMapPins = g_pRules->Get2DArrays()->Get2DA(TWODA_MAPPINS);
    CResRef cIcon;
    CExoString sIcon;
    if (!pMapPins->GetCExoStringEntry(m_nMapNoteType, MAPPINS_COLUMN_TGA, &sIcon))
    {
        sIcon = "ui_mapnote";
    }
    cIcon = sIcon;
    return cIcon;
}
