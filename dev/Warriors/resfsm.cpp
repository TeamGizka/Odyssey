///////////////////////////////////////////////////////////////////////////////
//  resfsm.cpp
//
//  The state machine resource of a placeable.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "exobase.h"
#include "cresfsm.h"

#define FSM_LABEL_LENGTH        16

// PC 0x00478000
BOOL CResFSM::ParseFile(void* pData)
{
    CExoString sTag;
    BOOL bSuccess = TRUE;
    CResStruct cTopLevel;
    CResStruct cStruct;
    char szLabel[FSM_LABEL_LENGTH];
    int i;
    int j;

    if (!m_bLoaded)
    {
        return FALSE;
    }
    if (!GetTopLevelStruct(&cTopLevel))
    {
        return FALSE;
    }
    int nNumStates = ReadFieldINT(&cTopLevel, "StateCount", bSuccess, 0);
    if (!bSuccess)
    {
        return FALSE;
    }
    int nNumInputs = ReadFieldINT(&cTopLevel, "InputCount", bSuccess, 0);
    if (!bSuccess)
    {
        return FALSE;
    }
    m_cFSM.Init(nNumStates, nNumInputs);
    if (!GetStructFromStruct(&cStruct, &cTopLevel, "StateNames"))
    {
        return FALSE;
    }
    for (i = 0; i < nNumStates; i++)
    {
        _snprintf(szLabel, FSM_LABEL_LENGTH, "S%d", i);
        sTag = ReadFieldCExoString(&cStruct, szLabel, bSuccess, "");
        if (!bSuccess)
        {
            m_cFSM.Init(0, 0);
            return FALSE;
        }
        m_cFSM.SetStateTag(i, sTag.CStr());
    }
    if (!GetStructFromStruct(&cStruct, &cTopLevel, "InputNames"))
    {
        return FALSE;
    }
    for (i = 0; i < nNumInputs; i++)
    {
        _snprintf(szLabel, FSM_LABEL_LENGTH, "I%d", i);
        sTag = ReadFieldCExoString(&cStruct, szLabel, bSuccess, "");
        if (!bSuccess)
        {
            m_cFSM.Init(0, 0);
            return FALSE;
        }
        m_cFSM.SetInputTag(i, sTag.CStr());
    }
    if (!GetStructFromStruct(&cStruct, &cTopLevel, "StateTrans"))
    {
        return FALSE;
    }
    for (i = 0; i < nNumStates; i++)
    {
        for (j = 0; j < nNumInputs; j++)
        {
            _snprintf(szLabel, FSM_LABEL_LENGTH, "S%d_I%d", i, j);
            m_cFSM.SetTransition(i, j, ReadFieldINT(&cStruct, szLabel, bSuccess, 0));
            if (!bSuccess)
            {
                m_cFSM.Init(0, 0);
                return FALSE;
            }
        }
    }
    if (!GetStructFromStruct(&cStruct, &cTopLevel, "Sound"))
    {
        return FALSE;
    }
    for (i = 0; i < nNumStates; i++)
    {
        _snprintf(szLabel, FSM_LABEL_LENGTH, "Sound%d", i);
        m_cFSM.SetSoundIndex(i, ReadFieldINT(&cStruct, szLabel, bSuccess, -1));
        if (!bSuccess)
        {
            m_cFSM.Init(0, 0);
            return FALSE;
        }
    }
    m_cFSM.m_nClass = ReadFieldINT(&cTopLevel, "Class", bSuccess, 0);
    return TRUE;
}
