#ifndef _CCOMBATLOG_H_
#define _CCOMBATLOG_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CCombatLog
//
//  The combat log of the game: the declaration the scripts need.
///////////////////////////////////////////////////////////////////////////////

class CCombatLog
{
public:
    void LogMemory();
    void LogMessage(int nType, const CExoString& sMessage, const CExoString& sParam1, const CExoString& sParam2, const CExoString& sParam3);
    void LogSummary();
};

#endif
