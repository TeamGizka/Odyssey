#ifndef __NWCSPELLVISUAL_H__
#define __NWCSPELLVISUAL_H__

#include "exoresman.h"

class Gob;
class CSWCCreature;

#define SPELL_VISUAL_CONJURE_DURATION 5000

class CSWCSpellCastVisual
{
public:
    CSWCSpellCastVisual();
    ~CSWCSpellCastVisual();

    void UnloadConjureVisual();
    void UnloadCastVisual();
    void UpdateTimer(unsigned long nTime);
    BOOL LoadConjureVisual(CResRef cHeadVisual, CResRef cHandVisual,
                           CResRef cGroundVisual, CResRef cSound,
                           CResRef cVocalization, CSWCCreature* pCreature);
    BOOL LoadCastVisual(CResRef cHeadVisual, CResRef cHandVisual,
                        CResRef cGroundVisual, CSWCCreature* pCreature);
    void SetConjureDone(CAurObject* pObject);

    Gob* m_pHeadConjureVisual;
    Gob* m_pHandConjureVisual;
    Gob* m_pGroundConjureVisual;
    Gob* m_pHeadCastVisual;
    Gob* m_pHandCastVisual;
    Gob* m_pGroundCastVisual;
    unsigned long m_nConjureTime;
    unsigned long m_nCastTime;
    BOOL m_bTimerRunning;
    BOOL m_bHeadConjureFaded;
    BOOL m_bHandConjureFaded;
    BOOL m_bGroundConjureFaded;
};

#endif
