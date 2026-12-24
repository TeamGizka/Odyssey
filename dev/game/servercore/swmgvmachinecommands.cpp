#include "appmanager.h"
#include "clientexoapp.h"
#include "nwscript.h"
#include "nwvmachinecommands.h"
#include "swminigame.h"

#include "swminigame.h"
#include "nwcanimbase.h"
// PC 0x005CB350  Xbox 0x00274770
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
    sString.CStr();
    return 0;
}
// PC 0x005CB440
BOOL CSWTrackFollower::GetIsInvulnerable()
{
    return m_fInvincibilityRemaining > 0.0f;
}
// PC 0x005CB460
void CSWMGGunBank::SetBankModel(const CResRef& sBank)
{
    m_resBulletModel = sBank;
}
// PC 0x005CB480  Xbox 0x00274860
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastEvent(int nCommand,
                                                               int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;

    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CB560  Xbox 0x00274940
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastEventModelName(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;

    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CB650  Xbox 0x00274A30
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CB730  Xbox 0x00274B10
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
    pApp = g_pAppManager->m_pClientExoApp;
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
        pObject->PlayAnimation(sAnimation.CStr(), 1.0f, nFlags);
    }
    return 0;
}
// PC 0x005CB870  Xbox 0x00274C50
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastBulletInfo(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;
    CSWTrackFollower* pFollower;
    int nValue;

    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CB930  Xbox 0x00274D10
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastBulletShooter(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;
    CSWMiniGameObject* pShooter;
    OBJECT_ID nObjectId;

    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CB990  Xbox 0x00274D70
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CBA20  Xbox 0x00274E00
int CSWVirtualMachineCommands::ExecuteCommandSWMG_DefaultImplementations(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;

    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CBB00  Xbox 0x00274EE0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastObjectHit(int nCommand,
                                                                   int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;
    CSWMiniGameObject* pHit;
    CSWTrackFollower* pFollower;
    OBJECT_ID nObjectId;

    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CBB80  Xbox 0x00274F60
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CBC80  Xbox 0x00275060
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CBD60  Xbox 0x00275140
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastHPChange(int nCommand,
                                                                  int nArgs)
{
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;
    int nChange;

    pApp = g_pAppManager->m_pClientExoApp;
    nChange = 0;
    pFollower = (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(
        m_oidObject, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        nChange = pFollower->m_nDamage;
    }
    return g_pVirtualMachine->StackPushInteger(nChange) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005CBDB0  Xbox 0x00275190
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
    pApp = g_pAppManager->m_pClientExoApp;
    pObject = (CSWMiniGameObject*)pApp->GetMGOArray()->GetMiniGameObject(
        nObjectId, SWMG_OBJECT_ANY);
    if (pObject != NULL)
    {
        pObject->PlayAnimation(sAnimation.CStr(), 1.0f, 128);
    }
    return 0;
}
// PC 0x005CBE90  Xbox 0x00275270
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetCameraClipping(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGame* pMiniGame;
    float fClip;

    fClip = 0.0f;
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CBF00  Xbox 0x002752D0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetCameraClipping(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGame* pMiniGame;
    float fNear;
    float fFar;

    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CBF70  Xbox 0x00275340
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayer(int nCommand,
                                                            int nArgs)
{
    CSWMiniGame* pMiniGame;
    OBJECT_ID oidPlayer;
    CSWMiniPlayer* pPlayer;

    pMiniGame = g_pAppManager->m_pClientExoApp->GetMiniGame();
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
// PC 0x005CBFB0  Xbox 0x00275380
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetMiniGameCounts(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGame* pMiniGame;
    int nCount;

    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CC000  Xbox 0x002753D0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetMiniGameObjects(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    CSWMiniGame* pMiniGame;
    CSWMiniGameObject* pObject;
    OBJECT_ID nObjectId;
    int nEntry;

    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CC0A0  Xbox 0x00275470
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CC190  Xbox 0x00275560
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
    pApp = g_pAppManager->m_pClientExoApp;
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        pFollower->m_fInvincibilityRemaining = pFollower->m_fInvincePeriod;
    }
    return 0;
}
// PC 0x005CC1E0  Xbox 0x002755B0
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CC280  Xbox 0x00275650
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetFollowerPosition(
    int nCommand, int nArgs)
{
    OBJECT_ID nObjectId;
    Vector vPosition;
    CClientExoApp* pApp;
    CSWTrackFollower* pFollower;

    if (!g_pVirtualMachine->StackPopObject(&nObjectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->m_pClientExoApp;
    pFollower =
        (CSWTrackFollower*)pApp->GetMGOArray()->GetMiniGameObject(nObjectId, SWMG_OBJECT_FOLLOWER);
    if (pFollower != NULL)
    {
        vPosition = pFollower->GetPosition();
    }
    return g_pVirtualMachine->StackPushVector(vPosition) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005CC330  Xbox 0x00275700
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CC3C0  Xbox 0x00275790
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CC450  Xbox 0x00275820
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CC580  Xbox 0x00275940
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
        pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CC640  Xbox 0x00275A00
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
        pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CC700  Xbox 0x00275AC0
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
        pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CC7F0  Xbox 0x00275BB0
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
    pApp = g_pAppManager->m_pClientExoApp;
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
                pGunBank->SetBankModel(resBank);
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
// PC 0x005CC920  Xbox 0x00275CE0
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CC9D0  Xbox 0x00275D90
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CCAA0  Xbox 0x00275E60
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CCBB0  Xbox 0x00275F70
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLastBulletHitPart(
    int nCommand, int nArgs)
{
    CExoString sPart;
    CClientExoApp* pApp;
    CSWMiniGameObject* pObject;

    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CCC60  Xbox 0x00276020
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerFloatInfo(
    int nCommand, int nArgs)
{
    float fValue;
    CSWMiniPlayer* pPlayer;

    fValue = 0.0f;
    pPlayer = g_pAppManager->m_pClientExoApp->GetMiniGame()->m_pPlayer;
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
// PC 0x005CCD20  Xbox 0x002760E0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetPlayerVectorInfo(
    int nCommand, int nArgs)
{
    Vector vValue;
    CSWMiniPlayer* pPlayer;

    pPlayer = g_pAppManager->m_pClientExoApp->GetMiniGame()->m_pPlayer;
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
// PC 0x005CCE70  Xbox 0x00276220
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CCF30  Xbox 0x002762E0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetPlayerVectorInfo(
    int nCommand, int nArgs)
{
    Vector vValue;
    CSWMiniPlayer* pPlayer;

    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pPlayer = g_pAppManager->m_pClientExoApp->GetMiniGame()->m_pPlayer;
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
// PC 0x005CD0A0  Xbox 0x00276430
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
        pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CD160  Xbox 0x002764F0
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
    pApp = g_pAppManager->m_pClientExoApp;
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
// PC 0x005CD230  Xbox 0x002765C0
int CSWVirtualMachineCommands::ExecuteCommandSWMG_SetLateralAccelPerSec(
    int nCommand, int nArgs)
{
    float fValue;
    float fAccel;
    CClientExoApp* pApp;

    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pApp = g_pAppManager->m_pClientExoApp;
    fAccel = fValue;
    pApp->GetMiniGame()->m_fLateralAccel = fAccel;
    return 0;
}
// PC 0x005CD280  Xbox 0x00276610
int CSWVirtualMachineCommands::ExecuteCommandSWMG_GetLateralAccelPerSec(
    int nCommand, int nArgs)
{
    CClientExoApp* pApp;
    float fAccel;

    pApp = g_pAppManager->m_pClientExoApp;
    fAccel = pApp->GetMiniGame()->m_fLateralAccel;
    return g_pVirtualMachine->StackPushFloat(fAccel) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005CD2C0  Xbox 0x00276650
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
}
