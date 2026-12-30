#include "sscriptevent.h"

bool CScriptEvent::s_bStaticsInitialized = false;

// PC 0x0069BAA0
void CScriptEvent::InitializeStatics()
{
    if (!s_bStaticsInitialized)
    {
        s_bStaticsInitialized = true;
    }
}

// PC 0x0069BAC0
CScriptEvent::CScriptEvent()
    : m_nEventType(0)
    , m_nCaller(INVALID_OBJECT_ID)
    , m_nTarget(INVALID_OBJECT_ID)
    , m_pParamResource(NULL)
    , m_pParamDataPointer(NULL)
{
    InitializeStatics();
}

// PC 0x0069BBA0
int CScriptEvent::IsEqual(const CScriptEvent* pOther) const
{
    if (m_nEventType != pOther->m_nEventType)
    {
        return FALSE;
    }
    if (m_nCaller != pOther->m_nCaller)
    {
        return FALSE;
    }
    if (m_nTarget != pOther->m_nTarget)
    {
        return FALSE;
    }
    return CDataArrays::IsEqual(pOther);
}

// PC 0x0069C720
CScriptEvent::~CScriptEvent()
{
    if (m_pParamDataPointer != NULL)
    {
        delete m_pParamDataPointer;
        m_pParamDataPointer = NULL;
    }
    if (m_pParamResource != NULL)
    {
        delete m_pParamResource;
        m_pParamResource = NULL;
    }
}
