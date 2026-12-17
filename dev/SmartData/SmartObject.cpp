#include "SmartObject.h"
#include "TokenManager.h"
#include "../Shared/Logging.h"

namespace SmartData
{

ECBase::ECHashMap<unsigned int, ECBase::ECString> NamedMemberLookup::s_MemberNames;

// PC 0x005C5B30
SmartObject::~SmartObject()
{
    int nToken = TokenManager::GetInstance()->GetPublishedToken(this);
    if (nToken != -1)
    {
        EC_LOG(EC::LogType_Error, L"Published SmartObject being destroyed!");
        TokenManager::GetInstance()->Unpublish(nToken);
    }
}

// PC 0x005C5CA0
SmartObject::SmartObject()
{
}

// PC 0x005C5D60
SmartObject::SmartObject(const SmartObject& a_Object)
{
}

}
