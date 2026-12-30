#include "cclientexoapp.h"
#include "saicommand.h"

// PC 0x0064A500
BOOL CSAIMaster::ExecuteCommand(CCObject* pObject, CSAICommand* pCommand)
{
    return m_pCommandHandler->ExecuteCommand(pObject, pCommand);
}

// PC 0x0064A510
BOOL CSAIMaster::ClearCommand(CCObject* pObject, CSAICommand* pCommand, int nResult, BOOL bImmediate)
{
    return m_pCommandHandler->ClearCommand(pObject, pCommand, nResult, bImmediate);
}
