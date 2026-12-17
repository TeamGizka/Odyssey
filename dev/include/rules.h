#ifndef RULES_H
#define RULES_H

#include "m2da.h"

// The tables read by name (the .GDA files of the placeables), kept while something holds them.
class CCached2DAList
{
public:
    CCached2DAList();
    ~CCached2DAList();
    void ClearUnreferenced();

    void* m_pInternal;
};

class CRules
{
public:
    CRules();
    virtual ~CRules();

    CTwoDimArrays*  m_p2DArrays;
    CCached2DAList* m_lstCached2DAs;

    void ClearCached2DAs();
    void Load2das();
    bool Get2DAString(int n2DA, int nRow, unsigned int nColumn, ECBase::ECString& sValue);
    bool Get2DAFloat(int n2DA, int nRow, unsigned int nColumn, float& fValue);
    bool Get2DAInteger(int n2DA, int nRow, unsigned int nColumn, int& nValue);
    bool Get2DABool(int n2DA, int nRow, unsigned int nColumn, bool& bValue);
    int Get2DARowIndex(int n2DA, int nRowId);

    static float GetGlobalFloat(int nRow, unsigned int nColumn, float fDefault);
};

extern CRules* g_pRules;

#endif // RULES_H
