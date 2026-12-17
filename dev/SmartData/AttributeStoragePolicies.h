#ifndef ATTRIBUTESTORAGEPOLICIES_H
#define ATTRIBUTESTORAGEPOLICIES_H

#include "../Shared/Logging.h"

namespace SmartData
{

template <class T>
class InternalStorage
{
public:
    const T& GetData() const { return m_Data; }
    T& GetData() { return m_Data; }
    void SetData(const T& data) { m_Data = data; }
    bool IsDifferent(const T& data) const { return m_Data != data; }

protected:
    InternalStorage() : m_Data() {}
    explicit InternalStorage(const T& data) : m_Data(data) {}

protected:
    T m_Data;
};

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
template <class T>
class ExternalStorage
{
public:
    ExternalStorage() : m_pData(0) {}
    explicit ExternalStorage(const T& data) : m_pData(0) {}

    const T& GetData() const { return *m_pData; }
    T& GetData() { return *m_pData; }

    bool IsDifferent(const T& data) const
    {
        EC_ASSERT(m_pData != NULL, L"External data not initialized!");
        return *m_pData != data;
    }

    void SetData(const T& data)
    {
        EC_ASSERT(m_pData != NULL, L"External data not initialized!");
        *m_pData = data;
    }

//
//
//
//
//
//
//
    void SetDataPointer(T* pData)
    {
        EC_ASSERT(pData != NULL, L"External data must not be NULL!");
        m_pData = pData;
    }

protected:
    T* m_pData;
};

}

#endif // ATTRIBUTESTORAGEPOLICIES_H
