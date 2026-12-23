#include "exobase.h"
#include "resgff.h"
#include "nwsscriptevent.h"
#include "gameobjectarray.h"
// PC 0x004D6480  Xbox 0x00221360
int CScriptEvent::GetInteger(int nIndex)
{
    if (nIndex < m_nParamInteger.num)
        return m_nParamInteger[nIndex];
    return 0;
}
// PC 0x004D64C0
OBJECT_ID CScriptEvent::GetObjectID(int nIndex)
{
    if (nIndex < m_oidParamObjectID.num)
        return m_oidParamObjectID[nIndex];
    return OBJECT_INVALID;
}
// PC 0x004D7360
CExoString CScriptEvent::GetString(int nIndex)
{
    if (nIndex < m_sParamString.num)
        return m_sParamString[nIndex];
    return "";
}
// PC 0x004D64A0  Xbox 0x00221380
float CScriptEvent::GetFloat(int nIndex)
{
    if (nIndex < m_fParamFloat.num)
    {
        return m_fParamFloat[nIndex];
    }
    else
    {
        return 0.0;
    }
}
// PC 0x004D6AE0
void CScriptEvent::SetString(int nIndex, const CExoString& sValue)
{
    if (nIndex >= m_sParamString.num)
    {
        m_sParamString.SetSize(nIndex + 1);
    }

    m_sParamString[nIndex] = sValue;
}
// PC 0x004D7270  Xbox 0x00221270
BOOL CScriptEvent::operator==(const CScriptEvent& sev) const
{
    int i;

    if (m_nParamInteger.num != sev.m_nParamInteger.num)
    {
        return FALSE;
    }

    for (i = 0; i < m_nParamInteger.num; i++)
    {
        if (m_nParamInteger.element[i] != sev.m_nParamInteger.element[i])
        {
            return FALSE;
        }
    }

    if (m_fParamFloat.num != sev.m_fParamFloat.num)
    {
        return FALSE;
    }

    for (i = 0; i < m_fParamFloat.num; i++)
    {
        if (m_fParamFloat.element[i] != sev.m_fParamFloat.element[i])
        {
            return FALSE;
        }
    }

    if (m_oidParamObjectID.num != sev.m_oidParamObjectID.num)
    {
        return FALSE;
    }

    for (i = 0; i < m_oidParamObjectID.num; i++)
    {
        if (m_oidParamObjectID.element[i] != sev.m_oidParamObjectID.element[i])
        {
            return FALSE;
        }
    }

    if (m_sParamString.num != sev.m_sParamString.num)
    {
        return FALSE;
    }

    for (i = 0; i < m_sParamString.num; i++)
    {
        if (m_sParamString.element[i] != sev.m_sParamString.element[i])
        {
            return FALSE;
        }
    }

    return TRUE;
}
// PC 0x004D73A0  Xbox 0x002213A0
BOOL CScriptEvent::SaveEvent(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct* pTopStruct;
    CResList cList;
    CResStruct sElement;
    int i;

    pTopStruct = pStruct;
    pRes->WriteFieldWORD(pStruct, m_nType, "EventType");

    if (m_nParamInteger.num > 0)
    {
        pRes->AddList(&cList, pTopStruct, "IntList");
        for (i = 0; i < m_nParamInteger.num; i++)
        {
            pRes->AddListElement(&sElement, &cList, 0x69);
            pRes->WriteFieldINT(&sElement, m_nParamInteger[i], "Parameter");
        }
    }

    if (m_fParamFloat.num > 0)
    {
        pRes->AddList(&cList, pTopStruct, "FloatList");
        for (i = 0; i < m_fParamFloat.num; i++)
        {
            pRes->AddListElement(&sElement, &cList, 0x69);
            pRes->WriteFieldFLOAT(&sElement, m_fParamFloat[i], "Parameter");
        }
    }

    if (m_sParamString.num > 0)
    {
        pRes->AddList(&cList, pTopStruct, "StringList");
        for (i = 0; i < m_sParamString.num; i++)
        {
            pRes->AddListElement(&sElement, &cList, 0x69);
            pRes->WriteFieldCExoString(&sElement, m_sParamString[i], "Parameter");
        }
    }

    if (m_oidParamObjectID.num > 0)
    {
        pRes->AddList(&cList, pTopStruct, "ObjectList");
        for (i = 0; i < m_oidParamObjectID.num; i++)
        {
            pRes->AddListElement(&sElement, &cList, 0x69);
            pRes->WriteFieldDWORD(&sElement, m_oidParamObjectID[i], "Parameter");
        }
    }

    return TRUE;
}
// PC 0x004D7540  Xbox 0x00221540
CScriptEvent::CScriptEvent() :
    m_nParamInteger(0), m_fParamFloat(0), m_sParamString(0), m_oidParamObjectID(0)
{
}
// PC 0x004D7590  Xbox 0x00221590
CScriptEvent::~CScriptEvent()
{
    m_nParamInteger.SetSize(0);
    m_fParamFloat.SetSize(0);
    m_oidParamObjectID.SetSize(0);
    m_sParamString.SetSize(0);
}
// PC 0x004D76B0  Xbox 0x002216B0
void CScriptEvent::SetInteger(int nIndex, int nValue)
{
    if (nIndex >= m_nParamInteger.num)
    {
        m_nParamInteger.SetSize(nIndex + 1);
    }

    m_nParamInteger[nIndex] = nValue;
}
// PC 0x004D7720  Xbox 0x00221720
void CScriptEvent::SetFloat(int nIndex, float fValue)
{
    if (nIndex >= m_fParamFloat.num)
    {
        m_fParamFloat.SetSize(nIndex + 1);
    }

    m_fParamFloat[nIndex] = fValue;
}
// PC 0x004D7780  Xbox 0x00221780
void CScriptEvent::SetObjectID(int nIndex, OBJECT_ID oidObject)
{
    if (nIndex >= m_oidParamObjectID.num)
    {
        m_oidParamObjectID.SetSize(nIndex + 1);
    }

    m_oidParamObjectID[nIndex] = oidObject;
}
// PC 0x004D77F0  Xbox 0x002217F0
void CScriptEvent::CopyScriptEvent(CScriptEvent* pEvent)
{
    int i;

    if (pEvent != NULL)
    {
        m_nType = pEvent->m_nType;

        m_nParamInteger.SetSize(pEvent->m_nParamInteger.num);
        for (i = 0; i < pEvent->m_nParamInteger.num; i++)
        {
            m_nParamInteger[i] = pEvent->m_nParamInteger[i];
        }

        m_fParamFloat.SetSize(pEvent->m_fParamFloat.num);
        for (i = 0; i < pEvent->m_fParamFloat.num; i++)
        {
            m_fParamFloat[i] = pEvent->m_fParamFloat[i];
        }

        m_oidParamObjectID.SetSize(pEvent->m_oidParamObjectID.num);
        for (i = 0; i < pEvent->m_oidParamObjectID.num; i++)
        {
            m_oidParamObjectID[i] = pEvent->m_oidParamObjectID[i];
        }

        m_sParamString.SetSize(pEvent->m_sParamString.num);
        for (i = 0; i < pEvent->m_sParamString.num; i++)
        {
            m_sParamString[i] = pEvent->m_sParamString[i];
        }
    }
}
// PC 0x004D79B0  Xbox 0x002219B0
BOOL CScriptEvent::LoadEvent(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cList;
    CResStruct sElement;
    BOOL bSuccess;
    unsigned long i;
    int nValue;
    float fValue;
    OBJECT_ID nOID;

    m_nType = pRes->ReadFieldWORD(pStruct, "EventType", bSuccess);

    if (pRes->GetList(&cList, pStruct, "IntList"))
    {
        for (i = 0; i < pRes->GetListCount(&cList); i++)
        {
            pRes->GetListElement(&sElement, &cList, i);
            nValue = pRes->ReadFieldINT(&sElement, "Parameter", bSuccess);

            m_nParamInteger.Add(nValue);
        }
    }

    if (pRes->GetList(&cList, pStruct, "FloatList"))
    {
        for (i = 0; i < pRes->GetListCount(&cList); i++)
        {
            pRes->GetListElement(&sElement, &cList, i);
            fValue = pRes->ReadFieldFLOAT(&sElement, "Parameter", bSuccess);

            m_fParamFloat.Add(fValue);
        }
    }

    if (pRes->GetList(&cList, pStruct, "StringList"))
    {
        CExoString sValue;

        for (i = 0; i < pRes->GetListCount(&cList); i++)
        {
            pRes->GetListElement(&sElement, &cList, i);
            sValue = pRes->ReadFieldCExoString(&sElement, "Parameter", bSuccess);
            m_sParamString.Add(sValue);
        }
    }

    if (pRes->GetList(&cList, pStruct, "ObjectList"))
    {
        for (i = 0; i < pRes->GetListCount(&cList); i++)
        {
            pRes->GetListElement(&sElement, &cList, i);
            nOID = pRes->ReadFieldDWORD(&sElement, "Parameter", bSuccess);

            m_oidParamObjectID.Add(nOID);
        }
    }

    return TRUE;
}
