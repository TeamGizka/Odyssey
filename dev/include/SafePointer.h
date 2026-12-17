#ifndef SAFEPOINTER_H
#define SAFEPOINTER_H

namespace General
{

template <class T>
class SafePointer
{
public:
    ~SafePointer();

private:
    T*   m_pObject;     // [INFERRED]
    bool m_bNotify;     // [INFERRED]
};

}

#endif // SAFEPOINTER_H
