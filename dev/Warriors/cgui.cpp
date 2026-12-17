///////////////////////////////////////////////////////////////////////////////
//  cgui.cpp
//
//  The interface manager, the panels it keeps and the mouse.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "cgui.h"
#include "resgff.h"
#include "exo2da.h"
#include "cinputtypemanager.h"
#include "../exosound/exosound.h"
#include "../Aurora/aurgui.h"

CExoString* g_psDebugHitNames;
int g_nDebugHitNames;
int g_nMaxDebugHitNames;

// PC 0x0051B5B0
void CGuiObject::ReleaseMouse(CGuiObject* pObject)
{
    m_pMouseCapture = NULL;
}
// PC 0x0051B610
int CGuiExtent::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    CResStruct cExtent;
    int bSuccess;
    int nResult;

    nResult = pGFF->GetStructFromStruct(&cExtent, &cStruct, "EXTENT");
    if (nResult != 0)
    {
        m_nLeft = pGFF->ReadFieldINT(&cExtent, "LEFT", bSuccess, 0);
        m_nTop = pGFF->ReadFieldINT(&cExtent, "TOP", bSuccess, 0);
        m_nWidth = pGFF->ReadFieldINT(&cExtent, "WIDTH", bSuccess, 0);
        nResult = m_nHeight =
            pGFF->ReadFieldINT(&cExtent, "HEIGHT", bSuccess, 0);
    }
    return nResult;
}
// PC 0x0051B6B0
CGuiExtent CGuiExtent::Intersection(const CGuiExtent& extentFirst,
                                    const CGuiExtent& extentSecond)
{
    CGuiExtent extentResult;

    extentResult.m_nLeft = (extentFirst.m_nLeft > extentSecond.m_nLeft)
                               ? extentFirst.m_nLeft
                               : extentSecond.m_nLeft;
    extentResult.m_nTop = (extentFirst.m_nTop > extentSecond.m_nTop)
                              ? extentFirst.m_nTop
                              : extentSecond.m_nTop;
    extentResult.m_nWidth =
        ((extentFirst.m_nLeft + extentFirst.m_nWidth <
          extentSecond.m_nLeft + extentSecond.m_nWidth)
             ? extentFirst.m_nLeft + extentFirst.m_nWidth
             : extentSecond.m_nLeft + extentSecond.m_nWidth) -
        extentResult.m_nLeft;
    extentResult.m_nHeight =
        ((extentFirst.m_nTop + extentFirst.m_nHeight <
          extentSecond.m_nTop + extentSecond.m_nHeight)
             ? extentFirst.m_nTop + extentFirst.m_nHeight
             : extentSecond.m_nTop + extentSecond.m_nHeight) -
        extentResult.m_nTop;
    return extentResult;
}
// PC 0x0051B730
BOOL CGuiExtent::Contains(int nX, int nY) const
{
    if (nX >= m_nLeft && nY >= m_nTop && nX <= m_nLeft + m_nWidth &&
        nY <= m_nTop + m_nHeight)
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x0051B770
CGuiObject* CGuiObject::HitCheckMouse(int nX, int nY)
{
    if (nX < m_cExtent.m_nLeft || nX > m_cExtent.m_nWidth + m_cExtent.m_nLeft ||
        nY < m_cExtent.m_nTop || nY > m_cExtent.m_nHeight + m_cExtent.m_nTop)
    {
        return NULL;
    }
    if (g_psDebugHitNames != NULL && g_nDebugHitNames < g_nMaxDebugHitNames)
    {
        if (!m_sTag.IsEmpty())
        {
            g_psDebugHitNames[g_nDebugHitNames++] = m_sTag;
            return this;
        }
        if (AsCGuiControl() != NULL)
        {
            if (AsCGuiControl()->AsButton() != NULL)
            {
                g_psDebugHitNames[g_nDebugHitNames++] =
                    AsCGuiControl()->AsButton()->m_cText.m_cParams.m_sText;
                return this;
            }
            if (AsCGuiControl()->AsLabel() != NULL)
            {
                g_psDebugHitNames[g_nDebugHitNames++] =
                    AsCGuiControl()->AsLabel()->m_cText.m_cParams.m_sText;
                return this;
            }
        }
        g_psDebugHitNames[g_nDebugHitNames++] = "";
    }
    return this;
}
// PC 0x0051B8C0
void CGuiPanel::SetExtent(const CGuiExtent& cExtent)
{
    CGuiExtent cBorderExtent;

    m_cExtent = cExtent;
    cBorderExtent.m_nLeft = 0;
    cBorderExtent.m_nTop = 0;
    cBorderExtent.m_nWidth = cExtent.m_nWidth;
    cBorderExtent.m_nHeight = cExtent.m_nHeight;
    m_pBackground->SetExtent(cBorderExtent);
}
// PC 0x0051B920
void CGuiPanel::Update(float fElapsed)
{
    if (m_fDeleteTimer > 0.0f)
    {
        m_fDeleteTimer -= fElapsed;
        if (m_fDeleteTimer <= 0.0f)
        {
            m_pManager->DeletePanel(this);
            m_fDeleteTimer = 0.0f;
        }
    }
    m_cEventScheduler.Update(this, fElapsed);
}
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
// PC 0x0051B970
void CGuiPanel::StartLoadFromLayout(const CResRef& cLayout)
{
    if (m_bLoading)
    {
        EXOWARNING(FALSE, "CGuiPanel::StartLoadFromLayout - already started load");
        return;
    }
    CResGFF* pGFF = new CResGFF(RESTYPE_GUI, "GUI ",
                                cLayout);

    m_pLayout = pGFF;
    if (pGFF->Demand() != NULL)
    {
        CResStruct cStruct;
        CResStruct cBorder;
        int bSuccess;

        {
            CExoString sLayout(cLayout.GetResRefStr());

            m_sTag = CExoString("CGuiPanel.") + sLayout;
        }
        OutputDebugString("\n");
        OutputDebugString(m_sTag.CStr());
        OutputDebugString("\n");

        pGFF->GetTopLevelStruct(&cStruct);
        m_cExtent.Load(pGFF, cStruct);
        m_vColor = pGFF->ReadFieldVector(&cStruct, "COLOR", bSuccess,
                                         Vector(-1.0f, -1.0f, -1.0f));
        if (pGFF->GetStructFromStruct(&cBorder, &cStruct, "BORDER"))
        {
            {
                CExoString sBorder("BORDER");

                m_pBackground->Load(pGFF, cStruct, sBorder);
            }
            CGuiExtent cExtent;

            cExtent.m_nLeft = 0;
            cExtent.m_nTop = 0;
            cExtent.m_nWidth = m_cExtent.m_nWidth;
            cExtent.m_nHeight = m_cExtent.m_nHeight;
            m_pBackground->SetExtent(cExtent);
        }
        else
        {
            CGuiBorderParams& cParams = m_pBackground->m_cParams;

            cParams.SetFillImage(pGFF->ReadFieldCResRef(&cStruct, "BACKGROUND",
                                                        bSuccess, ""));
        }
        SetAlpha(pGFF->ReadFieldFLOAT(&cStruct, "ALPHA", bSuccess, 1.0f));
        pGFF->GetList(&m_lLayoutControls, &cStruct, "CONTROLS");
        m_bLoading = 1;
    }
    else
    {
        EXOWARNING(FALSE, "CGuiPanel::StartLoadFromLayout - can not demand resource");
        delete m_pLayout;
        m_pLayout = NULL;
    }
}
// PC 0x0051BC70
void CGuiPanel::SetBackground(const CResRef& cBackground)
{
    m_pBackground->m_cParams.SetFillImage(cBackground, 0);
}
// PC 0x0051BCD0
void CGuiPanel::StartGameDrawing()
{
    if (m_pGameDrawing != NULL)
    {
        delete m_pGameDrawing;
        m_pGameDrawing = NULL;
    }
}
// PC 0x0051BCF0
void CGuiPanel::GrabInput()
{
    if (m_pInputTypeManager == NULL)
    {
        m_pInputTypeManager = new CInputTypeManager(INPUT_TYPE_GUI);
    }
}
// PC 0x0051BD50
int CGuiManager::LoadGuiSounds()
{
    C2DA* p2DA = new C2DA("guisounds", 0);

    if (p2DA == NULL)
    {
        return 0;
    }
    if (p2DA->Load2DArray() == 0)
    {
        delete p2DA;
        return 0;
    }
    if (p2DA->GetNumRows() > 0)
    {
        CExoString sSoundResRef;

        m_nGuiSounds = (char)p2DA->GetNumRows();
        m_psGuiSounds = new CExoString[m_nGuiSounds];
        if (m_psGuiSounds != NULL)
        {
            for (int i = 0; i < m_nGuiSounds; i++)
            {
                if (p2DA->GetCExoStringEntry(i, "SoundResRef", &sSoundResRef))
                {
                    m_psGuiSounds[i] = sSoundResRef;
                }
            }
        }
    }
    delete p2DA;
    return 1;
}
// PC 0x0051BF00
void CGuiManager::PlayGuiSound(char nSound)
{
    if (nSound >= 0 && nSound < m_nGuiSounds)
    {
        g_pExoSound->Play2DOneShotCue(m_psGuiSounds[nSound], -1);
    }
}
