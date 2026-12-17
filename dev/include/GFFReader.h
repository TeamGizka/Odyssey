#ifndef GFFREADER_H
#define GFFREADER_H

#include "../Shared/BaseClasses/ECString.h"

class CExoLocString;
class CResRef
{
public:
    CResRef();
    CResRef(const char* pName);
    bool IsBlank() const;
    void GetString(ECBase::ECString& sValue) const;

    char m_aName[16];
};

struct CResStruct
{
    unsigned int m_nIndex;
    unsigned int m_nType;
    void*        m_pData;
};

struct CResList
{
    unsigned int m_nIndex;
    unsigned int m_nCount;
    void*        m_pData;
    unsigned int m_nType;
    unsigned int m_nOffset;
};

class CResGFF
{
public:
    float ReadFieldFLOAT(CResStruct* pStruct, const char* pLabel, int& bSuccess, float fDefault);
    int ReadFieldINT(CResStruct* pStruct, const char* pLabel, int& bSuccess, int nDefault);
    unsigned int ReadFieldDWORD(CResStruct* pStruct, const char* pLabel, int& bSuccess, unsigned int nDefault);
    unsigned char ReadFieldBYTE(CResStruct* pStruct, const char* pLabel, int& bSuccess, unsigned char nDefault);
    ECBase::ECString ReadFieldCExoString(CResStruct* pStruct, const char* pLabel, int& bSuccess, const ECBase::ECString& sDefault);
    ECBase::ECString ReadFieldCExoLocString(CResStruct* pStruct, const char* pLabel, int& bSuccess, const ECBase::ECString& sDefault);
    CResRef ReadFieldCResRef(CResStruct* pStruct, const char* pLabel, int& bSuccess, const CResRef& rDefault);
    bool GetStructFromStruct(CResStruct* pResult, CResStruct* pStruct, const char* pLabel);
    bool GetList(CResList* pList, CResStruct* pStruct, const char* pLabel);
    int GetListCount(CResList* pList);
    bool GetListElement(CResStruct* pElement, CResList* pList, int nIndex);
};

#endif // GFFREADER_H
