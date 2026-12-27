#ifndef _CRESFSM_H_
#define _CRESFSM_H_

#include "exobase.h"
#include "cresstaticfile.h"

///////////////////////////////////////////////////////////////////////////////
//  CFSM
//
//  A state machine: its states, inputs and transitions.
///////////////////////////////////////////////////////////////////////////////

#define FSM_TAG_LENGTH      24

#define FSM_TAG_STATE       0
#define FSM_TAG_INPUT       1

class CFSM
{
public:
    CFSM();
    ~CFSM();

    int* Init(int nNumStates, int nNumInputs);
    int GetState() { return m_nState; }
    int GetClass() { return m_nClass; }
    int GetInputAuto() { return m_nInputAuto; }
    int GetInputLeft() { return m_nInputLeft; }
    int GetInputRight() { return m_nInputRight; }
    int GetInputUp() { return m_nInputUp; }
    int GetInputDown() { return m_nInputDown; }
    BOOL SetTransition(int nState, int nInput, int nNextState);
    BOOL SetState(int nState);
    int Feed(int nInput);
    int GetPrevState(int nState, int& nInput);
    char* GetStateTag(int nState);
    char* GetInputTag(int nInput);
    int GetInputId(char* szTag);
    int GetStateId(char* szTag);
    bool IsTransitional(int nState);
    int GetUse(int nState, int nUse);
    BOOL SetSoundIndex(int nState, int nSoundIndex);
    BOOL SetStateTag(int nState, char* szTag);
    BOOL SetInputTag(int nInput, char* szTag);
    int Feed();
    int GetInputForState(int);
    int GetStateForInput(int);

    BOOL SetTag(int nType, int nIndex, char* szTag)
    {
        int nCount = 0;
        char* pTags = NULL;
        if (nType == FSM_TAG_INPUT)
        {
            pTags = m_pInputTags;
            nCount = m_nNumInputs;
        }
        else if (nType == FSM_TAG_STATE)
        {
            pTags = m_pStateTags;
            nCount = m_nNumStates;
        }
        if (nIndex < 0 || nIndex >= nCount)
        {
            return FALSE;
        }
        unsigned int nLength = strlen(szTag);
        if (nLength < FSM_TAG_LENGTH)
        {
            strncpy(pTags + nIndex * FSM_TAG_LENGTH, szTag, nLength);
            return TRUE;
        }
        return FALSE;
    }

    int m_nState;                           // +0
    int m_nNumStates;                       // +4
    int m_nNumInputs;                       // +8
    int* m_pTransitions;                    // +12, m_nNumStates rows of m_nNumInputs
    char* m_pStateTags;                     // +16, FSM_TAG_LENGTH each
    char* m_pInputTags;                     // +20
    int* m_pSoundIndices;                   // +24
    bool* m_pTransitional;                  // +28
    int m_nClass;                           // +32
    int m_nInputAuto;                       // +36
    int m_nInputLeft;                       // +40
    int m_nInputRight;                      // +44
    int m_nInputUp;                         // +48
    int m_nInputDown;                       // +52
    int m_nPrevStateDepth;                  // +56
};

///////////////////////////////////////////////////////////////////////////////
//  CResFSM
//
//  The state machine resource of a placeable.
///////////////////////////////////////////////////////////////////////////////

class CResFSM : public CResStaticFile
{
public:
    virtual BOOL ParseFile(void* pData);

    CFSM m_cFSM;                            // +160
};

#endif
