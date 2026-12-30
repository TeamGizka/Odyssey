#ifndef _CVARTABLE_H_
#define _CVARTABLE_H_

#include "exobase.h"
#include "cobjectid.h"

class CResGFF;
class CResStruct;
class CScriptLocation;

///////////////////////////////////////////////////////////////////////////////
//  CScriptVar, CScriptVarTable
//
//  The numbered script variables of the objects, kept by the campaign.
///////////////////////////////////////////////////////////////////////////////

#define SCRIPTVAR_TYPE_INT          1
#define SCRIPTVAR_TYPE_FLOAT        2
#define SCRIPTVAR_TYPE_STRING       3
#define SCRIPTVAR_TYPE_OBJECT       4
#define SCRIPTVAR_TYPE_LOCATION     5

class CScriptVar
{
public:
    OBJECT_ID m_oidObject;                  // +0
    unsigned short m_nIndex;                // +4
    unsigned short m_nType;                 // +6
    union                                   // +8
    {
        int m_nValue;
        float m_fValue;
        OBJECT_ID m_oidValue;
        CExoString* m_psValue;
        CScriptLocation* m_plValue;
    };
};

class CScriptVarTable : public CExoArrayList<CScriptVar>
{
public:
    ~CScriptVarTable();

    CScriptVar* MatchIndex(OBJECT_ID oidObject, unsigned short nIndex, unsigned short nType, BOOL bCreate);
    void DeleteIndex(OBJECT_ID oidObject, unsigned short nIndex, unsigned short nType);
    int GetInt(OBJECT_ID oidObject, unsigned short nIndex);
    float GetFloat(OBJECT_ID oidObject, unsigned short nIndex);
    CExoString GetString(OBJECT_ID oidObject, unsigned short nIndex);
    CObjectId GetObjectA(OBJECT_ID oidObject, unsigned short nIndex);
    CScriptLocation GetLocation(OBJECT_ID oidObject, unsigned short nIndex);
    void SetInt(OBJECT_ID oidObject, unsigned short nIndex, int nValue);
    void SetFloat(OBJECT_ID oidObject, unsigned short nIndex, float fValue);
    void SetString(OBJECT_ID oidObject, unsigned short nIndex, CExoString& sValue);
    void SetObject(OBJECT_ID oidObject, unsigned short nIndex, OBJECT_ID oidValue);
    void SetLocation(OBJECT_ID oidObject, unsigned short nIndex, CScriptLocation lValue);
    void DestroyInt(OBJECT_ID oidObject, unsigned short nIndex);
    void DestroyFloat(OBJECT_ID oidObject, unsigned short nIndex);
    void DestroyString(OBJECT_ID oidObject, unsigned short nIndex);
    void DestroyObject(OBJECT_ID oidObject, unsigned short nIndex);
    void DestroyLocation(OBJECT_ID oidObject, unsigned short nIndex);
    void LoadVarTable(CResGFF* pRes, CResStruct* pStruct);
    void SaveVarTable(CResGFF* pRes, CResStruct* pStruct);
    void SetObject(unsigned long, unsigned short, CObjectId&);

    static const int VARTYPE_INTEGER;
    static const int VARTYPE_FLOAT;
    static const int VARTYPE_STRING;
    static const int VARTYPE_OBJECT;
    static const int VARTYPE_LOCATION;
};

#endif
