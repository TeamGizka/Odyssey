#ifndef _EXORAND_H_
#define _EXORAND_H_

///////////////////////////////////////////////////////////////////////////////
//  CExoRand
//
//  The random numbers of the game: one seed, kept in the saved game.
///////////////////////////////////////////////////////////////////////////////

class CExoRand
{
public:
    CExoRand()
        : m_nSeed(1)
    {
    }
    int Rand()
    {
        m_nSeed = m_nSeed * 22695477 + 1;
        return (m_nSeed >> 16) & 0x7FFF;
    }
    void SetSeed(unsigned long nSeed) { m_nSeed = nSeed; }
    unsigned long GetSeed() { return m_nSeed; }

    unsigned long m_nSeed;
};

#endif
