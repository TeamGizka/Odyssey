#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "worldtimer.h"
#include "nwsobject.h"
#include "aurmodel.h"
#include "aurtrigger.h"
#include "nwcanimbase.h"
#include "nwmessage.h"
#include "nwccreature.h"
#include "nwccreaturestats.h"
#include "nwcarea.h"
#include "nwcmodule.h"
#include "nwctrigger.h"
#include "nwcareaofeffectobject.h"
#include "nwrules.h"
#include "twodimarray.h"
#include "twodimarrays.h"
#include "swgui.h"
#include "gameobjectarray.h"
#include "aurcamera.h"
#include "auremitter.h"
#include "../../libsource/AURORA/aurpointer.h"
#include "guiingame.h"
#include "nwsarea.h"
#include "nwscreature.h"
#include "nwscreaturestats.h"
#include "nwstrigger.h"
#include "nwseffect.h"
#include "nwseffectlist.h"
#include "nwspell.h"
#include <float.h>
inline CSWSTrigger* CSWCTrigger::GetServerTrigger()
{
    CSWSObject* pServerObject;
    if (GetServerObject() != NULL)
    {
        pServerObject = GetServerObject();
        return pServerObject->AsSWSTrigger();
    }
    return NULL;
}
// PC 0x006DB7A0 GOG 0x0069CD00 Xbox 0x0009D4B0
void CSWCTrigger::UnloadModel()
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel();
        delete m_pAnimBase;
        m_pAnimBase = NULL;
    }
}
// PC 0x0069CF50 GOG 0x0069CD30 Xbox 0x0009F220
void CSWCTrigger::UnloadModel(unsigned char nModel)
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel(nModel);
    }
}
// PC 0x006EA680 GOG 0x006EA510 Xbox 0x000B7750
CSWCTrigger::CSWCTrigger()
    : CSWCObject(CGameObject::OBJECT_TYPE_TRIGGER)
{
    unsigned long nDay;
    unsigned long nTime;
    CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
    pApp->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    m_nLastUpdateDay = nDay;
    m_nLastUpdateTime = nTime;
    m_nNumVertices = 0;
    m_pvVertices = NULL;
    m_bTrap = FALSE;
    m_bAreaTransition = FALSE;
    m_bDisplayed = FALSE;
    m_fHighlightFade = 0.0f;
    m_nInitialValue = 0;
    m_pPartTrigger = NULL;
    m_cTriggerType = -1;
}

// PC 0x006EA790 GOG 0x006EA340 Xbox 0x000B75E0
BOOL CSWCTrigger::LoadModel(const CResRef& cModel, unsigned char nModel,
                            unsigned char nFlags)
{
    if (m_pAnimBase == NULL)
    {
        m_pAnimBase = new CSWCAnimBaseTrigger;
        if (m_pAnimBase == NULL)
        {
            return FALSE;
        }
    }

    if (!m_pAnimBase->LoadModel(cModel, nModel))
    {
        return FALSE;
    }

    CAurObject* pModel = m_pAnimBase->GetModel(nModel);
    if (pModel != NULL)
    {
        pModel->SetExternalData(this);
        pModel->SetExternalDataType(CGameObject::OBJECT_TYPE_TRIGGER);
    }

    return TRUE;
}
// PC 0x006EA870 GOG 0x006EA6E0 Xbox 0x000B78C0
void CSWCTrigger::UpdateTriggerColor(int nMode)
{
    if (m_bTrap)
    {
        return;
    }
    Vector vColor;
    vColor.m_fZ = 1.0f;
    if (m_bAreaTransition)
    {
        vColor.m_fX = 0.0f;
        vColor.m_fY = 0.0f;
        if (m_bDisplayed)
        {
            AurPartTriggerSetHighlightParams(m_pPartTrigger, vColor, 0.25f,
                                             false, 0.0f, false);
        }
        else
        {
            AurPartTriggerSetHighlightParams(m_pPartTrigger, vColor, 0.0f,
                                             false, 0.0f, false);
        }
    }
    else
    {
        vColor.m_fY = 1.0f;
        vColor.m_fX = 0.3f;
        if (m_bDisplayed)
        {
            AurPartTriggerSetHighlightParams(m_pPartTrigger, vColor, 0.25f,
                                             false, 0.0f, false);
        }
        else
        {
            AurPartTriggerSetHighlightParams(m_pPartTrigger, vColor, 0.0f,
                                             false, 0.0f, false);
        }
    }
    float fFade = m_fHighlightFade;
    AurPartTriggerSetHighlight(m_pPartTrigger, true, fFade, true);
}
// PC 0x006EA930 GOG 0x006EA7A0 Xbox 0x000B79A0
void CSWCTrigger::DisplayTrigger(BOOL bDisplay)
{
    if (bDisplay != m_bDisplayed)
    {
        m_bDisplayed = bDisplay;
        if (m_bTrap)
        {
            if (m_bHostile)
            {
                UpdateTriggerColor(0);
                return;
            }
        }
        else
        {
            if (m_bAreaTransition)
            {
                UpdateTriggerColor(2);
                return;
            }
        }
        UpdateTriggerColor(1);
    }
}
// PC 0x006EA990 GOG 0x006EA800 Xbox 0x000B7A00
void CSWCTrigger::SetCursor(unsigned char nTrigger)
{
    int nCursor;
    BOOL bSuccess;
    {
        CExoString sColumn("CursorID");
        CTwoDimArrays* p2DArrays = g_pRules->Get2DArrays();
        EXOXBOXASSERT(p2DArrays->m_pCursor);
        C2DA* pCursor = p2DArrays->m_pCursor;
        bSuccess = pCursor->GetINTEntry(nTrigger, sColumn, &nCursor);
    }
    if (bSuccess)
    {
        m_nCursor = (short)nCursor;
    }
}

// Dead code: not in the PC executable
void CSWCTrigger::SetMineIcon(unsigned char nIcon)
{
}
// PC 0x006EAA20 GOG 0x006EA890 Xbox 0x000B7A70
void CSWCTrigger::UpdatePosition()
{
    Vector vMin = m_pvVertices[0];
    Vector vMax = m_pvVertices[0];

    for (int i = 1; i < m_nNumVertices; i++)
    {
        if (m_pvVertices[i].m_fX < vMin.m_fX)
        {
            vMin.m_fX = m_pvVertices[i].m_fX;
        }
        if (m_pvVertices[i].m_fY < vMin.m_fY)
        {
            vMin.m_fY = m_pvVertices[i].m_fY;
        }
        if (m_pvVertices[i].m_fZ < vMin.m_fZ)
        {
            vMin.m_fZ = m_pvVertices[i].m_fZ;
        }
        if (m_pvVertices[i].m_fX > vMax.m_fX)
        {
            vMax.m_fX = m_pvVertices[i].m_fX;
        }
        if (m_pvVertices[i].m_fY > vMax.m_fY)
        {
            vMax.m_fY = m_pvVertices[i].m_fY;
        }
        if (m_pvVertices[i].m_fZ > vMax.m_fZ)
        {
            vMax.m_fZ = m_pvVertices[i].m_fZ;
        }
    }
    Vector vSize(vMax.m_fX - vMin.m_fX, vMax.m_fY - vMin.m_fY,
                 vMax.m_fZ - vMin.m_fZ);
    Vector vHalf(0.5f * vSize.m_fX, 0.5f * vSize.m_fY, 0.5f * vSize.m_fZ);
    Vector vCenter(vHalf.m_fX + vMin.m_fX, vHalf.m_fY + vMin.m_fY,
                   vHalf.m_fZ + vMin.m_fZ);
    m_vPosition = vCenter;
}
// PC 0x006EAB70 GOG 0x006EA9E0 Xbox 0x000B7BC0
unsigned char CSWCTrigger::GetCenter(Vector& vCenter)
{
    CAurCamera* pCamera = g_pAppManager->m_pClientExoApp->GetModuleCamera();
    int nResult = RETICLE_POINT_UNAVAILABLE;
    if (pCamera != NULL)
    {
        Vector vMin(FLT_MAX, FLT_MAX, FLT_MAX);
        Vector vMax(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        Vector vCameraPosition = pCamera->GetPosition();
        Vector vView;
        vView = -pCamera->GetOrientation().zdir();
        for (int i = 0; i < m_nNumVertices; i++)
        {
            vMin.m_fX = min(vMin.m_fX, m_pvVertices[i].m_fX);
            vMin.m_fY = min(vMin.m_fY, m_pvVertices[i].m_fY);
            vMin.m_fZ = min(vMin.m_fZ, m_pvVertices[i].m_fZ);
            vMax.m_fX = max(vMax.m_fX, m_pvVertices[i].m_fX);
            vMax.m_fY = max(vMax.m_fY, m_pvVertices[i].m_fY);
            vMax.m_fZ = max(vMax.m_fZ, m_pvVertices[i].m_fZ);
        }
        Vector vPoint;
        vPoint = (vMax + vMin) / 2.0f;
        if (vView * vPoint > vView * vCameraPosition)
        {
            nResult = RETICLE_POINT_IN_FRONT;
        }
        else
        {
            nResult = RETICLE_POINT_BEHIND;
        }
        vPoint = pCamera->MapToScreen(vPoint, true);
        CSWGuiManager* pGuiManager = g_pAppManager->GetClientExoApp()->GetSWGuiManager();
        vCenter.m_fX = pGuiManager->m_nWidth * vPoint.m_fX;
        vCenter.m_fY = pGuiManager->m_nHeight * vPoint.m_fY;
    }
    return nResult;
}
// PC 0x006EADC0 GOG 0x006EA420 Xbox 0x000B7660
int CSWCTrigger::GetMineStrengthLevel(int nTrapType)
{
    if (nTrapType == TRAP_FLASH_STUN_MINOR ||
        nTrapType == TRAP_FRAGMENTATION_MINE_MINOR ||
        nTrapType == TRAP_PLASMA_MINOR ||
        nTrapType == TRAP_POISON_GAS_MINOR ||
        nTrapType == TRAP_SONIC_MINOR)
    {
        return MINE_STRENGTH_MINOR;
    }
    if (nTrapType == TRAP_FLASH_STUN_AVERAGE ||
        nTrapType == TRAP_FRAGMENTATION_MINE_AVERAGE ||
        nTrapType == TRAP_PLASMA_AVERAGE ||
        nTrapType == TRAP_POISON_GAS_AVERAGE ||
        nTrapType == TRAP_SONIC_AVERAGE)
    {
        return MINE_STRENGTH_AVERAGE;
    }
    if (nTrapType == TRAP_FLASH_STUN_STRONG ||
        nTrapType == TRAP_FRAGMENTATION_MINE_STRONG ||
        nTrapType == TRAP_PLASMA_STRONG ||
        nTrapType == TRAP_POISON_GAS_STRONG ||
        nTrapType == TRAP_SONIC_STRONG)
    {
        return MINE_STRENGTH_STRONG;
    }
    if (nTrapType == TRAP_FLASH_STUN_DEADLY ||
        nTrapType == TRAP_FRAGMENTATION_MINE_DEADLY ||
        nTrapType == TRAP_PLASMA_DEADLY ||
        nTrapType == TRAP_POISON_GAS_DEADLY ||
        nTrapType == TRAP_SONIC_DEADLY)
    {
        return MINE_STRENGTH_DEADLY;
    }
    if (nTrapType == TRAP_FLASH_STUN_DEVASTATING ||
        nTrapType == TRAP_FRAGMENTATION_MINE_DEVASTATING ||
        nTrapType == TRAP_PLASMA_DEVASTATING ||
        nTrapType == TRAP_POISON_GAS_DEVASTATING ||
        nTrapType == TRAP_SONIC_DEVASTATING)
    {
        return MINE_STRENGTH_DEVASTATING;
    }
    return MINE_STRENGTH_NONE;
}
// PC 0x006EAE80 GOG 0x006EAC30 Xbox 0x000B7E70
void CSWCTrigger::ActionMenuDisableMine(unsigned long nAction,
                                        CSWCCreature* pCreature)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage != NULL)
    {
        Vector vTarget;
        pMessage->SendPlayerToServerInput_UseSkill(CSWRules::SKILL_DEMOLITIONS, 0, m_nId, vTarget);
    }
}
// PC 0x006EAED0 GOG 0x006EAC80 Xbox 0x000B7EC0
void CSWCTrigger::ActionMenuRecoverMine(unsigned long nAction,
                                        CSWCCreature* pCreature)
{
    pCreature->PerformSkill(1, 0x65, GetId());
}
// PC 0x006EAEF0 GOG 0x006EA4E0 Xbox 0x000B7720
void CSWCTrigger::AddFireAndForgetAnimation(unsigned short nAnimation,
                                            void* pData, unsigned short nFlags)
{
    unsigned long nLength = (unsigned long)GetAnimationLength(nAnimation);
    InsertFireForgetAnimation(nAnimation, nLength, 1.0f, pData, 0);
}
// PC 0x006EAF20 GOG 0x006EACA0 Xbox 0x000B7EE0
void CSWCTrigger::AnimationUpdate()
{
    unsigned short nAnimation;
    float fSpeed;
    unsigned long nLength;
    void* pData;

    if (AnimationFireAndForget(m_nCurrentAnimation) == TRUE &&
        (m_nFireForgetTimeLeft -= m_nTimeDelta) < 0)
    {
        m_bFadeLocked = TRUE;
        m_nRemoveTimer = 500;
        m_nFireForgetTimeLeft = 0;
    }
    else
    {

        if (AnimationLooping(m_nCurrentAnimation) == TRUE)
        {
            if (GetTopFireForgetAnimation(&nAnimation, &fSpeed, &nLength,
                                          &pData) == TRUE)
            {
                m_nCurrentAnimation = nAnimation;
                m_pAnimBase->SetAnimation(nAnimation, fSpeed, 1, 0.0f);
                m_nFireForgetTimeLeft = nLength;
                RemoveTopFireForgetAnimation();
            }
            if (pData != NULL)
            {
                delete pData;
            }
        }
    }
}
// PC 0x006EAFE0 GOG 0x006EAD60 Xbox 0x000B7FA0
BOOL CSWCTrigger::LineSegmentIntersectTrigger(const Vector& vStart,
                                              const Vector& vEnd, Vector* pvHit)
{
    CSWCArea* pArea = m_pArea;
    int i;
    int nNextPoint;
    float fIntersectionX;
    float fIntersectionY;

    if (pArea != NULL)
    {
        for (i = 0; i < m_nNumVertices; i++)
        {
            nNextPoint = i != m_nNumVertices - 1 ? i + 1 : 0;
            if (pArea->IntersectLineSegments(
                    vStart.m_fX, vStart.m_fY, vEnd.m_fX, vEnd.m_fY,
                    m_pvVertices[i].m_fX, m_pvVertices[i].m_fY,
                    m_pvVertices[nNextPoint].m_fX,
                    m_pvVertices[nNextPoint].m_fY, &fIntersectionY,
                    &fIntersectionX) == TRUE)
            {
                pvHit->m_fX = fIntersectionY;
                pvHit->m_fY = fIntersectionX;
                pvHit->m_fZ = 0.0f;
                return TRUE;
            }
        }
    }

    return FALSE;
}
// PC 0x006EB0B0 GOG 0x006EAE30 Xbox 0x000B8080
unsigned char CSWCTrigger::GetReticlePoint(Vector& vPoint)
{
    int nResult;
    CAurObject* pModel = m_pAnimBase->GetModel(CSWCObject::MODEL_SLOT_DEFAULT);
    if (pModel != NULL)
    {
        Quaternion qOrientation;
        Part* pHook = pModel->GetPart("lookathook");
        if (pHook != NULL)
        {
            pHook->GetWorld(vPoint, qOrientation);
            CAurCamera* pCamera =
                g_pAppManager->GetClientExoApp()->GetModuleCamera();
            Vector vView = -pCamera->GetOrientation().zdir();

            if (vView * vPoint > vView * pCamera->GetPosition())
            {
                nResult = RETICLE_POINT_IN_FRONT;
            }
            else
            {
                nResult = RETICLE_POINT_BEHIND;
            }

            vPoint = g_pAppManager->GetClientExoApp()->GetModuleCamera()->MapToScreen(vPoint, true);
            vPoint.m_fX *=
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth;
            vPoint.m_fY *=
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nHeight;
            goto done;
        }
    }

    nResult = GetCenter(vPoint);

done:
    return nResult;
}
// PC 0x006EB250 GOG 0x006EA620 Xbox 0x000B7830
CSWCTrigger::~CSWCTrigger()
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel();
        delete m_pAnimBase;
        m_pAnimBase = NULL;
    }

    if (m_pvVertices != NULL)
    {
        delete [] m_pvVertices;
        m_pvVertices = NULL;
    }

    if (m_pPartTrigger != NULL)
    {
        AurPartTriggerReleaseMemory(m_pPartTrigger);
        m_pPartTrigger = NULL;
    }
}
// PC 0x006EB330 GOG 0x006EAFF0 Xbox 0x000B82E0
void CSWCTrigger::AddToRenderList(int nMode)
{
    CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
    CExoArrayList<OBJECT_ID>* pTriggers = &pArea->m_lstRenderTriggerIds;
    pTriggers->Add(m_nId);

    CAurScene* pScene = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea->m_pScene;
    float afColor[4];
    memset(afColor, 0, sizeof(afColor));
    m_pPartTrigger = AurPartTriggerCreate(pScene, m_pvVertices,
                                         m_nNumVertices, TRUE, afColor, this);
    UpdateTriggerColor(nMode);
}
// PC 0x006EB3F0 GOG 0x006EB0B0 Xbox 0x000B83A0
void CSWCTrigger::RemoveFromRenderList()
{
    CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
    OBJECT_ID oidTrigger = m_nId;

    if (pArea->m_lstRenderTriggerIds.Contains(oidTrigger))
    {
        pArea->m_lstRenderTriggerIds.Remove(oidTrigger);
        CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
        AurPartTriggerDelete(pModule->m_pArea->m_pScene, m_pPartTrigger, false);
    }
}
// PC 0x006EB470 GOG 0x006EB130 Xbox 0x000B8420
void CSWCTrigger::SpecialDisplayTrigger(BOOL bDisplay)
{
    Vector vColor;
    if (m_bTrap)
    {
        return;
    }
    float fAlpha;
    if (m_bAreaTransition)
    {
        if (m_pPartTrigger == NULL)
        {
            AddToRenderList(CSWCTrigger::RENDER_AREA_TRANSITION);
        }
        vColor.m_fX = 0.0f;
        vColor.m_fY = 0.0f;
        vColor.m_fZ = 1.0f;
        fAlpha = 0.25f;
    }
    else
    {
        if (m_pPartTrigger == NULL)
        {
            AddToRenderList(CSWCTrigger::RENDER_TRIGGER);
        }
        vColor.m_fX = 1.0f;
        vColor.m_fY = 1.0f;
        vColor.m_fZ = 0.0f;
        fAlpha = 0.35f;
    }
    if (!bDisplay && !m_bDisplayed)
    {
        fAlpha = 0.0f;
    }
    AurPartTriggerSetHighlightParams(m_pPartTrigger, vColor, fAlpha, false,
                                     0.0f, false);
    float fFade = m_fHighlightFade;
    AurPartTriggerSetHighlight(m_pPartTrigger, true, fFade, true);
}

// Dead code: not in the PC executable
BOOL CSWCTrigger::CheckWindingOrder()
{
    Vector vNormal = normalize(Vector(-(m_pvVertices[1].m_fY - m_pvVertices[0].m_fY),
                                      m_pvVertices[1].m_fX - m_pvVertices[0].m_fX, 0.0f));
    Vector vPoint = (m_pvVertices[0] + m_pvVertices[1]) * 0.5f + vNormal * 0.01f;
    if (!InTrigger(vPoint))
    {
        return FALSE;
    }

    vNormal = normalize(Vector(-(m_pvVertices[2].m_fY - m_pvVertices[1].m_fY),
                               m_pvVertices[2].m_fX - m_pvVertices[1].m_fX, 0.0f));
    vPoint = (m_pvVertices[1] + m_pvVertices[2]) * 0.5f + vNormal * 0.01f;
    return InTrigger(vPoint);
}

// Dead code: not in the PC executable
BOOL CSWCTrigger::InTrigger(const Vector& vPoint)
{
    int nIntersections = 0;
    int nPoints = m_nNumVertices;
    for (int i = 0; i < nPoints; i++)
    {
        int nNextPoint = i != nPoints - 1 ? i + 1 : 0;
        Vector* pNextPoint = &m_pvVertices[nNextPoint];
        Vector* pPoint = &m_pvVertices[i];

        if (pNextPoint->m_fX != pPoint->m_fX)
        {
            float fPointY = pPoint->m_fY;
            float fX = vPoint.m_fX;
            float fDeltaY = pNextPoint->m_fY - fPointY;
            float fDeltaX = pNextPoint->m_fX - pPoint->m_fX;
            float fY = fPointY -
                (pPoint->m_fX - vPoint.m_fX) * (fDeltaY / fDeltaX);
            if (fY > vPoint.m_fY)
            {
                if (pNextPoint->m_fY > pPoint->m_fY)
                {
                    if (fY >= pPoint->m_fY && fY < pNextPoint->m_fY)
                    {
                        nIntersections++;
                    }
                }
                else if (pPoint->m_fY > pNextPoint->m_fY)
                {
                    if (fY > pNextPoint->m_fY && fY <= pPoint->m_fY)
                    {
                        nIntersections++;
                    }
                }
                else
                {
                    if (pNextPoint->m_fX > pPoint->m_fX)
                    {
                        if (fX >= pPoint->m_fX && fX < pNextPoint->m_fX)
                        {
                            nIntersections++;
                        }
                    }
                    else if (pPoint->m_fX > pNextPoint->m_fX &&
                             fX > pNextPoint->m_fX && fX <= pPoint->m_fX)
                    {
                        nIntersections++;
                    }
                }
            }
        }
        if (pNextPoint->m_fX == vPoint.m_fX &&
            (pNextPoint->m_fY > vPoint.m_fY ||
             pPoint->m_fY >= vPoint.m_fY))
        {
            nIntersections++;
        }
    }
    return nIntersections % 2 == 1;
}

// Dead code: not in the PC executable
void CSWCTrigger::ReverseOrder()
{
    Vector* pvVertices = new Vector[m_nNumVertices];
    int i;
    for (i = 0; i < m_nNumVertices; i++)
    {
        pvVertices[i] = m_pvVertices[m_nNumVertices - i - 1];
    }
    for (i = 0; i < m_nNumVertices; i++)
    {
        m_pvVertices[i] = pvVertices[i];
    }
    delete[] pvVertices;
}
// PC 0x006EB570 GOG 0x006EB230 Xbox 0x000B8520
void CSWCTrigger::GetMineForcePowers(CSWCCreature* pCreature, int nSpell,
                                     CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    BOOL bEnabled = TRUE;
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
    CSWSCreature* pServerCreature = pCreature->GetServerCreature();
    if (pSpell != NULL && pServerCreature != NULL)
    {
        CSWSArea* pArea = pServerCreature->GetArea();
        int nRoomForceRating = 0;
        if (pArea != NULL)
            nRoomForceRating = pArea->GetRoomForceRating(pServerCreature->m_vPosition);
        int nAlignment = pCreature->GetStats()->m_nGoodEvilAlignment;
        int nAction = lstActions.num;
        int nForceBodyLevel = 0;
        for (int i = 0; i < pServerCreature->m_appliedEffects.num; i++)
        {
            CGameEffect* pEffect = pServerCreature->m_appliedEffects[i];
            if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_FORCE_BODY)
            {
                nForceBodyLevel = pEffect->GetInteger(0);
                break;
            }
        }
        int nForm = pServerCreature->m_nCurrentForm;
        CSWSCreatureStats* pServerStats = pServerCreature->m_pStats;
        int nCharismaModifier = pServerStats->m_nCharismaModifier;
        int nHitPoints = pServerCreature->GetCurrentHitPoints();
        unsigned long nForcePoints = (short)(pServerCreature->m_pStats->m_nCurrentForcePoints +
            pServerCreature->m_pStats->m_nTemporaryForcePoints);
        lstActions.SetSize(nAction + 1);
        lstActions[nAction].m_sName =
            g_pAppManager->GetClientExoApp()->GetGUIString(pSpell->GetNameStrRef());
        lstActions[nAction].m_resIcon = pSpell->m_resIcon;
        lstActions[nAction].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_NONE;
        lstActions[nAction].m_nAction = nSpell | CSWGuiInterfaceAction::SPELL_ACTION_MASK;
        lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCCreature::ForceMenuHostileAction;
#ifdef _XBOX
        lstActions[nAction].m_oidTarget = (unsigned long)this;
#else
        lstActions[nAction].m_oidTarget = m_nId;
#endif
        if (nForceBodyLevel != -1)
        {
            int nPercent = 0;
            int nCost = pSpell->GetAdjustedForcePoints(nAlignment, TRUE, nRoomForceRating, nForm,
                                                       nCharismaModifier);
            switch (nForceBodyLevel)
            {
            case 0:
                nPercent = CSWSpell::FORCE_BODY_COST_PERCENT_0;
                break;
            case 1:
                nPercent = CSWSpell::FORCE_BODY_COST_PERCENT_1;
                break;
            case 2:
                nPercent = CSWSpell::FORCE_BODY_COST_PERCENT_2;
                break;
            }
            int nHitPointCost = nCost * nPercent / 100;
            if (nCost - nHitPointCost > nForcePoints)
            {
                bEnabled = FALSE;
                lstActions[nAction].m_nDisabledReason =
                    CSWGuiInterfaceAction::DISABLED_REASON_FORCE_POINTS;
            }
            else if (nHitPoints - nHitPointCost < 1)
            {
                bEnabled = FALSE;
                lstActions[nAction].m_nDisabledReason =
                    CSWGuiInterfaceAction::DISABLED_REASON_HIT_POINTS;
            }
        }
        else if (pSpell->GetAdjustedForcePoints(nAlignment, TRUE, nRoomForceRating, nForm,
                                                nCharismaModifier) > nForcePoints)
        {
            bEnabled = FALSE;
            lstActions[nAction].m_nDisabledReason =
                CSWGuiInterfaceAction::DISABLED_REASON_FORCE_POINTS;
        }
        lstActions[nAction].m_bEnabled = bEnabled;
    }
}
#ifndef _XBOX
// PC 0x006EB890 GOG 0x006EB550
void CSWCTrigger::GetTargetActions(CSWCCreature* pCreature, int nMenu,
                                   CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    int nAction = lstActions.num;

    switch (nMenu)
    {
    case TARGET_ACTION_MENU_PRIMARY:
        if (pCreature->m_pStats->GetCanUseSkill(CSWRules::SKILL_DEMOLITIONS) &&
            IsHostile())
        {
            lstActions.SetSize(nAction + 1);

            lstActions[nAction].m_sName =
                g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRING_DISABLE_MINE);
            lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCTrigger::ActionMenuDisableMine;
#ifdef _XBOX
            lstActions[nAction].m_oidTarget = (unsigned long)this;
#else
            lstActions[nAction].m_oidTarget = m_nId;
#endif
            lstActions[nAction].m_nAction = 1012;
            lstActions[nAction].m_resIcon = "i_disablemine";
        }
        break;
    case TARGET_ACTION_MENU_SKILLS:
        if (pCreature->m_pStats->GetCanUseSkill(CSWRules::SKILL_DEMOLITIONS))
        {
            lstActions.SetSize(nAction + 1);

            lstActions[nAction].m_sName =
                g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRING_RECOVER_MINE);
            lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCTrigger::ActionMenuRecoverMine;
#ifdef _XBOX
            lstActions[nAction].m_oidTarget = (unsigned long)this;
#else
            lstActions[nAction].m_oidTarget = m_nId;
#endif
            lstActions[nAction].m_nAction = 1026;
            lstActions[nAction].m_resIcon = "i_recovermine";
        }
        break;
    case TARGET_ACTION_MENU_MINES:
        {
            int nStrength = GetMineStrengthLevel(GetServerTrigger()->m_nTrapType);
            BOOL bAdded = FALSE;
            if (nStrength >= MINE_STRENGTH_MINOR && nStrength <= MINE_STRENGTH_STRONG &&
                pCreature->m_pStats->HasSpell(0, CSWSpell::FORCE_POWER_DROID_DESTROY))
            {
                bAdded = TRUE;
                GetMineForcePowers(pCreature, CSWSpell::FORCE_POWER_DROID_DESTROY, lstActions);
            }
            if (nStrength >= MINE_STRENGTH_MINOR && nStrength <= MINE_STRENGTH_AVERAGE &&
                !bAdded &&
                pCreature->m_pStats->HasSpell(0, CSWSpell::FORCE_POWER_DROID_DISABLE))
            {
                bAdded = TRUE;
                GetMineForcePowers(pCreature, CSWSpell::FORCE_POWER_DROID_DISABLE, lstActions);
            }
            if (nStrength == MINE_STRENGTH_MINOR && !bAdded &&
                pCreature->m_pStats->HasSpell(0, CSWSpell::FORCE_POWER_DROID_STUN))
            {
                GetMineForcePowers(pCreature, CSWSpell::FORCE_POWER_DROID_STUN, lstActions);
            }
        }
        break;
    }
}
#else
void CSWCTrigger::GetTargetActions(CSWCCreature* pCreature, int nMenu,  // Xbox 0x000B87E0
                                   CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    int nAction = lstActions.num;

    switch (nMenu)
    {
    case TARGET_ACTION_MENU_PRIMARY:
        {
            BOOL bNoActions = TRUE;
            if (pCreature->m_pStats->GetCanUseSkill(CSWRules::SKILL_DEMOLITIONS) &&
                GetServerTrigger()->m_bTrapDisarmable)
            {
                lstActions.SetSize(nAction + 1);

                lstActions[nAction].m_sName =
                    g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRING_RECOVER_MINE);
                lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCTrigger::ActionMenuRecoverMine;
                lstActions[nAction].m_oidTarget = (unsigned long)this;
                lstActions[nAction].m_nAction = 1026;
                lstActions[nAction].m_resIcon = "i_recovermine";
                nAction++;
                bNoActions = FALSE;
            }
            if (pCreature->m_pStats->GetCanUseSkill(CSWRules::SKILL_DEMOLITIONS) &&
                IsHostile())
            {
                lstActions.SetSize(nAction + 1);

                lstActions[nAction].m_sName =
                    g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRING_DISABLE_MINE);
                lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCTrigger::ActionMenuDisableMine;
                lstActions[nAction].m_oidTarget = (unsigned long)this;
                lstActions[nAction].m_nAction = 1012;
                lstActions[nAction].m_resIcon = "i_disablemine";
                nAction++;
            }
            if (bNoActions && nAction == 0)
            {
                lstActions.SetSize(nAction + 1);
                lstActions[nAction].m_sName =
                    g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRING_NO_ACTION);
                lstActions[nAction].m_pfnAction = NULL;
                lstActions[nAction].m_oidTarget = 0;
                lstActions[nAction].m_nAction = CSWGuiInterfaceAction::ACTION_NO_ACTION;
                lstActions[nAction].m_resIcon = "i_noaction";
            }
        }
        break;
    case TARGET_ACTION_MENU_SKILLS:
        if (IsHostile())
        {
            int nStrength = GetMineStrengthLevel(GetServerTrigger()->m_nTrapType);
            BOOL bAdded = FALSE;
            if (nStrength >= MINE_STRENGTH_MINOR && nStrength <= MINE_STRENGTH_STRONG &&
                pCreature->m_pStats->HasSpell(0, CSWSpell::FORCE_POWER_DROID_DESTROY))
            {
                bAdded = TRUE;
                GetMineForcePowers(pCreature, CSWSpell::FORCE_POWER_DROID_DESTROY, lstActions);
            }
            if (nStrength >= MINE_STRENGTH_MINOR && nStrength <= MINE_STRENGTH_AVERAGE &&
                !bAdded &&
                pCreature->m_pStats->HasSpell(0, CSWSpell::FORCE_POWER_DROID_DISABLE))
            {
                bAdded = TRUE;
                GetMineForcePowers(pCreature, CSWSpell::FORCE_POWER_DROID_DISABLE, lstActions);
            }
            if (nStrength == MINE_STRENGTH_MINOR && !bAdded &&
                pCreature->m_pStats->HasSpell(0, CSWSpell::FORCE_POWER_DROID_STUN))
            {
                GetMineForcePowers(pCreature, CSWSpell::FORCE_POWER_DROID_STUN, lstActions);
            }
        }
        break;
    }
}
#endif
// PC 0x006EBB10 GOG 0x006EB7D0 Xbox 0x000B8AF0
void CSWCTrigger::UpdateAreaTransitionDisplay()
{
    CGuiInGame* pGuiInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pGuiInGame == NULL || pPlayer == NULL || !m_bAreaTransition)
    {
        return;
    }

    Vector vHit;
    Vector vDirection;
#ifdef _XBOX
    vDirection = pPlayer->m_vOrientation;
#else
    if (pGuiInGame->m_bCameraRelativeAreaTransition)
    {
        CAurCamera* pCamera = g_pAppManager->GetClientExoApp()->GetModuleCamera();
        vDirection = pCamera->GetOrientation().ydir();
        vDirection.m_fZ = 0.0f;
        vDirection = normalize(vDirection);
    }
    else
    {
        vDirection = pPlayer->m_vOrientation;
    }
#endif

    Vector vStart = pPlayer->m_vPosition;
    Vector vEnd = pPlayer->m_vPosition + vDirection * 8.0f;
    vEnd.m_fZ = 0.0f;
    vStart.m_fZ = 0.0f;
    if (!LineSegmentIntersectTrigger(vStart, vEnd, &vHit))
    {
        return;
    }

    CAurObject* pHead = pPlayer->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE);
    BOOL bVisible = TRUE;
    if (pHead != NULL)
    {
        vHit.m_fZ = vStart.m_fZ = pHead->GetPosition().m_fZ;
    }
    else
    {
        vHit.m_fZ = vStart.m_fZ = pPlayer->m_vPosition.m_fZ + 1.0f;
    }

    CSWCArea* pArea = m_pArea;
    if (pArea != NULL)
    {
        CHitInfo cHitInfo(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
        CAurScene* pScene = pArea->m_pScene;
        CSWSArea* pServerArea = pArea->GetServerArea();
        cHitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
        if (pScene->HitCheck(vStart, vHit, NULL, &cHitInfo) ||
            (pServerArea != NULL &&
             !pServerArea->NoNonWalkPolys(vStart, vHit, vStart.m_fZ,
                                          vStart.m_fZ, 0.0f, OBJECT_INVALID,
                                          NULL, TRUE)))
        {
            bVisible = FALSE;
        }
    }
    if (!bVisible)
    {
        return;
    }

    Vector vToTransition =
        pGuiInGame->GetAreaTranstionPosition() - pPlayer->m_vPosition;
    Vector vToHit = vHit - vStart;
#ifdef _XBOX
    if (pGuiInGame->GetAreaTransitionObject() == OBJECT_INVALID ||
        vToHit * vToHit < vToTransition * vToTransition)
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateAreaTransitionGUI(GetId(), vHit);
    }
#else
    if (pGuiInGame->m_oidAreaTransition == OBJECT_INVALID ||
        vToHit * vToHit < vToTransition * vToTransition)
    {
        pGuiInGame->SetAreaTransition(m_nId, vHit);
    }
#endif
}
// PC 0x006EBE70 GOG 0x006EBB30 Xbox 0x000B8E00
void CSWCTrigger::AIUpdate()
{
    unsigned long nDay;
    unsigned long nTime;
    unsigned long nDeltaDay;
    unsigned long nDeltaTime;

    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    pClient->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    pClient = g_pAppManager->GetClientExoApp();
    pClient->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nLastUpdateDay, m_nLastUpdateTime,
        &nDeltaDay, &nDeltaTime);

    if (m_nFeedbackTime != 0)
    {
        if (m_nFeedbackTime > m_nTimeDelta)
        {
            m_nFeedbackTime -= m_nTimeDelta;
        }
        else
        {
            m_nFeedbackTime = 0;
        }
    }
    m_nTimeDelta = nDeltaTime;

    if (m_bFadeLocked)
    {
        if (m_nRemoveTimer <= m_nTimeDelta)
        {
            CGameObject* pGameObject;
            CGameObjectArray* pObjects =
                g_pAppManager->GetClientExoApp()->GetGameObjectArray();
            if (pObjects->Delete(
                    GetId(), &pGameObject) == CGameObjectArray::SUCCESS &&
                pGameObject != NULL)
            {
                delete this;
            }
        }
        else
        {
            m_nRemoveTimer -= m_nTimeDelta;
        }
    }
    else
    {
        UpdatePosition();
        UpdatePopUpBubble();
        UpdateAreaTransitionDisplay();
        AnimationUpdate();
        g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
        m_nLastUpdateDay = nDay;
        m_nLastUpdateTime = nTime;
    }
}
