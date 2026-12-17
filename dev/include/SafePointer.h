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
    T*   m_pObject;
    bool m_bNotify;
};

}

#endif // SAFEPOINTER_H
