#include "WorldDatabase.h"
#include "WDObject.h"
#include "../Logging.h"

const int WorldDatabase::s_nImmediatePriority = 1;
const int WorldDatabase::s_nHighPriority = 2;
const int WorldDatabase::s_nDefaultPriority = 3;

WorldDatabase* WorldDatabase::s_pInstance = NULL;

// PC 0x004C52E0
void WorldDatabase::StartServices()
{
    EC_ASSERT(s_pInstance == NULL, L"Multiple calls to StartServices");
    EC::WDObject::RegisterTypes();
    s_pInstance = new WorldDatabase();
}

// PC 0x004C5360
void WorldDatabase::StopServices()
{
    if (s_pInstance != NULL)
    {
        s_pInstance->Reset(false);
        s_pInstance = NULL;
    }
}

// PC 0x004C5380
WorldDatabase* WorldDatabase::GetInstance()
{
    EC_ASSERT(s_pInstance != NULL, L"Attempting to access WorldDatabase before calling StartServices");
    return s_pInstance;
}
