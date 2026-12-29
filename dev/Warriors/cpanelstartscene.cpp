///////////////////////////////////////////////////////////////////////////////
//  cpanelstartscene.cpp
//
//  The room behind the first menus.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cpanelstartscene.h"
#include "croom.h"
#include "cguimanager.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurscene.h"

// PC 0x00583070
CPanelStartScene::CPanelStartScene(CManagerWarriors* pManager)
    : CGuiPanel(pManager), m_nReserved368(0)
{
    StartLoadFromLayout("startscene");
    InitControl(m_cSceneView, "LabelScene", TRUE);
    m_cSceneView.SetExtent(CGuiExtent(0, 0, GUI_SCREEN_WIDTH, GUI_SCREEN_HEIGHT));
    StopLoadFromLayout();
    LoadRoom();
}

// PC 0x00582F40
void CPanelStartScene::LoadRoom()
{
    CExoString sRoom("aui1");
    CGuiScene* pScene = m_cSceneView.GetScene();
    if (pScene->LoadLayout(sRoom))
    {
        for (int nRoom = 0; nRoom < pScene->m_nRooms; nRoom++)
        {
            CRoom* pRoom = pScene->GetRooms();
            if (pRoom)
            {
                pRoom += nRoom;
            }
            if (pScene->ActivateCameraParms(pRoom))
            {
                return;
            }
        }
        Vector vCameraPosition(-28.169f, -29.261f, -15.276f);
        pScene->PointCameraAtPosition(Vector(-10.607f, -16.225f, -16.301f), 0.0f, &vCameraPosition);
        CAurCamera* pCamera = pScene->m_pCamera;
        CAurScene* pAurScene = pScene->m_pScene;
        pAurScene->SetSceneFocus(pCamera->GetPosition());
    }
}
