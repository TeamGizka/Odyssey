#ifndef TOKENMANAGER_H
#define TOKENMANAGER_H

#include "../SmartData/SmartObject.h"
#include "../Shared/BaseClasses/ECDynArray.h"

namespace SmartData
{

class TokenManager
{
public:
    TokenManager();
    virtual ~TokenManager();

    // PC 0x00455BF0
    static TokenManager* GetInstance()
    {
        if (s_pInstance == NULL)
        {
            s_pInstance = new TokenManager();
        }
        return s_pInstance;
    }

    IAttribute* GetMember(unsigned int nToken);
    int GetPublishedToken(const SmartObject* a_pObject);
    void Unpublish(int a_nToken);
    void AddMember(unsigned int nToken, IAttribute* pAttribute);
    void RegisterMember(const ECBase::ECString& sName, IAttribute* pAttribute)
    {
        unsigned int nNameHash = ECBase::ComputeCRC32(sName.c_str(), sName.size());
        AddMember(nNameHash, pAttribute);
        m_attrRoot.SetMemberName(sName, nNameHash);
    }

    Attribute<AttributeMap, NamedMemberLookup<AttributeMap>, InternalStorage, ObserverNotification> m_attrRoot;
    ECBase::ECDynArray<IAttribute*> m_aScopes;
    unsigned char m_aTokenState[88];

    static TokenManager* s_pInstance;
};

}

#endif // TOKENMANAGER_H
