#include "exoresman.h"
// PC 0x00749960 GOG 0x007497B0 Xbox 0x00127600
CResSSF::CResSSF()
{
    m_bServiced = FALSE;
}
// PC 0x00749980 GOG 0x007497D0
CResSSF::~CResSSF()
{
}

// Dead code: not in the PC executable
BOOL CResSSF::IsLoaded()
{
    return m_bServiced;
}
// PC 0x00749990 GOG 0x007497E0 Xbox 0x00127620
BOOL CResSSF::OnResourceFreed()
{
    m_bServiced = FALSE;
    return TRUE;
}
// PC 0x007499A0 GOG 0x007497F0 Xbox 0x00127630
BOOL CResSSF::OnResourceServiced()
{
    if (m_pResource == 0)
        return FALSE;
    if (m_bServiced != FALSE)
        return TRUE;
    m_bServiced = TRUE;
    return TRUE;
}
