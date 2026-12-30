///////////////////////////////////////////////////////////////////////////////
//  fsm.cpp
//
//  A finite state machine: states, inputs, and the table of transitions
//  from each state on each input.
///////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include "exobase.h"
#include "fsm.h"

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
//
//
//
//
//

// PC 0x00474730
CFSM::CFSM()
{
    m_nState = 0;
    m_nNumStates = 0;
    m_nNumInputs = 0;
    m_pTransitions = NULL;
    m_pStateTags = NULL;
    m_pInputTags = NULL;
    m_pSoundIndices = NULL;
    m_pTransitional = NULL;
    m_nClass = 0;
    m_nInputAuto = -1;
    m_nInputLeft = -1;
    m_nInputRight = -1;
    m_nInputUp = -1;
    m_nInputDown = -1;
    m_nPrevStateDepth = 0;
}

// PC 0x00474770
CFSM::~CFSM()
{
    delete[] m_pTransitions;
    delete[] m_pStateTags;
    delete[] m_pInputTags;
    delete[] m_pSoundIndices;
    delete[] m_pTransitional;
}

// PC 0x004747B0
int* CFSM::Init(int nNumStates, int nNumInputs)
{
    int i;

    delete[] m_pTransitions;
    m_pTransitions = new int[nNumStates * nNumInputs];
    for (i = 0; i < nNumStates * nNumInputs; i++)
    {
        m_pTransitions[i] = -1;
    }
    m_nNumStates = nNumStates;
    m_nNumInputs = nNumInputs;

    delete[] m_pStateTags;
    delete[] m_pInputTags;
    m_pStateTags = new char[nNumStates * FSM_TAG_LENGTH];
    m_pInputTags = new char[nNumInputs * FSM_TAG_LENGTH];
    memset(m_pStateTags, 0, nNumStates * FSM_TAG_LENGTH);
    memset(m_pInputTags, 0, nNumInputs * FSM_TAG_LENGTH);

    delete[] m_pSoundIndices;
    m_pSoundIndices = new int[nNumStates];
    for (i = 0; i < nNumStates; i++)
    {
        m_pSoundIndices[i] = -1;
    }

    delete[] m_pTransitional;
    m_pTransitional = new bool[nNumStates];
    memset(m_pTransitional, 0, nNumStates);

    return m_pTransitions;
}

// PC 0x004748E0
BOOL CFSM::SetTransition(int nState, int nInput, int nNextState)
{
    BOOL bResult = FALSE;
    if (nState >= 0 && nState < m_nNumStates && nInput >= 0 && nInput < m_nNumInputs)
    {
        m_pTransitions[nState * m_nNumInputs + nInput] = nNextState;
        if (nInput == m_nInputAuto && nNextState != -1)
        {
            m_pTransitional[nState] = true;
        }
        bResult = TRUE;
    }
    return bResult;
}

// PC 0x00474930
BOOL CFSM::SetState(int nState)
{
    BOOL bResult = FALSE;
    if (nState >= 0 && nState < m_nNumStates)
    {
        m_nState = nState;
        bResult = TRUE;
    }
    return bResult;
}

// Dead code: not in the PC executable
int CFSM::Feed()
{
    int nFirst = m_nState * m_nNumInputs;
    for (int i = nFirst; i < nFirst + m_nNumInputs; i++)
    {
        if (m_pTransitions[i] != -1)
        {
            m_nState = m_pTransitions[i];
            return i - nFirst;
        }
    }
    return -1;
}

// PC 0x00474950
int CFSM::Feed(int nInput)
{
    if (nInput >= 0 && nInput < m_nNumInputs)
    {
        int nIndex = m_nState * m_nNumInputs + nInput;
        if (m_pTransitions[nIndex] != -1)
        {
            m_nState = m_pTransitions[nIndex];
        }
        return m_pTransitions[nIndex];
    }
    return -1;
}

// Dead code: not in the PC executable
int CFSM::GetInputForState(int nState)
{
    int i;
    for (i = 0; i < m_nNumInputs * m_nNumStates; i++)
    {
        if (m_pTransitions[i] == nState)
        {
            break;
        }
    }
    if (i < m_nNumInputs * m_nNumStates)
    {
        return i % m_nNumInputs;
    }
    return -1;
}

// PC 0x00474990
int CFSM::GetPrevState(int nState, int& nInput)
{
    int nSavedState = m_nState;
    int nPrevState = -1;
    int nPrevInput = -1;

    for (int nFrom = 0; nFrom < m_nNumStates && nPrevState == -1; nFrom++)
    {
        for (int nOn = 0; nOn < m_nNumInputs && nPrevState == -1; nOn++)
        {
            m_nState = nFrom;
            if (Feed(nOn) == nState)
            {
                nPrevState = nFrom;
                nPrevInput = nOn;
                if (nOn == m_nInputAuto)
                {
                    // follow the "auto" input back to the state that fed it
                    EXOWARNING(m_nPrevStateDepth < m_nNumStates, "CFSM::GetPrevState(): Bad data! The FSM has a cycle that feeds on \"auto\" input");

                    EXOASSERT(m_nPrevStateDepth < m_nNumStates);
                    m_nPrevStateDepth++;

                    int nAutoInput;
                    int nAutoState = GetPrevState(nFrom, nAutoInput);
                    if (nAutoState != -1)
                    {
                        nPrevState = nAutoState;
                        nPrevInput = nAutoInput;
                    }
                }
            }
        }
    }

    m_nPrevStateDepth = 0;
    m_nState = nSavedState;

    if (nPrevState == -1)
    {
        nInput = -1;
        return -1;
    }
    nInput = nPrevInput;
    return nPrevState;
}

int CFSM::GetStateForInput(int nInput)
{
    int nState = 0;
    for (int i = nInput; i < m_nNumInputs * m_nNumStates; i += m_nNumInputs)
    {
        if (m_pTransitions[i] != -1)
        {
            break;
        }
        nState++;
    }
    if (nState == m_nNumStates)
    {
        return -1;
    }
    return nState;
}

// PC 0x00474AC0
char* CFSM::GetStateTag(int nState)
{
    if (nState < 0 || nState >= m_nNumStates)
    {
        return NULL;
    }
    return m_pStateTags + nState * FSM_TAG_LENGTH;
}

// PC 0x00474AE0
char* CFSM::GetInputTag(int nInput)
{
    if (nInput < 0 || nInput >= m_nNumInputs)
    {
        return NULL;
    }
    return m_pInputTags + nInput * FSM_TAG_LENGTH;
}

// PC 0x00474B00
int CFSM::GetInputId(char* szTag)
{
    int i = 0;
    int nId = -1;
    for (; nId == -1 && i < m_nNumInputs; i++)
    {
        if (strncmp(szTag, m_pInputTags + i * FSM_TAG_LENGTH, FSM_TAG_LENGTH) == 0)
        {
            nId = i;
        }
    }
    return nId;
}

// PC 0x00474B50
int CFSM::GetStateId(char* szTag)
{
    int i = 0;
    int nId = -1;
    for (; nId == -1 && i < m_nNumStates; i++)
    {
        if (strncmp(szTag, m_pStateTags + i * FSM_TAG_LENGTH, FSM_TAG_LENGTH) == 0)
        {
            nId = i;
        }
    }
    return nId;
}

// PC 0x00474BA0
bool CFSM::IsTransitional(int nState)
{
    if (nState < 0 || nState >= m_nNumStates)
    {
        return false;
    }
    return m_pTransitional[nState];
}

// PC 0x00474BC0
int CFSM::GetUse(int nState, int nUse)
{
    int i = 0;
    int nInput = -1;
    int nCount = 0;
    int* pRow = &m_pTransitions[nState * m_nNumInputs];
    for (; nInput == -1 && i < m_nNumInputs; i++)
    {
        if (pRow[i] != -1)
        {
            if (nCount == nUse)
            {
                nInput = i;
            }
            nCount++;
        }
    }
    return nInput;
}

// PC 0x00474C10
BOOL CFSM::SetSoundIndex(int nState, int nSoundIndex)
{
    if (nState < 0 || nState >= m_nNumStates)
    {
        return FALSE;
    }
    m_pSoundIndices[nState] = nSoundIndex;
    return TRUE;
}

// PC 0x00474C40
BOOL CFSM::SetStateTag(int nState, char* szTag)
{
    return SetTag(FSM_TAG_STATE, nState, szTag);
}

// PC 0x00474CA0
BOOL CFSM::SetInputTag(int nInput, char* szTag)
{
    BOOL bResult = SetTag(FSM_TAG_INPUT, nInput, szTag);
    if (strncmp(szTag, "auto", 4) == 0)
    {
        m_nInputAuto = nInput;
    }
    else if (strncmp(szTag, "left", 4) == 0)
    {
        m_nInputLeft = nInput;
    }
    else if (strncmp(szTag, "right", 5) == 0)
    {
        m_nInputRight = nInput;
    }
    else if (strncmp(szTag, "up", 2) == 0)
    {
        m_nInputUp = nInput;
    }
    else if (strncmp(szTag, "down", 4) == 0)
    {
        m_nInputDown = nInput;
    }
    return bResult;
}
