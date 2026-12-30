///////////////////////////////////////////////////////////////////////////////
//  cguidynamic.cpp
//
//  A panel without a class of its own: every control of the layout is made as
//  the layout describes it.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "resgff.h"
#include "cguidynamic.h"

CGuiDynamic::CGuiDynamic(CGuiManager* pManager, const CResRef& cLayout)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout(cLayout);
    CResGFF* pLayout = m_pLayout;
    CExoString sTag;
    CResStruct cControl;
    BOOL bSuccess;
    int nNumControls = pLayout->GetListCount(&m_lLayoutControls);
    for (int nControl = 0; nControl < nNumControls; nControl++)
    {
        pLayout->GetListElement(&cControl, &m_lLayoutControls, nControl);
        unsigned long nType = pLayout->ReadFieldDWORD(&cControl, "CONTROLTYPE", bSuccess, 0);
        sTag = pLayout->ReadFieldCExoString(&cControl, "TAG", bSuccess, "");
        CGuiControl* pControl = NULL;
        switch (nType)
        {
        case CONTROL_LABEL:
            pControl = new CGuiLabel();
            break;
        case CONTROL_LABEL_HILIGHT:
            pControl = new CGuiLabelHilight();
            break;
        case CONTROL_BUTTON:
            pControl = new CGuiButton();
            break;
        case CONTROL_BUTTON_TOGGLE:
            pControl = new CGuiButtonToggle();
            break;
        case CONTROL_SLIDER:
            pControl = new CGuiSlider();
            break;
        case CONTROL_SCROLLBAR:
            pControl = new CGuiScrollBar();
            break;
        case CONTROL_PROGRESSBAR:
            pControl = new CGuiProgressBar();
            break;
        case CONTROL_LISTBOX:
            pControl = new CGuiListBox();
            break;
        }
        if (pControl != NULL)
        {
            InitControl(*pControl, sTag, TRUE);
        }
    }
    StopLoadFromLayout();
}

CGuiDynamic::~CGuiDynamic()
{
    int nNumControls = m_lControls.num;
    for (int nControl = 0; nControl < nNumControls; nControl++)
    {
        if (m_lControls[nControl] != NULL)
        {
            delete m_lControls[nControl];
        }
    }
    m_lControls.SetSize(0);
}
