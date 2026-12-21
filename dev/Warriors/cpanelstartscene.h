///////////////////////////////////////////////////////////////////////////////
//  cpanelstartscene.h
//
//  The room behind the first menus.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CPANELSTARTSCENE_H_
#define _CPANELSTARTSCENE_H_

#include "cgui.h"
#include "cguicontrol.h"

class CPanelStartScene : public CGuiPanel
{
public:
    CPanelStartScene(CManagerWarriors* pManager);

    void LoadRoom();

    CGui3DSceneView m_cSceneView;           // +212
    int m_nReserved368;                     // +368, not named yet
};

#endif
