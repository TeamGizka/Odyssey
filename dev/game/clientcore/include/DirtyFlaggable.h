#ifndef DIRTYFLAGGABLE_H
#define DIRTYFLAGGABLE_H

class DirtyFlaggable
{
public:
    virtual ~DirtyFlaggable();
    virtual void OnDirtyChanged() {}

    bool IsDirty() const
    {
        return m_bDirty;
    }
    void SetDirty(bool a_bDirty)
    {
        m_bDirty = a_bDirty;
    }

    bool m_bDirty;
};

#endif // DIRTYFLAGGABLE_H
