#ifndef __APPMANAGER_H__
#define __APPMANAGER_H__

#include "exobase.h"

class CClientExoApp;
class CServerExoApp;
class CObjectTableManager;
class CSWReentrantServerStats;

class CAppManager
{
public:

    enum { OBJECT_TABLE_SERVER = 1 };

    CAppManager();
    ~CAppManager();

    CObjectTableManager* GetObjectTableManager(unsigned long nTable);
    void DoSaveGameScreenShot(const CExoString& sName);
    void ShowServerMem();
    void AllocLargeTempBuffer();
    void FreeLargeTempBuffer();
    void DestroyServer();
    void CreateServer(int nServices);

    CServerExoApp* GetServerExoApp()
    {
        return m_pServerExoApp;
    }

    CClientExoApp* GetClientExoApp()
    {
        return m_pClientExoApp;
    }

    void* m_pLargeTempBuffer;
    CClientExoApp* m_pClientExoApp;
    CServerExoApp* m_pServerExoApp;
    CObjectTableManager* m_pObjectTableManager;
    CObjectTableManager* m_pServerObjectTableManager;
    CSWReentrantServerStats* m_pReentrantServerStats;
    unsigned long m_nApplicationId;
    BOOL m_bServerWasPaused;
#ifdef _XBOX
    unsigned char GetCodeWord();
#endif
    void TakeScreenShot(const CExoString& sFileName);
};

extern "C" CAppManager* g_pAppManager;


#include "exobase.h"



#define OBJECT_LOOKUP_TABLE_SIZE 16

class CObjectLookupTable
{
public:
    CObjectLookupTable();
    ~CObjectLookupTable();

    unsigned long AddID(OBJECT_ID nID);
    OBJECT_ID GetIDFromIndex(unsigned long nIndex);
    unsigned long GetIndexFromID(OBJECT_ID nID);
    void Touch(unsigned long nIndex);
    void GetUpdate(void* pData, unsigned long* pSize);
    void Update(void* pData, unsigned long nSize);

    OBJECT_ID* m_pTable;
    unsigned long m_nFirst;
    unsigned long m_nNext;
    unsigned long m_nReserved;
};

class CObjectTableManager
{
public:
    CObjectTableManager();
    ~CObjectTableManager();

    BOOL CreateNewPlayer(unsigned long nPlayerId);
    void ClearAll();
    BOOL RemovePlayer(unsigned long nPlayerId);
    BOOL Touch(unsigned long nIndex, unsigned long nPlayerId);
    BOOL AddID(OBJECT_ID nID, unsigned long* pIndex, unsigned long nPlayerId);
    OBJECT_ID GetIDFromIndex(unsigned long nIndex, unsigned long nPlayerId);
    unsigned long GetIndexFromID(OBJECT_ID nID, unsigned long nPlayerId);

    CObjectLookupTable* m_apTables[96];
    unsigned long m_nTables;
};


#endif
