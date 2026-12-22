#include "exobase.h"
#include "resgff.h"
#include "nwsscriptevent.h"
#include "gameobjectarray.h"
// PC 0x0053F1C0 GOG 0x0052BA70 Xbox 0x002291C0
int CScriptEvent::GetInteger(int nIndex)
{
    if (nIndex < m_lstIntegers.num)
        return m_lstIntegers[nIndex];
    return 0;
}
// PC 0x0053F1E0 GOG 0x0052BAB0 Xbox 0x00090B20
unsigned long CScriptEvent::GetObjectID(int nIndex)
{
    if (nIndex < m_lstObjectIDs.num)
        return m_lstObjectIDs[nIndex];
    return OBJECT_INVALID;
}
// PC 0x0053F200 GOG 0x0052CAA0 Xbox 0x002291E0
CExoString CScriptEvent::GetString(int nIndex)
{
    if (nIndex < m_lstStrings.num)
        return m_lstStrings[nIndex];
    return "";
}
// PC 0x00540180 GOG 0x0052BA90 Xbox 0x00090B00
float CScriptEvent::GetFloat(int nIndex)
{
    if (nIndex < m_lstFloats.num)
    {
        return m_lstFloats[nIndex];
    }
    else
    {
        return 0.0;
    }
}
// PC 0x00540090 GOG 0x0052C9B0
int CScriptEvent::operator==(const CScriptEvent& sev) const
{
    int i;

    if (m_lstIntegers.num != sev.m_lstIntegers.num)
    {
        return FALSE;
    }

    for (i = 0; i < m_lstIntegers.num; i++)
    {
        if (m_lstIntegers.element[i] != sev.m_lstIntegers.element[i])
        {
            return FALSE;
        }
    }

    if (m_lstFloats.num != sev.m_lstFloats.num)
    {
        return FALSE;
    }

    for (i = 0; i < m_lstFloats.num; i++)
    {
        if (m_lstFloats.element[i] != sev.m_lstFloats.element[i])
        {
            return FALSE;
        }
    }

    if (m_lstObjectIDs.num != sev.m_lstObjectIDs.num)
    {
        return FALSE;
    }

    for (i = 0; i < m_lstObjectIDs.num; i++)
    {
        if (m_lstObjectIDs.element[i] != sev.m_lstObjectIDs.element[i])
        {
            return FALSE;
        }
    }

    if (m_lstStrings.num != sev.m_lstStrings.num)
    {
        return FALSE;
    }

    for (i = 0; i < m_lstStrings.num; i++)
    {
        if (m_lstStrings.element[i] != sev.m_lstStrings.element[i])
        {
            return FALSE;
        }
    }

    return TRUE;
}

// Dead code: not in the PC executable
int CScriptEvent::operator!=(const CScriptEvent& sev) const
{
    return !(*this == sev);
}
// PC 0x005401A0 GOG 0x0052CAE0 Xbox 0x00229220
BOOL CScriptEvent::SaveEvent(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct* pTopStruct;
    CResList cList;
    CResStruct sElement;
    int i;

    pTopStruct = pStruct;
    pRes->WriteFieldWORD(pStruct, m_nType, "EventType");

    if (m_lstIntegers.num > 0)
    {
        pRes->AddList(&cList, pTopStruct, "IntList");
        for (i = 0; i < m_lstIntegers.num; i++)
        {
            pRes->AddListElement(&sElement, &cList, 0x69);
            pRes->WriteFieldINT(&sElement, m_lstIntegers[i], "Parameter");
        }
    }

    if (m_lstFloats.num > 0)
    {
        pRes->AddList(&cList, pTopStruct, "FloatList");
        for (i = 0; i < m_lstFloats.num; i++)
        {
            pRes->AddListElement(&sElement, &cList, 0x69);
            pRes->WriteFieldFLOAT(&sElement, m_lstFloats[i], "Parameter");
        }
    }

    if (m_lstStrings.num > 0)
    {
        pRes->AddList(&cList, pTopStruct, "StringList");
        for (i = 0; i < m_lstStrings.num; i++)
        {
            pRes->AddListElement(&sElement, &cList, 0x69);
            pRes->WriteFieldCExoString(&sElement, m_lstStrings[i], "Parameter");
        }
    }

    if (m_lstObjectIDs.num > 0)
    {
        pRes->AddList(&cList, pTopStruct, "ObjectList");
        for (i = 0; i < m_lstObjectIDs.num; i++)
        {
            pRes->AddListElement(&sElement, &cList, 0x69);
            pRes->WriteFieldDWORD(&sElement, m_lstObjectIDs[i], "Parameter");
        }
    }

    return TRUE;
}
// PC 0x00540340 GOG 0x0052CC80 Xbox 0x00229420
CScriptEvent::CScriptEvent() :
    m_lstIntegers(0), m_lstFloats(0), m_lstStrings(0), m_lstObjectIDs(0)
{
}
// PC 0x00540390 GOG 0x0052CCD0 Xbox 0x00229450
CScriptEvent::~CScriptEvent()
{
    m_lstIntegers.SetSize(0);
    m_lstFloats.SetSize(0);
    m_lstObjectIDs.SetSize(0);
    m_lstStrings.SetSize(0);
}
// PC 0x005404B0 GOG 0x0052C0E0 Xbox 0x00091070
void CScriptEvent::SetInteger(int nIndex, int nValue)
{
    if (nIndex >= m_lstIntegers.num)
    {
        m_lstIntegers.SetSize(nIndex + 1);
    }

    m_lstIntegers[nIndex] = nValue;
}
// PC 0x0053F8D0 GOG 0x0052C150 Xbox 0x002293C0
void CScriptEvent::SetFloat(int nIndex, float fValue)
{
    if (nIndex >= m_lstFloats.num)
    {
        m_lstFloats.SetSize(nIndex + 1);
    }

    m_lstFloats[nIndex] = fValue;
}
// PC 0x00540520 GOG 0x0052C1B0 Xbox 0x000910E0
void CScriptEvent::SetObjectID(int nIndex, unsigned long oidObject)
{
    if (nIndex >= m_lstObjectIDs.num)
    {
        m_lstObjectIDs.SetSize(nIndex + 1);
    }

    m_lstObjectIDs[nIndex] = oidObject;
}
// PC 0x00540590 GOG 0x0052C220 Xbox 0x00229530
void CScriptEvent::SetString(int nIndex, const CExoString& sValue)
{
    if (nIndex >= m_lstStrings.num)
    {
        m_lstStrings.SetSize(nIndex + 1);
    }

    m_lstStrings[nIndex] = sValue;
}
// PC 0x005405C0 GOG 0x0052CDF0 Xbox 0x00229560
void CScriptEvent::CopyScriptEvent(CScriptEvent* pEvent)
{
    int i;

    if (pEvent != NULL)
    {
        m_nType = pEvent->m_nType;

        m_lstIntegers.SetSize(pEvent->m_lstIntegers.num);
        for (i = 0; i < pEvent->m_lstIntegers.num; i++)
        {
            m_lstIntegers[i] = pEvent->m_lstIntegers[i];
        }

        m_lstFloats.SetSize(pEvent->m_lstFloats.num);
        for (i = 0; i < pEvent->m_lstFloats.num; i++)
        {
            m_lstFloats[i] = pEvent->m_lstFloats[i];
        }

        m_lstObjectIDs.SetSize(pEvent->m_lstObjectIDs.num);
        for (i = 0; i < pEvent->m_lstObjectIDs.num; i++)
        {
            m_lstObjectIDs[i] = pEvent->m_lstObjectIDs[i];
        }

        m_lstStrings.SetSize(pEvent->m_lstStrings.num);
        for (i = 0; i < pEvent->m_lstStrings.num; i++)
        {
            m_lstStrings[i] = pEvent->m_lstStrings[i];
        }
    }
}
// PC 0x00540780 GOG 0x0052CFB0 Xbox 0x002296E0
BOOL CScriptEvent::LoadEvent(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cList;
    CResStruct sElement;
    BOOL bSuccess;
    unsigned long i;
    int nValue;
    float fValue;
    unsigned long nOID;

    m_nType = pRes->ReadFieldWORD(pStruct, "EventType", bSuccess, 0);

    if (pRes->GetList(&cList, pStruct, "IntList"))
    {
        for (i = 0; i < pRes->GetListCount(&cList); i++)
        {
            pRes->GetListElement(&sElement, &cList, i);
            nValue = pRes->ReadFieldINT(&sElement, "Parameter", bSuccess, 0);

            m_lstIntegers.Add(nValue);
        }
    }

    if (pRes->GetList(&cList, pStruct, "FloatList"))
    {
        for (i = 0; i < pRes->GetListCount(&cList); i++)
        {
            pRes->GetListElement(&sElement, &cList, i);
            fValue = pRes->ReadFieldFLOAT(&sElement, "Parameter", bSuccess, 0.0);

            m_lstFloats.Add(fValue);
        }
    }

    if (pRes->GetList(&cList, pStruct, "StringList"))
    {
        CExoString sValue;

        for (i = 0; i < pRes->GetListCount(&cList); i++)
        {
            pRes->GetListElement(&sElement, &cList, i);
            sValue = pRes->ReadFieldCExoString(&sElement, "Parameter", bSuccess, "");
            m_lstStrings.Add(sValue);
        }
    }

    if (pRes->GetList(&cList, pStruct, "ObjectList"))
    {
        for (i = 0; i < pRes->GetListCount(&cList); i++)
        {
            pRes->GetListElement(&sElement, &cList, i);
            nOID = pRes->ReadFieldDWORD(&sElement, "Parameter", bSuccess, 0);

            m_lstObjectIDs.Add(nOID);
        }
    }

    return TRUE;
}
