#ifndef SVARTABLE_H
#define SVARTABLE_H

#include "../Shared/BaseClasses/ECDynArray.h"
#include "../Shared/BaseClasses/ECIndexedString.h"
#include "../Shared/BaseClasses/ECString.h"

class CScriptEvent;
class CScriptLocation;
class CSAICommand;

class CScriptVarTable
{
public:
    CScriptVarTable();
    ~CScriptVarTable();

    int GetInteger(const ECBase::ECIndexedString& sName);
    float GetFloat(const ECBase::ECIndexedString& sName);
    ECBase::ECString GetString(const ECBase::ECIndexedString& sName);
    unsigned long GetObject(const ECBase::ECIndexedString& sName);
    CScriptLocation* GetLocation(const ECBase::ECIndexedString& sName);
    unsigned long GetPlayer(const ECBase::ECIndexedString& sName);
    CScriptEvent* GetEvent(const ECBase::ECIndexedString& sName);
    CSAICommand* GetCommand(const ECBase::ECIndexedString& sName);
    ECBase::ECString GetResource(const ECBase::ECIndexedString& sName);

    void SetInteger(const ECBase::ECIndexedString& sName, int nValue, bool bCreate, bool bChanged);
    void SetFloat(const ECBase::ECIndexedString& sName, float fValue, bool bCreate, bool bChanged);
    void SetString(const ECBase::ECIndexedString& sName, const ECBase::ECString& sValue, bool bCreate, bool bChanged);
    void SetObject(const ECBase::ECIndexedString& sName, unsigned long oidValue, bool bCreate, bool bChanged);
    void SetLocation(const ECBase::ECIndexedString& sName, CScriptLocation* pValue, bool bCreate, bool bChanged);
    void SetPlayer(const ECBase::ECIndexedString& sName, unsigned long oidPlayer, bool bCreate, bool bChanged);
    void SetEvent(const ECBase::ECIndexedString& sName, CScriptEvent* pValue, bool bCreate, bool bChanged);
    void SetCommand(const ECBase::ECIndexedString& sName, CSAICommand* pValue, bool bCreate, bool bChanged);
    void SetResource(const ECBase::ECIndexedString& sName, const ECBase::ECString& sValue, bool bCreate, bool bChanged);

    unsigned char                 m_aVariables[208];
    ECBase::ECIndexedStringTable* m_pStringTable;
};

#endif // SVARTABLE_H
