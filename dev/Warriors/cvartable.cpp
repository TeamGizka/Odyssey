///////////////////////////////////////////////////////////////////////////////
//  cvartable.cpp
//
//  The numbered script variables of the objects, kept by the campaign.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "resgff.h"
#include "cvartable.h"
#include "scriptclasses.h"

const int CScriptVarTable::VARTYPE_INTEGER = 1;
const int CScriptVarTable::VARTYPE_FLOAT = 2;
const int CScriptVarTable::VARTYPE_STRING = 3;
const int CScriptVarTable::VARTYPE_OBJECT = 4;
const int CScriptVarTable::VARTYPE_LOCATION = 5;

// PC 0x00472810
CScriptVar* CScriptVarTable::MatchIndex(unsigned long oidObject, unsigned short nIndex, unsigned short nType, BOOL bCreate)
{
    for (int i = 0; i < num; i++)
    {
        if ((*this)[i].m_nType == nType && (*this)[i].m_oidObject == oidObject && (*this)[i].m_nIndex == nIndex)
        {
            return &(*this)[i];
        }
    }

    if (bCreate)
    {
        CScriptVar var;
        var.m_oidObject = oidObject;
        var.m_nIndex = nIndex;
        var.m_nType = nType;
        var.m_nValue = 0;

        if (nType == SCRIPTVAR_TYPE_STRING)
        {
            var.m_psValue = new CExoString;
        }
        else if (nType == SCRIPTVAR_TYPE_LOCATION)
        {
            var.m_plValue = new CScriptLocation;
        }

        Add(var);
        return &(*this)[num - 1];
    }

    return NULL;
}

// PC 0x004724F0
void CScriptVarTable::DeleteIndex(unsigned long oidObject, unsigned short nIndex, unsigned short nType)
{
    for (int i = 0; i < num; i++)
    {
        if ((*this)[i].m_nType == nType && (*this)[i].m_oidObject == oidObject && (*this)[i].m_nIndex == nIndex)
        {
            DelIndex(i);
            return;
        }
    }
}

// PC 0x00472A10
int CScriptVarTable::GetInt(unsigned long oidObject, unsigned short nIndex)
{
    int nValue = 0;
    CScriptVar* pVar = MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_INT, FALSE);

    if (pVar != NULL)
    {
        nValue = pVar->m_nValue;
    }

    return nValue;
}

// PC 0x00472A40
float CScriptVarTable::GetFloat(unsigned long oidObject, unsigned short nIndex)
{
    float fValue = 0.0f;
    CScriptVar* pVar = MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_FLOAT, FALSE);

    if (pVar != NULL)
    {
        fValue = pVar->m_fValue;
    }

    return fValue;
}

// PC 0x00472A70
CExoString CScriptVarTable::GetString(unsigned long oidObject, unsigned short nIndex)
{
    CExoString sValue;
    CScriptVar* pVar = MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_STRING, FALSE);

    if (pVar != NULL)
    {
        sValue = *pVar->m_psValue;
    }

    return sValue;
}

// PC 0x00472B10
CObjectId CScriptVarTable::GetObjectA(unsigned long oidObject, unsigned short nIndex)
{
    CObjectId oidValue = CObjectId::INVALID_OID;
    CScriptVar* pVar = MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_OBJECT, FALSE);

    if (pVar != NULL)
    {
        oidValue.m_nId = pVar->m_oidValue;
    }

    return oidValue;
}

// PC 0x00472B50
CScriptLocation CScriptVarTable::GetLocation(unsigned long oidObject, unsigned short nIndex)
{
    CScriptLocation lLocation;
    CScriptVar* pVar = MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_LOCATION, FALSE);

    if (pVar != NULL)
    {
        lLocation = *pVar->m_plValue;
    }

    return lLocation;
}

// PC 0x00472BF0
void CScriptVarTable::SetInt(unsigned long oidObject, unsigned short nIndex, int nValue)
{
    MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_INT, TRUE)->m_nValue = nValue;
}

// PC 0x00472C10
void CScriptVarTable::SetFloat(unsigned long oidObject, unsigned short nIndex, float fValue)
{
    MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_FLOAT, TRUE)->m_fValue = fValue;
}

// PC 0x00472C30
void CScriptVarTable::SetString(unsigned long oidObject, unsigned short nIndex, CExoString& sValue)
{
    CScriptVar* pVar = MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_STRING, TRUE);
    *pVar->m_psValue = sValue;
}

void CScriptVarTable::SetObject(unsigned long oidObject, unsigned short nIndex, CObjectId& oidValue)
{
    MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_OBJECT, TRUE)->m_oidValue = oidValue.GetId();
}

// PC 0x00472C60
void CScriptVarTable::SetObject(unsigned long oidObject, unsigned short nIndex, unsigned long oidValue)
{
    MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_OBJECT, TRUE)->m_oidValue = oidValue;
}

// PC 0x00472C80
void CScriptVarTable::SetLocation(unsigned long oidObject, unsigned short nIndex, CScriptLocation lValue)
{
    *MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_LOCATION, TRUE)->m_plValue = lValue;
}

// PC 0x004725C0
CScriptVarTable::~CScriptVarTable()
{
    for (int i = 0; i < num; i++)
    {
        if ((*this)[i].m_nType == SCRIPTVAR_TYPE_STRING)
        {
            delete (*this)[i].m_psValue;
        }

        if ((*this)[i].m_nType == SCRIPTVAR_TYPE_LOCATION)
        {
            delete (*this)[i].m_plValue;
        }
    }
}

// PC 0x00472700
void CScriptVarTable::DestroyInt(unsigned long oidObject, unsigned short nIndex)
{
    DeleteIndex(oidObject, nIndex, SCRIPTVAR_TYPE_INT);
}

// PC 0x00472720
void CScriptVarTable::DestroyFloat(unsigned long oidObject, unsigned short nIndex)
{
    DeleteIndex(oidObject, nIndex, SCRIPTVAR_TYPE_FLOAT);
}

// PC 0x00472740
void CScriptVarTable::DestroyString(unsigned long oidObject, unsigned short nIndex)
{
    DeleteIndex(oidObject, nIndex, SCRIPTVAR_TYPE_STRING);
}

// PC 0x00472760
void CScriptVarTable::DestroyObject(unsigned long oidObject, unsigned short nIndex)
{
    DeleteIndex(oidObject, nIndex, SCRIPTVAR_TYPE_OBJECT);
}

// PC 0x00472780
void CScriptVarTable::DestroyLocation(unsigned long oidObject, unsigned short nIndex)
{
    DeleteIndex(oidObject, nIndex, SCRIPTVAR_TYPE_LOCATION);
}

// PC 0x00472CF0
void CScriptVarTable::LoadVarTable(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    CResStruct sElement;
    CResStruct sLocation;
    CResList lstVars;
    CScriptLocation lLocation;
    CExoString sString;

    if (pRes->GetList(&lstVars, pStruct, "VarTable"))
    {
        for (unsigned long i = 0; i < pRes->GetListCount(&lstVars); i++)
        {
            pRes->GetListElement(&sElement, &lstVars, i);
            unsigned long oidObject = pRes->ReadFieldDWORD(&sElement, "ID", bSuccess, 0);
            unsigned short nIndex = pRes->ReadFieldWORD(&sElement, "Number", bSuccess, 0);

            switch (pRes->ReadFieldWORD(&sElement, "Type", bSuccess, 0))
            {
            case SCRIPTVAR_TYPE_FLOAT:
            {
                float fValue = pRes->ReadFieldFLOAT(&sElement, "Value", bSuccess, 0.0f);
                MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_FLOAT, TRUE)->m_fValue = fValue;
                break;
            }
            case SCRIPTVAR_TYPE_INT:
            {
                int nValue = pRes->ReadFieldINT(&sElement, "Value", bSuccess, 0);
                MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_INT, TRUE)->m_nValue = nValue;
                break;
            }
            case SCRIPTVAR_TYPE_LOCATION:
            {
                pRes->GetStructFromStruct(&sLocation, &sElement, "Value");
                lLocation.LoadLocation(pRes, &sLocation);
                SetLocation(oidObject, nIndex, lLocation);
                break;
            }
            case SCRIPTVAR_TYPE_OBJECT:
            {
                unsigned long oidValue = pRes->ReadFieldDWORD(&sElement, "Value", bSuccess, 0);
                MatchIndex(oidObject, nIndex, SCRIPTVAR_TYPE_OBJECT, TRUE)->m_oidValue = oidValue;
                break;
            }
            case SCRIPTVAR_TYPE_STRING:
            {
                sString = pRes->ReadFieldCExoString(&sElement, "Type", bSuccess, "");
                break;
            }
            default:
                break;
            }
        }
    }
}

// PC 0x00472FB0
void CScriptVarTable::SaveVarTable(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct sElement;
    CResStruct sLocation;
    CResList lstVars;
    CScriptLocation lLocation;

    pRes->AddList(&lstVars, pStruct, "VarTable");

    for (int i = 0; i < num; i++)
    {
        pRes->AddListElement(&sElement, &lstVars, 0);
        pRes->WriteFieldDWORD(&sElement, (*this)[i].m_oidObject, "ID", 0);
        pRes->WriteFieldWORD(&sElement, (*this)[i].m_nIndex, "Number", 0);
        pRes->WriteFieldWORD(&sElement, (*this)[i].m_nType, "Type", 0);

        switch ((*this)[i].m_nType)
        {
        case SCRIPTVAR_TYPE_FLOAT:
            pRes->WriteFieldFLOAT(&sElement, GetFloat((*this)[i].m_oidObject, (*this)[i].m_nIndex), "Value", 0.0f);
            break;
        case SCRIPTVAR_TYPE_INT:
            pRes->WriteFieldINT(&sElement, GetInt((*this)[i].m_oidObject, (*this)[i].m_nIndex), "Value", 0);
            break;
        case SCRIPTVAR_TYPE_LOCATION:
            lLocation = GetLocation((*this)[i].m_oidObject, (*this)[i].m_nIndex);
            pRes->AddStructToStruct(&sLocation, &sElement, "Value", 1);
            lLocation.SaveLocation(pRes, &sLocation);
            break;
        case SCRIPTVAR_TYPE_OBJECT:
            pRes->WriteFieldDWORD(&sElement, GetObjectA((*this)[i].m_oidObject, (*this)[i].m_nIndex).GetId(), "Value", 0);
            break;
        case SCRIPTVAR_TYPE_STRING:
            pRes->WriteFieldCExoString(&sElement, GetString((*this)[i].m_oidObject, (*this)[i].m_nIndex), "Value", "");
            break;
        default:
            break;
        }
    }
}
