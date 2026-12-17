#ifndef CPARTY_H
#define CPARTY_H

class CCParty
{
public:
    bool IsInCombat() const;
    static int GetControlledIndex();
    static int IsPartyMember(unsigned int nId);
    int GetSelectedCount() const;
    unsigned int GetSelectedCreature() const;

    unsigned char  m_aPartyState[88];
    unsigned int*  m_pMembers;
    unsigned char  m_aSelectionState[4];
    void*          m_pFollowing;
};

#endif // CPARTY_H
