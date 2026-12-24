#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "guiingame.h"
#include "swguiingametutorialbox.h"

// PC 0x0073CF30 GOG 0x0073CD00 Xbox 0x00107930
void CSWGuiExamine::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            g_pAppManager->m_pClientExoApp->GetInGameGui()
                ->HideExamineBox();
            return;
        }
    }
    return CSWGuiMessageBox::HandleInputEvent(nEvent, nState);
}

// PC 0x0073CF90 GOG 0x0073CC90 Xbox 0x00107990
CSWGuiExamine::CSWGuiExamine(CSWGuiManager* pManager)
    : CSWGuiMessageBox(pManager)
{
#ifdef _XBOX
    m_lblOk.m_cText.m_cParams.SetStrRef(STRREF_ACCEPT_BUTTON);
#else
    m_btnOk.m_cText.m_cParams.SetStrRef(STRREF_ACCEPT_BUTTON);
#endif
    SetAllowCancel(FALSE);
    m_nReturnInputMode = 0;
}
