#ifndef RULES_H
#define RULES_H

#include "m2da.h"

class CRules
{
public:
    virtual ~CRules();

    CTwoDimArrays* m_p2DArrays;
    void*          m_pRulesData;

    bool Get2DAFloat(int n2DA, int nRow, unsigned int nColumn, float& fValue);
};

extern CRules* g_pRules;

#endif // RULES_H
