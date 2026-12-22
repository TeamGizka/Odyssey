#ifndef __NWREENTRANTSERVER_H__
#define __NWREENTRANTSERVER_H__

#include "exobase.h"

class CSWReentrantServerStats
{
public:

    enum Operation
    {
        OPERATION_LOAD_MODULE = 1,
        OPERATION_SAVE_GAME = 2,
        OPERATION_LOAD_GAME = 3
    };
    // PC 0x004E9ED0 GOG 0x004E9B00 Xbox 0x00011970
    void StartStallEvent(unsigned long nEvent)
    {
        m_bOperationActive = TRUE;
        m_nOperation = nEvent;
        m_bOperationStartPending = TRUE;
        m_nError = 0;
    }

    CSWReentrantServerStats();

    ~CSWReentrantServerStats();

    BOOL m_bOperationActive;
    unsigned long m_nOperation;
    unsigned long m_nProgress;
    unsigned long m_nProgressTotal;
    BOOL m_bOperationStartPending;
    BOOL m_bOperationEndPending;
    CExoString m_sName;
    CExoString m_sSourcePath;
    CExoString m_sDestinationPath;

    unsigned long m_nResourceType;
    unsigned char m_aUnmapped[4];
    unsigned long m_nError;
};

#endif
