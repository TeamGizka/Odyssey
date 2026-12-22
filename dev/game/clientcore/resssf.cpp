#include "exoresman.h"
// PC 0x006DB650  Xbox 0x0010CAB0
CResSSF::CResSSF()
{
    m_bServiced = FALSE;
}
// PC 0x006DB670  Xbox 0x0010CAD0
CResSSF::~CResSSF()
{
}
// Dead code: not in the PC executable
BOOL CResSSF::IsLoaded()
{
    return m_bServiced;
}
// PC 0x006DB680  Xbox 0x0010CAE0
BOOL CResSSF::OnResourceFreed()
{
    m_bServiced = FALSE;
    return TRUE;
}
// PC 0x006DB690  Xbox 0x0010CAF0
BOOL CResSSF::OnResourceServiced()
{
    if (m_pResource == 0)
        return FALSE;
    if (m_bServiced != FALSE)
        return TRUE;
    m_bServiced = TRUE;
    return TRUE;
}
