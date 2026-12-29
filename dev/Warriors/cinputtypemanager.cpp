///////////////////////////////////////////////////////////////////////////////
//  cinputtypemanager.cpp
//
//  Who holds the input: the newest manager that still exists decides.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cinputtypemanager.h"
#include "cappbase.h"

int CInputTypeManager::m_nNextID;
CExoArrayList<CInputData> CInputTypeManager::m_DataArray;

// PC 0x00459840
void CInputTypeManager::SetInputClass()
{
    if (m_DataArray.num > 0)
    {
        int nInputClass;
        switch (m_DataArray[m_DataArray.num - 1].m_nInputType)
        {
        case INPUT_TYPE_GUI:
            nInputClass = INPUT_CLASS_GUI;
            break;
        case INPUT_TYPE_COMBAT:
            nInputClass = INPUT_CLASS_GAME;
            break;
        case INPUT_TYPE_MINI:
            nInputClass = INPUT_CLASS_MINIGAME;
            break;
        case INPUT_TYPE_MOVIE:
            nInputClass = INPUT_CLASS_RESERVED3;
            break;
        case INPUT_TYPE_PLACE:
            nInputClass = INPUT_CLASS_RESERVED6;
            break;
        case INPUT_TYPE_NONE:
            nInputClass = INPUT_CLASS_TRANSITION;
            break;
        default:
            nInputClass = INPUT_CLASS_NONE;
            break;
        }
        g_pAppBase->SetInputClass(nInputClass);
    }
}

const char* iTypeToString(eInputType nInputType)
{
    static const char* asNames[] = { "GUI", "COMBAT", "PC", "MINI", "MOVIE", "PLACE", "NONE" };
    if (nInputType >= INPUT_TYPE_GUI && nInputType <= INPUT_TYPE_NONE)
    {
        return asNames[nInputType];
    }
    return "???";
}

// PC 0x00459930
CInputTypeManager::CInputTypeManager(eInputType nInputType)
{
    CInputData cInputData;
    cInputData.m_nInputType = nInputType;
    cInputData.m_nID = m_nNextID;
    m_nID = m_nNextID;
    m_DataArray.Add(cInputData);
    SetInputClass();
    m_nNextID++;
}

// PC 0x00459970
CInputTypeManager::~CInputTypeManager()
{
    int nCount = m_DataArray.num;
    for (int i = 0; i < nCount; i++)
    {
        if (m_DataArray[i].m_nID == m_nID)
        {
            m_DataArray.DelIndex(i);
            break;
        }
    }
    SetInputClass();
}

void CInputTypeManager::FinalClean()
{
    m_DataArray.SetSize(0);
}
