#include "DAThreadManager.h"

namespace Eclipse
{

// PC 0x00401000
DAThreadManager::DAThreadManager()
{
    m_bMultithreaded = true;
}

// PC 0x00401030
DAThreadManager::~DAThreadManager()
{
}

// PC 0x004010C0
void DAThreadManager::CreateInstance()
{
    s_pInstance = new DAThreadManager();
}

}
