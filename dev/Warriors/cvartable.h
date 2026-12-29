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
    unsigned long m_oidObject;              // +0
    unsigned short m_nIndex;                // +4
    unsigned short m_nType;                 // +6
    union                                   // +8
    {
        int m_nValue;
        float m_fValue;
        unsigned long m_oidValue;
        CExoString* m_psValue;
        CScriptLocation* m_plValue;
    };
};

class CScriptVarTable : public CExoArrayList<CScriptVar>
{
public:
    ~CScriptVarTable();

    CScriptVar* MatchIndex(unsigned long oidObject, unsigned short nIndex, unsigned short nType, BOOL bCreate);
    void DeleteIndex(unsigned long oidObject, unsigned short nIndex, unsigned short nType);
    int GetInt(unsigned long oidObject, unsigned short nIndex);
    float GetFloat(unsigned long oidObject, unsigned short nIndex);
    CExoString GetString(unsigned long oidObject, unsigned short nIndex);
    CObjectId GetObjectA(unsigned long oidObject, unsigned short nIndex);
    CScriptLocation GetLocation(unsigned long oidObject, unsigned short nIndex);
    void SetInt(unsigned long oidObject, unsigned short nIndex, int nValue);
    void SetFloat(unsigned long oidObject, unsigned short nIndex, float fValue);
    void SetString(unsigned long oidObject, unsigned short nIndex, CExoString& sValue);
    void SetObject(unsigned long oidObject, unsigned short nIndex, unsigned long oidValue);
    void SetLocation(unsigned long oidObject, unsigned short nIndex, CScriptLocation lValue);
    void DestroyInt(unsigned long oidObject, unsigned short nIndex);
    void DestroyFloat(unsigned long oidObject, unsigned short nIndex);
    void DestroyString(unsigned long oidObject, unsigned short nIndex);
    void DestroyObject(unsigned long oidObject, unsigned short nIndex);
    void DestroyLocation(unsigned long oidObject, unsigned short nIndex);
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
