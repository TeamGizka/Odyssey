#include "appmanager.h"
#include "clientexoapp.h"
#include "nwscript.h"
#include "nwvmachinecommands.h"
#include "swminigame.h"

#include "swminigame.h"
#include "nwcanimbase.h"
#include "serverexoapp.h"
#include "nwsobject.h"
#include "nwscreaturestats.h"
// PC 0x006176B0 GOG 0x00617760 Xbox 0x000A5910
BOOL CSWTrackFollower::GetIsInvulnerable()
{
    return m_fInvincibilityRemaining > 0.0f;
}
// PC 0x006176D0 GOG 0x00617780 Xbox 0x00130650
void CSWMGGunBank::SetBulletModel(const CResRef& sBank)
{
    m_resBulletModel = sBank;
}

// PC 0x006176F0 GOG 0x00617640 Xbox 0x00282E70
int CSWVirtualMachineCommands::ExecuteCommandAurPostString(int nCommand,
                                                           int nArgs)
{
    int nX;
    int nY;
    float fLife;
    CExoString sString;

    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nX))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nY))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fLife))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    return 0;
}
// PC 0x006177C0 GOG 0x006177A0 Xbox 0x00282EF0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastEvent(int nCommand,
                                                               int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;

    pApp = g_pAppManager->GetClientExoApp();
    pObject = (CSWMiniGameObject*)pApp->GetMGOArray()->GetMiniGameObject(
        m_oidObject, SWMG_OBJECT_ANY);

    CExoString sEvent;
    if (pObject != NULL)
    {
        sEvent = pObject->m_sName;
    }
    if (!g_pVirtualMachine->StackPushString(sEvent.CStr()))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x006178A0 GOG 0x00617970 Xbox 0x00283030
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetObjectByName(int nCommand,
                                                                  int nArgs)
{
    CExoString sName;
    OBJECT_ID nObjectId;
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;

    nObjectId = 0xFF;
    if (!g_pVirtualMachine->StackPopString(&sName))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pObject =
        pApp->GetMGOArray()->GetMiniGameObjectByName(sName);
    if (pObject != NULL)
    {
        nObjectId = pObject->m_nObjectId;
    }
    if (!g_pVirtualMachine->StackPushObject(nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00617980 GOG 0x00617A50 Xbox 0x002830C0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_PlayAnimation(int nCommand,
                                                                int nArgs)
{
    int nFlags = 0;
    OBJECT_ID nObjectId;
    BOOL bLooping;
    BOOL bOverlay;
    BOOL bQueue;
    CExoString sAnimation;
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sAnimation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bLooping))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bQueue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bOverlay))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pObject = (CSWMiniGameObject*)pApp->GetMGOArray()->GetMiniGameObject(
        nObjectId, SWMG_OBJECT_ANY);
    if (pObject != NULL)
    {
        if (!bLooping)
        {
            nFlags |= 1;
        }
        if (bOverlay)
        {
            nFlags |= 8;
        }
        if (bQueue)
        {
            nFlags |= 0x20;
        }
        if (sAnimation == "")
        {
            pObject->PlayAnimation(NULL, 0.0f, 2);
        }
        else
        {
            pObject->PlayAnimation(sAnimation.CStr(), 1.0f, nFlags);
        }
    }
    return 0;
}
// PC 0x00617AE0 GOG 0x00617BB0 Xbox 0x002831F0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastBulletInfo(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;
    CSWTrackFollower* pFollower;
    int nValue;

    pApp = g_pAppManager->GetClientExoApp();
    nValue = -1;
    pObject = (CSWMiniGameObject*)pApp->GetMGOArray()->GetMiniGameObject(
        m_oidObject, SWMG_OBJECT_ANY);
    if (pObject != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_GET_LAST_BULLET_HIT_DAMAGE:
            nValue = pObject->m_bullet.m_nDamage;
            break;
        case COMMAND_SWMG_GET_LAST_BULLET_HIT_TARGET:
            nValue = pObject->m_bullet.m_nTargetType;
            break;
        case COMMAND_SWMG_GET_LAST_BULLET_FIRED_DAMAGE:
            if (pObject->AsFollower() != NULL)
            {
                pFollower = pObject->AsFollower();
                nValue = pFollower->m_lastBulletFired.m_nDamage;
            }
            break;
        case COMMAND_SWMG_GET_LAST_BULLET_FIRED_TARGET:
            if (pObject->AsFollower() != NULL)
            {
                pFollower = pObject->AsFollower();
                nValue = pFollower->m_lastBulletFired.m_nTargetType;
            }
            break;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nValue) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00617BA0 GOG 0x00617C70 Xbox 0x002832B0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastBulletShooter(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;
    CSWMiniGameObject* pShooter;
    OBJECT_ID nObjectId;

    pApp = g_pAppManager->GetClientExoApp();
    nObjectId = 0xFF;
    pObject = (CSWMiniGameObject*)pApp->GetMGOArray()->GetMiniGameObject(
        m_oidObject, SWMG_OBJECT_ANY);
    if (pObject != NULL)
    {
        pShooter = (CSWMiniGameObject*)pObject->GetLastBulletHitShooter();
        if (pShooter != NULL)
        {
            nObjectId = pShooter->m_nObjectId;
        }
    }
    return g_pVirtualMachine->StackPushObject(nObjectId) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00617C00 GOG 0x00617CD0 Xbox 0x00283310
int CSWVirtualMachineCommands::ExecuteCommandSWMG_AdjustFollowerHitPoints(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    int nHitPoints;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nHitPoints))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_ADJUST_FOLLOWER_HIT_POINTS:
            pFollower->AdjustHitPoints(nHitPoints);
            break;
        case COMMAND_SWMG_SET_FOLLOWER_HIT_POINTS:
            pFollower->SetHitPoints(nHitPoints);
            break;
        }
    }
    return 0;
}
// PC 0x00617C90 GOG 0x00617D60 Xbox 0x002833A0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_DefaultImplementations(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;

    pApp = g_pAppManager->GetClientExoApp();
    pObject = (CSWMiniGameObject*)pApp->GetMGOArray()->GetMiniGameObject(
        m_oidObject, SWMG_OBJECT_ANY);
    if (pObject == NULL)
    {
        return 0;
    }
    switch (nCommand)
    {
    case COMMAND_SWMG_ON_BULLET_HIT:
        pObject->OnHitBullet(TRUE);
        break;
    case COMMAND_SWMG_ON_OBSTACLE_HIT:
        if (pObject->AsFollower() != NULL)
        {
            (pObject->AsFollower())->OnHitObstacle(TRUE);
        }
        break;
    case COMMAND_SWMG_ON_DEATH:
        if (pObject->AsFollower() != NULL)
        {
            (pObject->AsFollower())->OnDeath(TRUE);
        }
        break;
    case COMMAND_SWMG_ON_DAMAGE:
        if (pObject->AsFollower() != NULL)
        {
            (pObject->AsFollower())->OnDamage(TRUE);
        }
        break;
    }
    return 0;
}
// PC 0x00617D70 GOG 0x00617E40 Xbox 0x00283480
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastObjectHit(int nCommand,
                                                                   int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;
    CSWMiniGameObject* pHit;
    CSWTrackFollower* pFollower;
    OBJECT_ID nObjectId;

    pApp = g_pAppManager->GetClientExoApp();
    pObject = (CSWMiniGameObject*)pApp->GetMGOArray()->GetMiniGameObject(
        m_oidObject, SWMG_OBJECT_ANY);
    nObjectId = 0xFF;
    if (pObject != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_GET_LAST_FOLLOWER_HIT:
            pHit = (CSWMiniGameObject*)pObject->GetLastFollowerHit();
            if (pHit != NULL)
            {
                nObjectId = pHit->m_nObjectId;
            }
            break;
        case COMMAND_SWMG_GET_LAST_OBSTACLE_HIT:
            pFollower = pObject->AsFollower();
            if (pFollower != NULL)
            {
                pHit = (CSWMiniGameObject*)pFollower->GetLastObstacleHit();
                if (pHit != NULL)
                {
                    nObjectId = pHit->m_nObjectId;
                }
            }
            break;
        }
    }
    return g_pVirtualMachine->StackPushObject(nObjectId) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00617DF0 GOG 0x00617EC0 Xbox 0x00283500
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetObjectName(int nCommand,
                                                                int nArgs)
{
    CExoString sName;
    OBJECT_ID nObjectId;
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pObject = (CSWMiniGameObject*)pApp->GetMGOArray()->GetMiniGameObject(
        nObjectId, SWMG_OBJECT_ANY);
    if (pObject != NULL)
    {
        sName = pObject->GetName();
    }
    if (!g_pVirtualMachine->StackPushString(sName))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00617EF0 GOG 0x00617FC0 Xbox 0x002835B0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_IsSomething(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID nObjectId;
    BOOL bResult;
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;
    CSWTrackFollower* pFollower;

    bResult = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pObject = (CSWMiniGameObject*)pApp->GetMGOArray()->GetMiniGameObject(
        nObjectId, SWMG_OBJECT_ANY);
    if (pObject != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_IS_FOLLOWER:
            if (pObject->AsFollower() != NULL)
            {
                bResult = TRUE;
            }
            break;
        case COMMAND_SWMG_IS_PLAYER:
            if (pObject->AsPlayer() != NULL)
            {
                bResult = TRUE;
            }
            break;
        case COMMAND_SWMG_IS_ENEMY:
            if (pObject->AsEnemy() != NULL)
            {
                bResult = TRUE;
            }
            break;
        case COMMAND_SWMG_IS_OBSTACLE:
            if (pObject->AsObstacle() != NULL)
            {
                bResult = TRUE;
            }
        case COMMAND_SWMG_IS_TRIGGER:
            if (pObject->AsEnemy() != NULL)
            {
                CSWMiniEnemy* pEnemy = pObject->AsEnemy();
                if (pEnemy->m_bTrigger != 0)
                {
                    bResult = TRUE;
                }
            }
            break;
        }
    }
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00617FD0 GOG 0x006180A0 Xbox 0x00283690
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastHPChange(int nCommand,
                                                                  int nArgs)
{
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;
    int nChange;

    pApp = g_pAppManager->GetClientExoApp();
    nChange = 0;
    pFollower = (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(
        m_oidObject, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        nChange = pFollower->m_nDamage;
    }
    return g_pVirtualMachine->StackPushInteger(nChange) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00618020 GOG 0x006180F0 Xbox 0x002836E0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_RemoveAnimation(int nCommand,
                                                                  int nArgs)
{
    CExoString sAnimation;
    OBJECT_ID nObjectId;
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sAnimation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pObject = (CSWMiniGameObject*)pApp->GetMGOArray()->GetMiniGameObject(
        nObjectId, SWMG_OBJECT_ANY);
    if (pObject != NULL)
    {
        pObject->PlayAnimation(sAnimation.CStr(), 1.0f, 128);
    }
    return 0;
}
// PC 0x00618100 GOG 0x006181D0 Xbox 0x00283780
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetCameraClipping(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGame* pMiniGame;
    float fClip;

    fClip = 0.0f;
    pApp = g_pAppManager->GetClientExoApp();
    pMiniGame = pApp->GetMiniGame();
    if (pMiniGame != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_GET_CAMERA_NEAR_CLIP:
            pMiniGame->GetClipDist(&fClip, NULL);
            break;
        case COMMAND_SWMG_GET_CAMERA_FAR_CLIP:
            pMiniGame->GetClipDist(NULL, &fClip);
            break;
        }
    }
    return g_pVirtualMachine->StackPushFloat(fClip) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00618170 GOG 0x00618240 Xbox 0x002837E0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetCameraClipping(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGame* pMiniGame;
    float fNear;
    float fFar;

    pApp = g_pAppManager->GetClientExoApp();
    pMiniGame = pApp->GetMiniGame();
    if (!g_pVirtualMachine->StackPopFloat(&fNear))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fFar))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (pMiniGame != NULL)
    {
        pMiniGame->SetClipDist(fNear, fFar);
    }
    return 0;
}
// PC 0x006181E0 GOG 0x006182B0 Xbox 0x00283850
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayer(int nCommand,
                                                            int nArgs)
{
    CSWMiniGame* pMiniGame;
    OBJECT_ID oidPlayer;
    CSWMiniPlayer* pPlayer;

    pMiniGame = g_pAppManager->GetClientExoApp()->GetMiniGame();
    oidPlayer = 0xFF;
    if (pMiniGame != NULL)
    {
        pPlayer = pMiniGame->m_pPlayer;
        if (pPlayer != NULL)
        {
            oidPlayer = pPlayer->m_nObjectId;
        }
    }
    return g_pVirtualMachine->StackPushObject(oidPlayer) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00618220 GOG 0x00618340 Xbox 0x002838E0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetMiniGameObjects(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGame* pMiniGame;
    CSWMiniGameObject* pObject;
    OBJECT_ID nObjectId;
    int nEntry;

    pApp = g_pAppManager->GetClientExoApp();
    pMiniGame = pApp->GetMiniGame();
    nObjectId = 0xFF;
    if (!g_pVirtualMachine->StackPopInteger(&nEntry))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (pMiniGame != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_GET_ENEMY:
            pObject = (CSWMiniGameObject*)pMiniGame->GetEnemy(nEntry);
            break;
        case COMMAND_SWMG_GET_OBSTACLE:
            pObject = pMiniGame->GetObstacle(nEntry);
            break;
        }
        if (pObject != NULL)
        {
            nObjectId = pObject->m_nObjectId;
        }
    }
    return g_pVirtualMachine->StackPushObject(nObjectId) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x006182C0 GOG 0x006184D0 Xbox 0x00283A70
int CSWVirtualMachineCommands::ExecuteCommandSWMG_StartInvulnerability(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        pFollower->m_fInvincibilityRemaining = pFollower->m_fInvincePeriod;
    }
    return 0;
}
// PC 0x00618310 GOG 0x00618520 Xbox 0x00283AC0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetFollowerFloatInfo(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    float fValue;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;

    fValue = 0.0f;
    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_GET_SPHERE_RADIUS:
            fValue = pFollower->m_fSphereRadius;
            break;
        case COMMAND_SWMG_GET_PLAYER_INVINCIBILITY:
            fValue = pFollower->m_fInvincePeriod;
            break;
        }
    }
    return g_pVirtualMachine->StackPushFloat(fValue) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00619870 GOG 0x006185C0 Xbox 0x00283B60
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetFollowerPosition(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    Vector vPosition(0.0f, 0.0f, 0.0f);

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CSWTrackFollower* pFollower =
        (CSWTrackFollower*)g_pAppManager->GetClientExoApp()->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        vPosition = pFollower->GetPosition();
    }
    else
    {
        CSWMGObstacle* pObstacle =
            (CSWMGObstacle*)g_pAppManager->GetClientExoApp()->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_OBSTACLE);
        if (pObstacle != NULL)
        {
            vPosition = ((CAurObject*)pObstacle->m_pModel)->GetPosition();
        }
    }
    return g_pVirtualMachine->StackPushVector(vPosition) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x006183B0 GOG 0x006186B0 Xbox 0x00283C40
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetFollowerIntInfo(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    int nValue;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_SET_MAX_HIT_POINTS:
            pFollower->SetMaxHitPoints(nValue);
            break;
        case COMMAND_SWMG_SET_NUM_LOOPS:
            pFollower->SetLooping(nValue);
            break;
        }
    }
    return 0;
}
// PC 0x00618440 GOG 0x00618740 Xbox 0x00283CD0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetFollowerFloatInfo(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    float fValue;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_SET_SPHERE_RADIUS:
            pFollower->SetSphereRadius(fValue);
            break;
        case COMMAND_SWMG_SET_PLAYER_INVINCIBILITY:
            pFollower->SetInvincibility(fValue);
            break;
        }
    }
    return 0;
}
// PC 0x006184D0 GOG 0x006187D0 Xbox 0x00283D60
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetGunBankStringInfo(
    int nCommand, int nArgs)
{
    CExoString sModel;
    OBJECT_ID nObjectId;
    int nGunBank;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;
    CSWMGTargettingGunBank* pGunBank;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nGunBank))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        pGunBank = pFollower->GetGunBank(nGunBank);
        if (pGunBank != NULL)
        {
            switch (nCommand)
            {
            case COMMAND_SWMG_GET_GUN_BANK_BULLET_MODEL:
                pGunBank->m_resBulletModel.CopyToString(sModel);
                break;
            case COMMAND_SWMG_GET_GUN_BANK_GUN_MODEL:
                pGunBank->m_resGunModel.CopyToString(sModel);
                break;
            }
        }
    }
    if (!g_pVirtualMachine->StackPushString(sModel))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00618600 GOG 0x00618900 Xbox 0x00283E40
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetGunBankIntInfo(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    int nGunBank;
    int nValue;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;
    CSWMGTargettingGunBank* pGunBank;

    nValue = 0;
    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopInteger(&nGunBank))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pApp = g_pAppManager->GetClientExoApp();
        pFollower = (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(
            nObjectId, SWMG_OBJECT_FOLLOWER);
        if (pFollower != NULL)
        {
            pGunBank = pFollower->GetGunBank(nGunBank);
            if (pGunBank != NULL)
            {
                switch (nCommand)
                {
                case COMMAND_SWMG_GET_GUN_BANK_DAMAGE:
                    nValue = pGunBank->m_bullet.m_nDamage;
                    break;
                case COMMAND_SWMG_GET_GUN_BANK_TARGET:
                    nValue = pGunBank->m_bullet.m_nTargetType;
                    break;
                case COMMAND_SWMG_IS_GUN_BANK_TARGETTING:
                    nValue = pGunBank->IsTargetting();
                    break;
                }
            }
        }
        return g_pVirtualMachine->StackPushInteger(nValue) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x006186C0 GOG 0x006189C0 Xbox 0x00283F00
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetGunBankFloatInfo(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    int nGunBank;
    float fValue;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;
    CSWMGTargettingGunBank* pGunBank;

    fValue = 0.0f;
    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopInteger(&nGunBank))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pApp = g_pAppManager->GetClientExoApp();
        pFollower = (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(
            nObjectId, SWMG_OBJECT_FOLLOWER);
        if (pFollower != NULL)
        {
            pGunBank = pFollower->GetGunBank(nGunBank);
            if (pGunBank != NULL)
            {
                switch (nCommand)
                {
                case COMMAND_SWMG_GET_GUN_BANK_TIME_BETWEEN_SHOTS:
                    fValue = pGunBank->m_bullet.m_fRateOfFire;
                    break;
                case COMMAND_SWMG_GET_GUN_BANK_LIFESPAN:
                    fValue = pGunBank->m_bullet.m_fLifeSpan;
                    break;
                case COMMAND_SWMG_GET_GUN_BANK_SPEED:
                    fValue = pGunBank->m_bullet.m_fSpeed;
                    break;
                }
            }
        }
        return g_pVirtualMachine->StackPushFloat(fValue) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x00618780 GOG 0x00618A80 Xbox 0x00283FC0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetTargettingGunBankFloatInfo(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    int nGunBank;
    float fValue;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;
    CSWMGTargettingGunBank* pGunBank;

    fValue = 0.0f;
    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopInteger(&nGunBank))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pApp = g_pAppManager->GetClientExoApp();
        pFollower = (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(
            nObjectId, SWMG_OBJECT_FOLLOWER);
        if (pFollower != NULL)
        {
            pGunBank = pFollower->GetGunBank(nGunBank);
            if (pGunBank != NULL && pGunBank->IsTargetting())
            {
                switch (nCommand)
                {
                case COMMAND_SWMG_SET_GUN_BANK_HORIZONTAL_SPREAD:
                    fValue = pGunBank->m_params.m_fHorizontalSpread;
                    break;
                case COMMAND_SWMG_SET_GUN_BANK_VERTICAL_SPREAD:
                    fValue = pGunBank->m_params.m_fVerticalSpread;
                    break;
                case COMMAND_SWMG_SET_GUN_BANK_SENSING_RADIUS:
                    fValue = pGunBank->m_params.m_fSensingRadius;
                    break;
                case COMMAND_SWMG_SET_GUN_BANK_INACCURACY:
                    fValue = pGunBank->m_params.m_fInaccuracy;
                    break;
                }
            }
        }
        return g_pVirtualMachine->StackPushFloat(fValue) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x00618870 GOG 0x00618B70 Xbox 0x002840B0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetGunBankStringInfo(
    int nCommand, int nArgs)
{
    CExoString sModel;
    OBJECT_ID nObjectId;
    int nGunBank;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;
    CSWMGTargettingGunBank* pGunBank;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nGunBank))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sModel))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pFollower = (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(
        nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        pGunBank = pFollower->GetGunBank(nGunBank);
        if (pGunBank != NULL)
        {
            switch (nCommand)
            {
            case COMMAND_SWMG_SET_GUN_BANK_BULLET_MODEL:
            {
                CResRef resBank(sModel);
                pGunBank->SetBulletModel(resBank);
                break;
            }
            case COMMAND_SWMG_SET_GUN_BANK_GUN_MODEL:
                CResRef resGun(sModel);
                pGunBank->SetGunModel(resGun);
                break;
            }
        }
    }
    return 0;
}
// PC 0x006189A0 GOG 0x00618CA0 Xbox 0x002841B0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetGunBankIntInfo(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    int nGunBank;
    int nValue;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;
    CSWMGTargettingGunBank* pGunBank;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nGunBank))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        pGunBank = pFollower->GetGunBank(nGunBank);
        if (pGunBank != NULL)
        {
            switch (nCommand)
            {
            case COMMAND_SWMG_SET_GUN_BANK_DAMAGE:
                pGunBank->m_bullet.m_nDamage = nValue;
                break;
            case COMMAND_SWMG_SET_GUN_BANK_TARGET:
                pGunBank->SetBulletTargetType(nValue);
                break;
            }
        }
    }
    return 0;
}
// PC 0x00618A50 GOG 0x00618D50 Xbox 0x00284260
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetGunBankFloatInfo(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    int nGunBank;
    float fValue;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;
    CSWMGTargettingGunBank* pGunBank;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nGunBank))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        pGunBank = pFollower->GetGunBank(nGunBank);
        if (pGunBank != NULL)
        {
            switch (nCommand)
            {
            case COMMAND_SWMG_SET_GUN_BANK_TIME_BETWEEN_SHOTS:
                pGunBank->SetRateOfFire(fValue);
                break;
            case COMMAND_SWMG_SET_GUN_BANK_LIFESPAN:
                pGunBank->SetBulletLifeSpan(fValue);
                break;
            case COMMAND_SWMG_SET_GUN_BANK_SPEED:
                pGunBank->SetBulletSpeed(fValue);
                break;
            }
        }
    }
    return 0;
}
// PC 0x00618B20 GOG 0x00618E20 Xbox 0x00284330
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetTargettingGunBankFloatInfo(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    int nGunBank;
    float fValue;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;
    CSWMGTargettingGunBank* pGunBank;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nGunBank))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower == NULL)
    {
        return 0;
    }
    pGunBank = pFollower->GetGunBank(nGunBank);
    if (pGunBank == NULL || !pGunBank->IsTargetting())
    {
        return 0;
    }
    switch (nCommand)
    {
    case COMMAND_SWMG_SET_GUN_BANK_HORIZONTAL_SPREAD:
        pGunBank->SetHorizontalSpread(fValue);
        break;
    case COMMAND_SWMG_SET_GUN_BANK_VERTICAL_SPREAD:
        pGunBank->SetVerticalSpread(fValue);
        break;
    case COMMAND_SWMG_SET_GUN_BANK_SENSING_RADIUS:
        pGunBank->SetSensingRadius(fValue);
        break;
    case COMMAND_SWMG_SET_GUN_BANK_INACCURACY:
        pGunBank->SetInaccuracy(fValue);
        break;
    }
    return 0;
}
// PC 0x00618C30 GOG 0x00618F30 Xbox 0x00284440
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastBulletHitPart(
    int nCommand, int nArgs)
{
    CExoString sPart;
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;

    pApp = g_pAppManager->GetClientExoApp();
    pObject = (CSWMiniGameObject*)pApp->GetMGOArray()->GetMiniGameObject(
        m_oidObject, SWMG_OBJECT_ANY);
    if (pObject != NULL)
    {
        sPart = pObject->m_sLastBulletHitPart;
    }
    if (!g_pVirtualMachine->StackPushString(sPart))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00618CE0 GOG 0x00618FE0 Xbox 0x002844B0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerFloatInfo(
    int nCommand, int nArgs)
{
    float fValue;
    CSWMiniPlayer* pPlayer;

    fValue = 0.0f;
    pPlayer = g_pAppManager->GetClientExoApp()->GetMiniGame()->m_pPlayer;
    if (pPlayer != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_GET_PLAYER_SPEED:
            fValue = pPlayer->m_fTrackSpeed;
            break;
        case COMMAND_SWMG_GET_PLAYER_MIN_SPEED:
            fValue = pPlayer->m_fMinimumSpeed;
            break;
        case COMMAND_SWMG_GET_PLAYER_ACCELERATION_PER_SECOND:
            fValue = pPlayer->m_fAPS;
            break;
        case COMMAND_SWMG_GET_PLAYER_MAX_SPEED:
            fValue = pPlayer->m_fMaximumSpeed;
            break;
        }
    }
    return g_pVirtualMachine->StackPushFloat(fValue) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00618DA0 GOG 0x006190A0 Xbox 0x00284570
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerVectorInfo(
    int nCommand, int nArgs)
{
    Vector vValue;
    CSWMiniPlayer* pPlayer;

    pPlayer = g_pAppManager->GetClientExoApp()->GetMiniGame()->m_pPlayer;
    if (pPlayer != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_GET_PLAYER_OFFSET:
            vValue = pPlayer->m_vOffset;
            break;
        case COMMAND_SWMG_GET_PLAYER_TUNNEL_POS:
            vValue = pPlayer->m_vTunnelPos;
            break;
        case COMMAND_SWMG_GET_PLAYER_TUNNEL_NEG:
            vValue = pPlayer->m_vTunnelNeg;
            break;
        case COMMAND_SWMG_GET_PLAYER_ORIGIN:
            vValue = pPlayer->m_vOrigin;
            break;
        case COMMAND_SWMG_GET_PLAYER_TUNNEL_INFINITE:
            vValue = pPlayer->m_vTunnelInfinite;
            break;
        }
    }
    return g_pVirtualMachine->StackPushVector(vValue) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00618EF0 GOG 0x006191F0 Xbox 0x002846B0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetPlayerFloatInfo(
    int nCommand, int nArgs)
{
    float fValue;
    CClientExoApp* pApp;
    CSWMiniPlayer* pPlayer;

    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pPlayer = pApp->GetMiniGame()->m_pPlayer;
    if (pPlayer != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_SET_PLAYER_SPEED:
            pPlayer->SetSpeed(fValue);
            break;
        case COMMAND_SWMG_SET_PLAYER_MIN_SPEED:
            pPlayer->SetMinSpeed(fValue);
            break;
        case COMMAND_SWMG_SET_PLAYER_ACCELERATION_PER_SECOND:
            pPlayer->SetAPS(fValue);
            break;
        case COMMAND_SWMG_SET_PLAYER_MAX_SPEED:
            pPlayer->SetMaxSpeed(fValue);
            break;
        }
    }
    return 0;
}
// PC 0x00618FB0 GOG 0x006192B0 Xbox 0x00284770
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetPlayerVectorInfo(
    int nCommand, int nArgs)
{
    Vector vValue;
    CSWMiniPlayer* pPlayer;

    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pPlayer = g_pAppManager->GetClientExoApp()->GetMiniGame()->m_pPlayer;
    if (pPlayer != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_SET_PLAYER_OFFSET:
            pPlayer->SetOffset(vValue);
            break;
        case COMMAND_SWMG_SET_PLAYER_TUNNEL_POS:
            pPlayer->m_vTunnelPos = vValue;
            break;
        case COMMAND_SWMG_SET_PLAYER_TUNNEL_NEG:
            pPlayer->m_vTunnelNeg = vValue;
            break;
        case COMMAND_SWMG_SET_PLAYER_ORIGIN:
            pPlayer->SetOrigin(vValue);
        case COMMAND_SWMG_SET_PLAYER_TUNNEL_INFINITE:
            pPlayer->m_vTunnelInfinite = vValue;
            break;
        }
    }
    return 0;
}
// PC 0x00619120 GOG 0x00619420 Xbox 0x002848C0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetSoundProperty(int nCommand,
                                                                   int nArgs)
{
    OBJECT_ID nObjectId;
    int nSound;
    int nValue;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;

    nValue = 0;
    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopInteger(&nSound))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pApp = g_pAppManager->GetClientExoApp();
        pFollower = (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(
            nObjectId, SWMG_OBJECT_FOLLOWER);
        if (pFollower != NULL)
        {
            switch (nCommand)
            {
            case COMMAND_SWMG_GET_SOUND_FREQUENCY:
                nValue = pFollower->GetSoundVolume(nSound);
                break;
            case COMMAND_SWMG_GET_SOUND_FREQUENCY_IS_RANDOM:
                nValue = pFollower->GetSoundFrequencyIsRandom(nSound);
                break;
            case COMMAND_SWMG_GET_SOUND_VOLUME:
                nValue = pFollower->GetSoundFrequency(nSound);
                break;
            }
        }
        return g_pVirtualMachine->StackPushInteger(nValue) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x006191E0 GOG 0x006194E0 Xbox 0x00284980
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetSoundProperty(int nCommand,
                                                                   int nArgs)
{
    OBJECT_ID nObjectId;
    int nSound;
    int nValue;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nSound))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_SET_SOUND_FREQUENCY:
            pFollower->SetSoundFrequency(nSound, nValue);
            break;
        case COMMAND_SWMG_SET_SOUND_FREQUENCY_IS_RANDOM:
            pFollower->SetSoundFrequencyIsRandom(nSound, nValue);
            break;
        case COMMAND_SWMG_SET_SOUND_VOLUME:
            pFollower->SetSoundVolume(nSound, nValue);
            break;
        }
    }
    return 0;
}
// PC 0x006192B0 GOG 0x006195B0 Xbox 0x00284A50
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetLateralAccelPerSec(
    int nCommand, int nArgs)
{
    float fValue;
    float fAccel;
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(pServerExoApp->GetPlayerCreatureId());
    int nDexMod = pCreature->GetStats()->GetDEXMod();

    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    fValue = (nDexMod * 0.3f + 1.0f) * fValue;
    fAccel = fValue;
    g_pAppManager->GetClientExoApp()->GetMiniGame()->m_fLateralAccel = fAccel;
    return 0;
}
// PC 0x00619340 GOG 0x00619640 Xbox 0x00284AF0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLateralAccelPerSec(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    float fAccel;

    pApp = g_pAppManager->GetClientExoApp();
    fAccel = pApp->GetMiniGame()->m_fLateralAccel;
    return g_pVirtualMachine->StackPushFloat(fAccel) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00619380 GOG 0x00619680 Xbox 0x00284B30
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetSwoopUpgrade(int nCommand, int nArgs)
{
    int nSlot;
    int nUpgrade = 0;

    if (g_pVirtualMachine->StackPopInteger(&nSlot))
    {
        int nIndex = nSlot;
        nUpgrade = g_pAppManager->GetClientExoApp()->GetMiniGame()->m_anSwoopUpgrades[nIndex];
    }
    return g_pVirtualMachine->StackPushInteger(nUpgrade) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x006193D0 GOG 0x006196D0 Xbox 0x00284B80
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetTrackPosition(int nCommand, int nArgs)
{
    OBJECT_ID oidFollower;
    Vector vPosition(0.0f, 0.0f, 0.0f);

    if (g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        CSWMiniGameObject* pObject = (CSWMiniGameObject*)g_pAppManager->GetClientExoApp()->GetMGOArray()->GetMiniGameObject(oidFollower, SWMG_OBJECT_ANY);
        CSWTrackFollower* pFollower = pObject->AsFollower();
        vPosition = pFollower->m_pTrack->GetPosition();
    }
    return g_pVirtualMachine->StackPushVector(vPosition) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00619480 GOG 0x00619780 Xbox 0x00284C20
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetFollowerPosition(int nCommand, int nArgs)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);

    if (g_pVirtualMachine->StackPopVector(&vPosition))
    {
        g_pAppManager->GetClientExoApp()->GetMiniGame()->SetCurPos(vPosition);
    }
    return 0;
}
// PC 0x006194F0 GOG 0x006197F0 Xbox 0x00284C80
int CSWVirtualMachineCommands::ExecuteCommandSWMG_DestroyMiniGameObject(int nCommand, int nArgs)
{
    OBJECT_ID oidObject;

    if (g_pVirtualMachine->StackPopObject(&oidObject))
    {
        CSWMiniGameObject* pObject = (CSWMiniGameObject*)g_pAppManager->GetClientExoApp()->GetMGOArray()->GetMiniGameObject(oidObject, SWMG_OBJECT_ANY);
        CSWMGObstacle* pObstacle = pObject->AsObstacle();
        if (pObstacle != NULL)
        {
            g_pAppManager->GetClientExoApp()->GetMiniGame()->RemoveObstacle(pObstacle);
        }
    }
    return 0;
}
// PC 0x00619550 GOG 0x00619850 Xbox 0x00284CE0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetJumpSpeed(int nCommand, int nArgs)
{
    float fSpeed;

    if (g_pVirtualMachine->StackPopFloat(&fSpeed))
    {
        g_pAppManager->GetClientExoApp()->GetMiniGame()->m_fJumpSpeed = fSpeed;
    }
    return 0;
}
// PC 0x00619590 GOG 0x00619890 Xbox 0x00284D20
int CSWVirtualMachineCommands::ExecuteCommandSWMG_PlayerApplyForce(int nCommand, int nArgs)
{
    Vector vForce(0.0f, 0.0f, 0.0f);

    if (g_pVirtualMachine->StackPopVector(&vForce))
    {
        CSWMiniGame* pMiniGame = g_pAppManager->GetClientExoApp()->GetMiniGame();
        pMiniGame->m_fJumpSpeed = vForce.m_fZ;
        CSWMGPhysicsState cCurrent = pMiniGame->m_CurrentState;
        CSWMGPhysicsState cNext = pMiniGame->m_NextState;
        cCurrent.m_vValue.m_fX = vForce.m_fX;
        cNext.m_vValue.m_fX = vForce.m_fX;
        pMiniGame->m_NextState = cNext;
        pMiniGame->m_CurrentState = cCurrent;
        pMiniGame->m_fLateralAccel = vForce.m_fX;
    }
    return 0;
}
// PC 0x00619640 GOG 0x00617880 Xbox 0x00282F90
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastEventModelName(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;

    pApp = g_pAppManager->GetClientExoApp();
    pObject = (CSWMiniGameObject*)pApp->GetMGOArray()->GetMiniGameObject(
        m_oidObject, SWMG_OBJECT_ANY);

    CExoString sModelName;
    if (pObject != NULL && pObject->m_pModel.m_pObject != NULL)
    {

        sModelName = pObject->m_pModel.m_pObject->GetModelName();
    }
    if (!g_pVirtualMachine->StackPushString(sModelName.CStr()))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00619730 GOG 0x006182F0 Xbox 0x00283890
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetMiniGameCounts(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGame* pMiniGame;
    int nCount;

    pApp = g_pAppManager->GetClientExoApp();
    pMiniGame = pApp->GetMiniGame();
    nCount = 0;
    if (pMiniGame != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_GET_ENEMY_COUNT:
            nCount = pMiniGame->m_lstEnemyIds.num;
            break;
        case COMMAND_SWMG_GET_OBSTACLE_COUNT:
            nCount = pMiniGame->m_lstObstacleIds.num;
            break;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nCount) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00619780 GOG 0x006183E0 Xbox 0x00283980
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetFollowerIntInfo(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    int nValue;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;

    nValue = 0;
    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->GetClientExoApp();
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_SWMG_GET_HIT_POINTS:
            nValue = pFollower->m_nHitPoints;
            break;
        case COMMAND_SWMG_GET_MAX_HIT_POINTS:
            nValue = pFollower->m_nMaxHPs;
            break;
        case COMMAND_SWMG_GET_NUM_LOOPS:
            nValue = pFollower->m_nNumLoops;
            break;
        case COMMAND_SWMG_GET_GUN_BANK_COUNT:
            nValue = pFollower->m_lstGunBanks.num;
            break;
        case COMMAND_SWMG_GET_IS_INVULNERABLE:
            nValue = pFollower->GetIsInvulnerable();
            break;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nValue) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00619960 GOG 0x00619940 Xbox 0x00284E40
void CSWVirtualMachineCommands::InitializeSWMGCommands()
{
    m_pCommands[COMMAND_AUR_POST_STRING] = &CSWVirtualMachineCommands::ExecuteCommandAurPostString;
    m_pCommands[COMMAND_SWMG_GET_LAST_EVENT] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastEvent;
    m_pCommands[COMMAND_SWMG_GET_LAST_EVENT_MODEL_NAME] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastEventModelName;
    m_pCommands[COMMAND_SWMG_GET_OBJECT_BY_NAME] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetObjectByName;
    m_pCommands[COMMAND_SWMG_PLAY_ANIMATION] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_PlayAnimation;
    m_pCommands[COMMAND_SWMG_GET_LAST_BULLET_HIT_DAMAGE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastBulletInfo;
    m_pCommands[COMMAND_SWMG_GET_LAST_BULLET_HIT_TARGET] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastBulletInfo;
    m_pCommands[COMMAND_SWMG_GET_LAST_BULLET_HIT_SHOOTER] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastBulletShooter;
    m_pCommands[COMMAND_SWMG_ADJUST_FOLLOWER_HIT_POINTS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_AdjustFollowerHitPoints;
    m_pCommands[COMMAND_SWMG_ON_BULLET_HIT] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_DefaultImplementations;
    m_pCommands[COMMAND_SWMG_ON_OBSTACLE_HIT] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_DefaultImplementations;
    m_pCommands[COMMAND_SWMG_GET_LAST_FOLLOWER_HIT] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastObjectHit;
    m_pCommands[COMMAND_SWMG_GET_LAST_OBSTACLE_HIT] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastObjectHit;
    m_pCommands[COMMAND_SWMG_GET_LAST_BULLET_FIRED_DAMAGE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastBulletInfo;
    m_pCommands[COMMAND_SWMG_GET_LAST_BULLET_FIRED_TARGET] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastBulletInfo;
    m_pCommands[COMMAND_SWMG_GET_OBJECT_NAME] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetObjectName;
    m_pCommands[COMMAND_SWMG_ON_DEATH] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_DefaultImplementations;
    m_pCommands[COMMAND_SWMG_IS_FOLLOWER] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_IsSomething;
    m_pCommands[COMMAND_SWMG_IS_PLAYER] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_IsSomething;
    m_pCommands[COMMAND_SWMG_IS_ENEMY] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_IsSomething;
    m_pCommands[COMMAND_SWMG_IS_TRIGGER] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_IsSomething;
    m_pCommands[COMMAND_SWMG_IS_OBSTACLE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_IsSomething;
    m_pCommands[COMMAND_SWMG_SET_FOLLOWER_HIT_POINTS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_AdjustFollowerHitPoints;
    m_pCommands[COMMAND_SWMG_ON_DAMAGE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_DefaultImplementations;
    m_pCommands[COMMAND_SWMG_GET_LAST_HP_CHANGE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastHPChange;
    m_pCommands[COMMAND_SWMG_REMOVE_ANIMATION] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_RemoveAnimation;
    m_pCommands[COMMAND_SWMG_GET_CAMERA_NEAR_CLIP] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetCameraClipping;
    m_pCommands[COMMAND_SWMG_GET_CAMERA_FAR_CLIP] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetCameraClipping;
    m_pCommands[COMMAND_SWMG_SET_CAMERA_CLIP] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetCameraClipping;
    m_pCommands[COMMAND_SWMG_GET_PLAYER] = &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayer;
    m_pCommands[COMMAND_SWMG_GET_ENEMY_COUNT] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetMiniGameCounts;
    m_pCommands[COMMAND_SWMG_GET_ENEMY] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetMiniGameObjects;
    m_pCommands[COMMAND_SWMG_GET_OBSTACLE_COUNT] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetMiniGameCounts;
    m_pCommands[COMMAND_SWMG_GET_OBSTACLE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetMiniGameObjects;
    m_pCommands[COMMAND_SWMG_GET_HIT_POINTS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetFollowerIntInfo;
    m_pCommands[COMMAND_SWMG_GET_MAX_HIT_POINTS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetFollowerIntInfo;
    m_pCommands[COMMAND_SWMG_SET_MAX_HIT_POINTS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetFollowerIntInfo;
    m_pCommands[COMMAND_SWMG_GET_SPHERE_RADIUS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetFollowerFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_SPHERE_RADIUS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetFollowerFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_NUM_LOOPS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetFollowerIntInfo;
    m_pCommands[COMMAND_SWMG_SET_NUM_LOOPS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetFollowerIntInfo;
    m_pCommands[COMMAND_SWMG_GET_POSITION] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetFollowerPosition;
    m_pCommands[COMMAND_SWMG_GET_GUN_BANK_COUNT] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetFollowerIntInfo;
    m_pCommands[COMMAND_SWMG_GET_GUN_BANK_BULLET_MODEL] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetGunBankStringInfo;
    m_pCommands[COMMAND_SWMG_GET_GUN_BANK_GUN_MODEL] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetGunBankStringInfo;
    m_pCommands[COMMAND_SWMG_GET_GUN_BANK_DAMAGE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetGunBankIntInfo;
    m_pCommands[COMMAND_SWMG_GET_GUN_BANK_TIME_BETWEEN_SHOTS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_GUN_BANK_LIFESPAN] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_GUN_BANK_SPEED] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_GUN_BANK_TARGET] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetGunBankIntInfo;
    m_pCommands[COMMAND_SWMG_SET_GUN_BANK_BULLET_MODEL] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetGunBankStringInfo;
    m_pCommands[COMMAND_SWMG_SET_GUN_BANK_GUN_MODEL] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetGunBankStringInfo;
    m_pCommands[COMMAND_SWMG_SET_GUN_BANK_DAMAGE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetGunBankIntInfo;
    m_pCommands[COMMAND_SWMG_SET_GUN_BANK_TIME_BETWEEN_SHOTS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_GUN_BANK_LIFESPAN] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_GUN_BANK_SPEED] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_GUN_BANK_TARGET] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetGunBankIntInfo;
    m_pCommands[COMMAND_SWMG_GET_LAST_BULLET_HIT_PART] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastBulletHitPart;
    m_pCommands[COMMAND_SWMG_IS_GUN_BANK_TARGETTING] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetGunBankIntInfo;
    m_pCommands[COMMAND_SWMG_GET_PLAYER_OFFSET] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerVectorInfo;
    m_pCommands[COMMAND_SWMG_GET_PLAYER_INVINCIBILITY] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetFollowerFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_PLAYER_SPEED] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_PLAYER_MIN_SPEED] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_PLAYER_MAX_SPEED] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_PLAYER_ACCELERATION_PER_SECOND] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_PLAYER_TUNNEL_POS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerVectorInfo;
    m_pCommands[COMMAND_SWMG_SET_PLAYER_OFFSET] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetPlayerVectorInfo;
    m_pCommands[COMMAND_SWMG_SET_PLAYER_INVINCIBILITY] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetFollowerFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_PLAYER_SPEED] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetPlayerFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_PLAYER_MIN_SPEED] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetPlayerFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_PLAYER_MAX_SPEED] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetPlayerFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_PLAYER_ACCELERATION_PER_SECOND] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetPlayerFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_PLAYER_TUNNEL_POS] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetPlayerVectorInfo;
    m_pCommands[COMMAND_SWMG_GET_PLAYER_TUNNEL_NEG] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerVectorInfo;
    m_pCommands[COMMAND_SWMG_SET_PLAYER_TUNNEL_NEG] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetPlayerVectorInfo;
    m_pCommands[COMMAND_SWMG_GET_PLAYER_ORIGIN] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerVectorInfo;
    m_pCommands[COMMAND_SWMG_SET_PLAYER_ORIGIN] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetPlayerVectorInfo;
    m_pCommands[COMMAND_SWMG_GET_GUN_BANK_HORIZONTAL_SPREAD] = &CSWVirtualMachineCommands::
                           ExecuteCommandSWMG_GetTargettingGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_GUN_BANK_VERTICAL_SPREAD] = &CSWVirtualMachineCommands::
                           ExecuteCommandSWMG_GetTargettingGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_GUN_BANK_SENSING_RADIUS] = &CSWVirtualMachineCommands::
                           ExecuteCommandSWMG_GetTargettingGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_GUN_BANK_INACCURACY] = &CSWVirtualMachineCommands::
                           ExecuteCommandSWMG_GetTargettingGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_GUN_BANK_HORIZONTAL_SPREAD] = &CSWVirtualMachineCommands::
                           ExecuteCommandSWMG_SetTargettingGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_GUN_BANK_VERTICAL_SPREAD] = &CSWVirtualMachineCommands::
                           ExecuteCommandSWMG_SetTargettingGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_GUN_BANK_SENSING_RADIUS] = &CSWVirtualMachineCommands::
                           ExecuteCommandSWMG_SetTargettingGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_SET_GUN_BANK_INACCURACY] = &CSWVirtualMachineCommands::
                           ExecuteCommandSWMG_SetTargettingGunBankFloatInfo;
    m_pCommands[COMMAND_SWMG_GET_IS_INVULNERABLE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetFollowerIntInfo;
    m_pCommands[COMMAND_SWMG_START_INVULNERABILITY] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_StartInvulnerability;
    m_pCommands[COMMAND_SWMG_GET_SOUND_FREQUENCY] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetSoundProperty;
    m_pCommands[COMMAND_SWMG_SET_SOUND_FREQUENCY] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetSoundProperty;
    m_pCommands[COMMAND_SWMG_GET_SOUND_FREQUENCY_IS_RANDOM] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetSoundProperty;
    m_pCommands[COMMAND_SWMG_SET_SOUND_FREQUENCY_IS_RANDOM] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetSoundProperty;
    m_pCommands[COMMAND_SWMG_GET_SOUND_VOLUME] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetSoundProperty;
    m_pCommands[COMMAND_SWMG_SET_SOUND_VOLUME] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetSoundProperty;
    m_pCommands[COMMAND_SWMG_SET_PLAYER_TUNNEL_INFINITE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetPlayerVectorInfo;
    m_pCommands[COMMAND_SWMG_GET_PLAYER_TUNNEL_INFINITE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerVectorInfo;
    m_pCommands[COMMAND_SWMG_GET_LATERAL_ACCELERATION_PER_SECOND] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLateralAccelPerSec;
    m_pCommands[COMMAND_SWMG_SET_LATERAL_ACCELERATION_PER_SECOND] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetLateralAccelPerSec;
    m_pCommands[COMMAND_SWMG_GET_SWOOP_UPGRADE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetSwoopUpgrade;
    m_pCommands[COMMAND_SWMG_GET_TRACK_POSITION] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_GetTrackPosition;
    m_pCommands[COMMAND_SWMG_SET_FOLLOWER_POSITION] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetFollowerPosition;
    m_pCommands[COMMAND_SWMG_DESTROY_MINI_GAME_OBJECT] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_DestroyMiniGameObject;
    m_pCommands[COMMAND_SWMG_SET_JUMP_SPEED] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_SetJumpSpeed;
    m_pCommands[COMMAND_SWMG_PLAYER_APPLY_FORCE] =
        &CSWVirtualMachineCommands::ExecuteCommandSWMG_PlayerApplyForce;
}

// Dead code: not in the PC executable
CSWMGPhysicsState GetDefaultPhysicsState()
{
    CSWMGPhysicsState state;
    return state;
}
