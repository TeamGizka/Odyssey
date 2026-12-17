#include "../include/rules.h"
#include "Logging.h"

using namespace ECBase;

// PC 0x00A2CB60
void CRules::ClearCached2DAs()
{
    if (m_lstCached2DAs != NULL)
    {
        m_lstCached2DAs->ClearUnreferenced();
    }
}

// PC 0x00A2CB70
CRules::~CRules()
{
    if (m_p2DArrays != NULL)
    {
        delete m_p2DArrays;
        m_p2DArrays = NULL;
    }
    if (m_lstCached2DAs != NULL)
    {
        delete m_lstCached2DAs;
        m_lstCached2DAs = NULL;
    }
}

// PC 0x00A2CBC0
void CRules::Load2das()
{
    if (m_p2DArrays == NULL)
    {
        m_p2DArrays = new CTwoDimArrays();
    }
    if (!m_p2DArrays->LoadG2DAs())
    {
        EC_LOG(EC::LogType_Error, L"CRules::CRules: Can't load 2DA's.");
    }
    m_p2DArrays->LoadM2DAs();
}

// PC 0x00A2CC40
bool CRules::Get2DAString(int n2DA, int nRow, unsigned int nColumn, ECString& sValue)
{
    C2DASource* p2DA = m_p2DArrays->Get2DA(n2DA);
    EC_ASSERT(p2DA, NULL);
    if (p2DA != NULL)
    {
        return p2DA->GetString(nRow, nColumn, sValue);
    }
    return false;
}

// PC 0x00A2CC80
bool CRules::Get2DAFloat(int n2DA, int nRow, unsigned int nColumn, float& fValue)
{
    C2DASource* p2DA = m_p2DArrays->Get2DA(n2DA);
    EC_ASSERT(p2DA, NULL);
    if (p2DA != NULL)
    {
        return p2DA->GetFloat(nRow, nColumn, fValue);
    }
    return false;
}

// PC 0x00A2CCC0
bool CRules::Get2DAInteger(int n2DA, int nRow, unsigned int nColumn, int& nValue)
{
    C2DASource* p2DA = m_p2DArrays->Get2DA(n2DA);
    EC_ASSERT(p2DA, NULL);
    if (p2DA != NULL)
    {
        return p2DA->GetInteger(nRow, nColumn, nValue);
    }
    return false;
}

// PC 0x00A2CD00
bool CRules::Get2DABool(int n2DA, int nRow, unsigned int nColumn, bool& bValue)
{
    C2DASource* p2DA = m_p2DArrays->Get2DA(n2DA);
    EC_ASSERT(p2DA, NULL);
    if (p2DA != NULL)
    {
        return p2DA->GetBool(nRow, nColumn, bValue);
    }
    return false;
}

// PC 0x00A2CD40
int CRules::Get2DARowIndex(int n2DA, int nRowId)
{
    C2DASource* p2DA = m_p2DArrays->Get2DA(n2DA);
    EC_ASSERT(p2DA, NULL);
    if (p2DA != NULL)
    {
        return p2DA->GetRowIndex(nRowId);
    }
    return -1;
}

// PC 0x00A2CD70
float CRules::GetGlobalFloat(int nRow, unsigned int nColumn, float fDefault)
{
    C2DASource* pGlobals = g_pRules->m_p2DArrays->Get2DA(TWODA_GLOBALS);
    if (pGlobals != NULL)
    {
        if (!pGlobals->GetFloat(nRow, nColumn, fDefault))
        {
            EC_LOG(EC::LogType_Error, L"Global 2da data for row %i was not found", nRow);
        }
    }
    return fDefault;
}

// PC 0x00A2CDC0
CRules::CRules()
    : m_p2DArrays(NULL)
{
    m_lstCached2DAs = new CCached2DAList();
}
