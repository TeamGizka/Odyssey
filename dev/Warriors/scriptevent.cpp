///////////////////////////////////////////////////////////////////////////////
//  scriptevent.cpp
//
//  An event sent to an object's scripts, with its parameters.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "resgff.h"
#include "scriptevent.h"
#include "../script/script.h"

// PC 0x00478F90
CScriptEvent::CScriptEvent() :
    m_nParamInteger(0), m_fParamFloat(0), m_sParamString(0), m_oidParamObjectID(0)
{
}

// PC 0x00478FE0
CScriptEvent::~CScriptEvent()
{
    m_nParamInteger.SetSize(0);
    m_fParamFloat.SetSize(0);
    m_oidParamObjectID.SetSize(0);
    m_sParamString.SetSize(0);
}

// PC 0x004789B0
int CScriptEvent::GetInteger(int nIndex)
{
    if (nIndex < m_nParamInteger.num)
        return m_nParamInteger[nIndex];
    return 0;
}

// PC 0x00479100
void CScriptEvent::SetInteger(int nIndex, int nValue)
{
    if (nIndex >= m_nParamInteger.num)
    {
        m_nParamInteger.SetSize(nIndex + 1);
    }

    m_nParamInteger[nIndex] = nValue;
}

float CScriptEvent::GetFloat(int nIndex)
{
    if (nIndex < m_fParamFloat.num)
        return m_fParamFloat[nIndex];
    return 0.0f;
}

void CScriptEvent::SetFloat(int nIndex, float fValue)
{
    if (nIndex >= m_fParamFloat.num)
    {
        m_fParamFloat.SetSize(nIndex + 1);
    }

    m_fParamFloat[nIndex] = fValue;
}

// PC 0x00478A00
unsigned long CScriptEvent::GetObjectID(int nIndex)
{
    if (nIndex < m_oidParamObjectID.num)
        return m_oidParamObjectID[nIndex];
    return OBJECT_INVALID;
}

// PC 0x00479160
void CScriptEvent::SetObjectID(int nIndex, unsigned long oidValue)
{
    if (nIndex >= m_oidParamObjectID.num)
    {
        m_oidParamObjectID.SetSize(nIndex + 1);
    }

    m_oidParamObjectID[nIndex] = oidValue;
}

// PC 0x00478A50
CExoString CScriptEvent::GetString(int nIndex)
{
    if (nIndex < m_sParamString.num)
        return m_sParamString[nIndex];
    return "";
}

// PC 0x004791C0
void CScriptEvent::SetString(int nIndex, const CExoString& sValue)
{
    if (nIndex >= m_sParamString.num)
    {
        m_sParamString.SetSize(nIndex + 1);
    }

    m_sParamString[nIndex] = sValue;
}

// PC 0x00479220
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

// PC 0x00478AC0
BOOL CScriptEvent::SaveEvent(CResGFF* pRes, CResStruct* pTopStruct)
{
    CResStruct sElement;
    CResList cList;

    pRes->WriteFieldWORD(pTopStruct, m_nType, "EventType", 0);

    if (m_nParamInteger.GetSize() > 0)
    {
        pRes->AddList(&cList, pTopStruct, "IntList");
        for (int i = 0; i < m_nParamInteger.GetSize(); i++)
        {
            pRes->AddListElement(&sElement, &cList, 0x69);
            pRes->WriteFieldINT(&sElement, m_nParamInteger[i], "Parameter", 0);
        }
    }

    if (m_fParamFloat.GetSize() > 0)
    {
        pRes->AddList(&cList, pTopStruct, "FloatList");
        for (int i = 0; i < m_fParamFloat.GetSize(); i++)
        {
            pRes->AddListElement(&sElement, &cList, 0x69);
            pRes->WriteFieldFLOAT(&sElement, m_fParamFloat[i], "Parameter", 0.0f);
        }
    }

    if (m_sParamString.GetSize() > 0)
    {
        pRes->AddList(&cList, pTopStruct, "StringList");
        for (int i = 0; i < m_sParamString.GetSize(); i++)
        {
            pRes->AddListElement(&sElement, &cList, 0x69);
            pRes->WriteFieldCExoString(&sElement, m_sParamString[i], "Parameter", "");
        }
    }

    if (m_oidParamObjectID.GetSize() > 0)
    {
        pRes->AddList(&cList, pTopStruct, "ObjectList");
        for (int i = 0; i < m_oidParamObjectID.GetSize(); i++)
        {
            pRes->AddListElement(&sElement, &cList, 0x69);
            pRes->WriteFieldDWORD(&sElement, m_oidParamObjectID[i], "Parameter", 0);
        }
    }

    return TRUE;
}

// PC 0x004794E0
BOOL CScriptEvent::LoadEvent(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct sElement;
    CResList cList;
    BOOL bSuccess;
    unsigned long i;
    int nValue;
    float fValue;
    unsigned long oidValue;

    m_nType = pRes->ReadFieldWORD(pStruct, "EventType", bSuccess, 0);

    if (pRes->GetList(&cList, pStruct, "IntList"))
    {
        for (i = 0; i < pRes->GetListCount(&cList); i++)
        {
            pRes->GetListElement(&sElement, &cList, i);
            nValue = pRes->ReadFieldINT(&sElement, "Parameter", bSuccess, 0);

            m_nParamInteger.Add(nValue);
        }
    }

    if (pRes->GetList(&cList, pStruct, "FloatList"))
    {
        for (i = 0; i < pRes->GetListCount(&cList); i++)
        {
            pRes->GetListElement(&sElement, &cList, i);
            fValue = pRes->ReadFieldFLOAT(&sElement, "Parameter", bSuccess, 0.0f);

            m_fParamFloat.Add(fValue);
        }
    }

    if (pRes->GetList(&cList, pStruct, "StringList"))
    {
        CExoString sValue;

        for (i = 0; i < pRes->GetListCount(&cList); i++)
        {
            pRes->GetListElement(&sElement, &cList, i);
            sValue = pRes->ReadFieldCExoString(&sElement, "Parameter", bSuccess, "");
            m_sParamString.Add(sValue);
        }
    }

    if (pRes->GetList(&cList, pStruct, "ObjectList"))
    {
        for (i = 0; i < pRes->GetListCount(&cList); i++)
        {
            pRes->GetListElement(&sElement, &cList, i);
            oidValue = pRes->ReadFieldDWORD(&sElement, "Parameter", bSuccess, 0);

            m_oidParamObjectID.Add(oidValue);
        }
    }

    return TRUE;
}

// PC 0x00478D90
BOOL CScriptEvent::operator==(const CScriptEvent& cEvent) const
{
    int i;

    if (m_nParamInteger.GetSize() != cEvent.m_nParamInteger.GetSize())
    {
        return FALSE;
    }

    for (i = 0; i < m_nParamInteger.GetSize(); i++)
    {
        if (m_nParamInteger.element[i] != cEvent.m_nParamInteger.element[i])
        {
            return FALSE;
        }
    }

    if (m_fParamFloat.GetSize() != cEvent.m_fParamFloat.GetSize())
    {
        return FALSE;
    }

    for (i = 0; i < m_fParamFloat.GetSize(); i++)
    {
        if (m_fParamFloat.element[i] != cEvent.m_fParamFloat.element[i])
        {
            return FALSE;
        }
    }

    if (m_oidParamObjectID.GetSize() != cEvent.m_oidParamObjectID.GetSize())
    {
        return FALSE;
    }

    for (i = 0; i < m_oidParamObjectID.GetSize(); i++)
    {
        if (m_oidParamObjectID.element[i] != cEvent.m_oidParamObjectID.element[i])
        {
            return FALSE;
        }
    }

    if (m_sParamString.GetSize() != cEvent.m_sParamString.GetSize())
    {
        return FALSE;
    }

    for (i = 0; i < m_sParamString.GetSize(); i++)
    {
        const CExoString* pOther = cEvent.m_sParamString.element;
        const CExoString* pThis = m_sParamString.element;

        if (pThis[i] != pOther[i])
        {
            return FALSE;
        }
    }

    return TRUE;
}

BOOL CScriptEvent::operator!=(const CScriptEvent& cEvent) const
{
    return !(*this == cEvent);
}
