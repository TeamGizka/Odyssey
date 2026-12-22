#ifndef __NWCSPELLVISUAL_H__
#define __NWCSPELLVISUAL_H__

#include "exoresman.h"

class CAurObject;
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

    CAurObject* m_pHeadConjureVisual;
    CAurObject* m_pHandConjureVisual;
    CAurObject* m_pGroundConjureVisual;
    CAurObject* m_pHeadCastVisual;
    CAurObject* m_pHandCastVisual;
    CAurObject* m_pGroundCastVisual;
    unsigned long m_nConjureTime;
    unsigned long m_nCastTime;
    BOOL m_bTimerRunning;
    BOOL m_bHeadConjureFaded;
    BOOL m_bHandConjureFaded;
    BOOL m_bGroundConjureFaded;
};

#endif
