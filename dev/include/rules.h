#ifndef RULES_H
#define RULES_H

#include "m2da.h"

class CRules
{
public:
    void*          m_pRulesData;
    CTwoDimArrays* m_p2DArrays;

    bool Get2DAFloat(int n2DA, int nRow, unsigned int nColumn, float& fValue);
};

extern CRules* g_pRules;

#endif // RULES_H
