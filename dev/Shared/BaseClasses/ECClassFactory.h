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
            , m_pInstance(0)
        {
        }

        ClassInfo(CreateFunction a_pfnCreate, const ECString& a_sName)
            : m_pfnCreate(a_pfnCreate)
            , m_sName(a_sName)
            , m_pInstance(0)
        {
        }

        ~ClassInfo();

        CreateFunction m_pfnCreate;
        ECString       m_sName;
        T*             m_pInstance;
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
    void Register(const ECString& a_sName);

    stdext::hash_map<unsigned int, ClassInfo> m_mapClasses;
};

// PC 0x00474FD0
// PC 0x00606F30
template <class T>
ECClassFactory<T>::ClassInfo::~ClassInfo()
{
    delete m_pInstance;
}

// PC 0x00639530
template <class T>
template <class U>
void ECClassFactory<T>::Register(const ECString& a_sName)
{
    unsigned int nKey = ComputeCRC32(a_sName.c_str(), a_sName.length());
    m_mapClasses[nKey] = ClassInfo(&CreateClass<U>, a_sName);
}

}

#endif // ECCLASSFACTORY_H
