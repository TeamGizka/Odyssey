#ifndef ATTRIBUTESTORAGEPOLICIES_H
#define ATTRIBUTESTORAGEPOLICIES_H

namespace SmartData
{

template <class T>
class ExternalStorage
{
public:
    ExternalStorage() : m_pData(0) {}
    explicit ExternalStorage(const T& data) : m_pData(0) {}

    const T& GetData() const;
    void SetData(const T& data);
    bool IsDifferent(const T& data) const;

protected:
    T* m_pData;
};

template <class T>
class InternalStorage
{
public:
    const T& GetData() const;

protected:
    InternalStorage() : m_Data() {}
    explicit InternalStorage(const T& data) : m_Data(data) {}

protected:
    T m_Data;
};

}

#endif // ATTRIBUTESTORAGEPOLICIES_H
