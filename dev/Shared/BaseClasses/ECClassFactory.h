#ifndef ECCLASSFACTORY_H
#define ECCLASSFACTORY_H

#include <hash_map>
#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/BaseClasses/CRC.h"

namespace ECBase
{

template <class T>
class ECClassFactory
{
public:
    typedef T* (*CreateFunction)();

    struct ClassInfo
    {
        ClassInfo()
            : m_pfnCreate(0)
            , m_nFlags(0)
        {
        }

        ClassInfo(CreateFunction a_pfnCreate, const ECString& a_sName)
            : m_pfnCreate(a_pfnCreate)
            , m_sName(a_sName)
            , m_nFlags(0)
        {
        }

        CreateFunction m_pfnCreate;
        ECString       m_sName;
        unsigned int   m_nFlags;
    };

    static ECClassFactory<T>* GetInstance()
    {
        static ECClassFactory<T> s_Instance;
        return &s_Instance;
    }

    template <class U>
    static T* CreateClass()
    {
        return new U();
    }

    template <class U>
    void Register(const ECString& a_sName)
    {
        unsigned int nKey = ComputeCRC32(a_sName.c_str(), a_sName.length());
        m_mapClasses[nKey] = ClassInfo(&CreateClass<U>, a_sName);
    }

    stdext::hash_map<unsigned int, ClassInfo> m_mapClasses;
};

}

#endif // ECCLASSFACTORY_H
