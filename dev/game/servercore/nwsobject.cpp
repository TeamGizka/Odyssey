#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "gameobjectarray.h"
#include "nwrules.h"
#include "nwspell.h"
#include "nwsscriptevent.h"
#include "nwportrait.h"
#include "nwseffectlist.h"
#include "swmain.h"
#include "worldtimer.h"
#include "resgff.h"
#include "math3d.h"
#include "nwseffect.h"
#include "twodimarray.h"
#include "twodimarrays.h"
#include "nwfeat.h"
#include "exotlktable.h"
#include "nwitem.h"
#include "nwscript.h"
// PC 0x004F4460 GOG 0x00503C50
CSWSpell* CSWRules::GetSpell(int nSpell)
{
    return m_pSpellArray->GetSpell(nSpell);
}

#include "pathfindinfo.h"
#include "serverexoapp.h"
#include "nwsexpression.h"
#include "nwscombatround.h"
#include "guiingame.h"
#include "nwcmodule.h"
#include "nwcobject.h"
#include "nwmessage.h"
#include "nwsarea.h"
#include "nwscreaturestats.h"
#include "nwsitem.h"
#include "nwsobject.h"
#include "nwsplaceable.h"
#include "nwsplayer.h"
#include "nwsplayerluo.h"
#include "nwsspellimpact.h"
#include "serveraimaster.h"
#include "swparty.h"
#include "clientexoappinternal.h"
#include "nwclass.h"

#define NWSOBJECT_DEBUG 0

const int CSWSObject::ACTION_IN_PROGRESS = 1;
const int CSWSObject::ACTION_COMPLETE = 2;
const int CSWSObject::ACTION_FAILED = 3;
const int CSWSObject::ACTION_IN_DELAY = 4;
const unsigned long CSWSObject::AI_TIME_SLICE = 1000;
// PC 0x004F6080 GOG 0x00505870 Xbox 0x001A43F0
void CSWSDialog::AddPlayer(CSWSDialogPlayer* pPlayer)
{
    if (NWSOBJECT_DEBUG)
    {
        EXOLOG("CSWSDialog::AddPlayer() var type %d\n", CSWSScriptVar().m_nType);
    }
    if (pPlayer != NULL)
        m_lPlayers.AddTail(pPlayer);
}
#include "nwsdialoginl.h"

// PC 0x004F60C0 GOG 0x005058B0 Xbox 0x001A4410
CSWSObjectActionNode::~CSWSObjectActionNode()
{
    int i = 0;

    if (m_nNumParams > 0)
    {
        do
        {
            if (m_pParameter[i] != NULL)
            {
                if (m_anParamType[i] == 4)
                {
                    delete (CExoString*)m_pParameter[i];
                    m_pParameter[i] = NULL;
                }
                else if (m_anParamType[i] == 5 && g_pVirtualMachine != NULL)
                {
                    g_pVirtualMachine->DeleteScriptSituation(m_pParameter[i]);
                    m_pParameter[i] = NULL;
                }
            }
            i++;
        } while (i < m_nNumParams);
    }
}

// Dead code: not in the PC executable
void CSWSObject::SaveVarTable(CResGFF* pRes, CResStruct* pStruct)
{
    m_ScriptVars.SaveVarTable(pRes, pStruct);
    m_lVarTable.SaveVarTable(pRes, pStruct);
}
// PC 0x004F8A10 GOG 0x00508200 Xbox 0x001A6C60
int CSWSObject::SaveObjectState(CResGFF* pRes, CResStruct* pStruct)
{
    SaveEffectList(pRes, pStruct);
    SaveVarTable(pRes, pStruct);
    SaveActionQueue(pRes, pStruct);
    return pRes->WriteFieldBYTE(pStruct, m_bCommandable, "Commandable");
}

// Dead code: not in the PC executable
void CSWSObject::TestActionList()
{
    CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos();
    if (m_lQueuedActions.GetHead() != NULL)
    {
        while (m_lQueuedActions.GetNext(pPos) != NULL)
        {
        }
    }
}
// PC 0x00406590 GOG 0x00406560 Xbox 0x0017C400
unsigned long CSWSObject::GetEffectSpellId()
{
    return CGameEffect::SPELL_ID_INVALID;
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
CScriptLocation::~CScriptLocation()
{
}
// PC 0x004F44A0 GOG 0x00503C90 Xbox 0x001A28B0
CScriptLocation::CScriptLocation()
{
}
// PC 0x004F44C0 GOG 0x00503CB0 Xbox 0x001A28E0
void CScriptLocation::CopyScriptLocation(CScriptLocation* pLocation)
{
    if (pLocation != NULL)
    {
        m_vOrientation = pLocation->m_vOrientation;
        m_vPosition = pLocation->m_vPosition;
    }
}
// PC 0x004F4500 GOG 0x00503CF0 Xbox 0x001A2920
BOOL CScriptLocation::LoadLocation(CResGFF* pRes, CResStruct* pStruct)
{
    int bSuccess;
    Vector vOrientation;
    Vector vPosition;

    vOrientation.m_fX =
        pRes->ReadFieldFLOAT(pStruct, "OrientationX", bSuccess, 0.0f);
    vOrientation.m_fY =
        pRes->ReadFieldFLOAT(pStruct, "OrientationY", bSuccess, 0.0f);
    vOrientation.m_fZ =
        pRes->ReadFieldFLOAT(pStruct, "OrientationZ", bSuccess, 0.0f);
    m_vOrientation = vOrientation;
    vPosition.m_fX = pRes->ReadFieldFLOAT(pStruct, "PositionX", bSuccess, 0.0f);
    vPosition.m_fY = pRes->ReadFieldFLOAT(pStruct, "PositionY", bSuccess, 0.0f);
    vPosition.m_fZ = pRes->ReadFieldFLOAT(pStruct, "PositionZ", bSuccess, 0.0f);
    m_vPosition = vPosition;
    return TRUE;
}
// PC 0x004F45E0 GOG 0x00503DD0 Xbox 0x001A2A00
BOOL CScriptLocation::SaveLocation(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fX, "OrientationX");
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fY, "OrientationY");
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fZ, "OrientationZ");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fX, "PositionX");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fY, "PositionY");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fZ, "PositionZ");
    return TRUE;
}
// PC 0x004F4660 GOG 0x00503E50 Xbox 0x001A2A80
BOOL CLoopingVisualEffect::GetIsBeam(unsigned short nVisualEffectId)
{
    return nVisualEffectId == 2037 || nVisualEffectId == 2038 ||
           nVisualEffectId == 6000 || nVisualEffectId == 2026 ||
           nVisualEffectId == 2027 || nVisualEffectId == 2028 ||
           nVisualEffectId == 2049 || nVisualEffectId == 2050 ||
           nVisualEffectId == 2051 || nVisualEffectId == 2052 ||
           nVisualEffectId == 2053 || nVisualEffectId == 4037 ||
           nVisualEffectId == 2029 || nVisualEffectId == 2061 ||
           nVisualEffectId == 2065 || nVisualEffectId == 2066 ||
           nVisualEffectId == 2068 || nVisualEffectId == 2069;
}
// PC 0x004F46E0 GOG 0x00503ED0 Xbox 0x001A2B00
BOOL CLoopingVisualEffect::GetIsBeam()
{
    return GetIsBeam(m_nVisualEffectId);
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
CScriptTalent::~CScriptTalent()
{
}
// PC 0x004F46F0 GOG 0x00503EE0 Xbox 0x001A2B10
CScriptTalent::CScriptTalent()
{
    m_nID = -1;
    m_nType = -1;
    m_nItemPropertyIndex = -1;
    m_nMultiClass = 0;
    m_oidItem = OBJECT_INVALID;
    m_nCasterLevel = -1;
    m_nMetaType = -1;
}
// PC 0x004F4720 GOG 0x00503F10 Xbox 0x001A2B50
void CScriptTalent::CopyScriptTalent(CScriptTalent* pTalent)
{
    if (pTalent != NULL)
    {
        m_nID = pTalent->m_nID;
        m_nType = pTalent->m_nType;
        m_nMultiClass = pTalent->m_nMultiClass;
        m_oidItem = pTalent->m_oidItem;
        m_nItemPropertyIndex = pTalent->m_nItemPropertyIndex;
        m_nCasterLevel = pTalent->m_nCasterLevel;
        m_nMetaType = pTalent->m_nMetaType;
    }
}
// PC 0x004F4760 GOG 0x00503F50 Xbox 0x001A2B90
BOOL CScriptTalent::SaveTalent(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldINT(pStruct, m_nID, "ID");
    pRes->WriteFieldINT(pStruct, m_nType, "Type");
    pRes->WriteFieldBYTE(pStruct, m_nMultiClass, "MultiClass");
    pRes->WriteFieldDWORD(pStruct, m_oidItem, "Item");
    pRes->WriteFieldINT(pStruct, m_nItemPropertyIndex, "ItemPropertyIndex");
    pRes->WriteFieldBYTE(pStruct, m_nCasterLevel, "CasterLevel");
    pRes->WriteFieldBYTE(pStruct, m_nMetaType, "MetaType");
    return TRUE;
}
// PC 0x004F4800 GOG 0x00503FF0 Xbox 0x001A2C30
BOOL CScriptTalent::LoadTalent(CResGFF* pRes, CResStruct* pStruct)
{
    int bSuccess;

    m_nID = pRes->ReadFieldINT(pStruct, "ID", bSuccess, 0);
    m_nType = pRes->ReadFieldINT(pStruct, "Type", bSuccess, 0);
    m_nMultiClass = pRes->ReadFieldBYTE(pStruct, "MultiClass", bSuccess, 0);
    m_oidItem = pRes->ReadFieldDWORD(pStruct, "Item", bSuccess, 0);
    m_nItemPropertyIndex =
        pRes->ReadFieldINT(pStruct, "ItemPropertyIndex", bSuccess, 0);
    m_nCasterLevel = pRes->ReadFieldBYTE(pStruct, "CasterLevel", bSuccess, 0);
    m_nMetaType = pRes->ReadFieldBYTE(pStruct, "MetaType", bSuccess, 0);
    return TRUE;
}
// PC 0x004F48C0 GOG 0x005040B0 Xbox 0x001A2CF0
BOOL CScriptTalent::Equals(CScriptTalent* pTalent)
{
    return m_nType == pTalent->m_nType && m_nID == pTalent->m_nID &&
           m_nMultiClass == pTalent->m_nMultiClass &&
           m_oidItem == pTalent->m_oidItem &&
           m_nItemPropertyIndex == pTalent->m_nItemPropertyIndex &&
           m_nCasterLevel == pTalent->m_nCasterLevel &&
           m_nMetaType == pTalent->m_nMetaType;
}
// PC 0x004F4910 GOG 0x00504100 Xbox 0x001A2D40
CSWSObjectActionNode::CSWSObjectActionNode()
{
    for (int i = 0; i < 13; i++)
    {
        m_anParamType[i] = 0;
        m_pParameter[i] = NULL;
    }
    m_nNumParams = 0;
}
// PC 0x004F4940 GOG 0x00504130 Xbox 0x001A2D70
void CSWSObject::AddActionNodeParameter(CSWSObjectActionNode* pNode,
                                        unsigned long nIndex,
                                        unsigned long nType, void* pData)
{
    pNode->m_nNumParams = nIndex + 1;
    if (nIndex >= CSWSObjectActionNode::MAX_ACTION_PARAMETERS)
    {
        return;
    }

    pNode->m_anParamType[nIndex] = nType;
    if (nType == ACTION_PARAM_INTEGER)
    {
        pNode->m_pParameter[nIndex] = (void*)*(int*)pData;
    }
    if (nType == ACTION_PARAM_FLOAT)
    {
        *(float*)&pNode->m_pParameter[nIndex] = *(float*)pData;
    }
    if (nType == ACTION_PARAM_STRING)
    {
        CExoString* pString = new CExoString;

        pNode->m_pParameter[nIndex] = pString;
        *pString = *(CExoString*)pData;
    }
    if (nType == ACTION_PARAM_OBJECT)
    {
        pNode->m_pParameter[nIndex] = (void*)*(unsigned long*)pData;
    }
    if (nType == ACTION_PARAM_SCRIPT_SITUATION)
    {
        pNode->m_pParameter[nIndex] = pData;
    }
}
// PC 0x004F4A30 GOG 0x00504220 Xbox 0x001A2E20
void CSWSObject::SetPortraitId(unsigned short nPortraitId)
{
    CExoString sPrefix("po_");

    if (nPortraitId >= PORTRAIT_ID_FIRST_RESERVED)
    {
        CResRef cPortrait("");
        SetPortrait(cPortrait);
    }
    else
    {
        CExoString sResRef;

        {
            CExoString sColumn("BaseResRef");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pPortraits = p2DArrays->m_pPortrait;
            pPortraits->GetCExoStringEntry(
                nPortraitId, sColumn, &sResRef);
        }
        sResRef = sPrefix + sResRef;
        {
            CResRef cPortrait((char*)sResRef.CStr());
            SetPortrait(cPortrait);
        }
    }

    m_nPortraitId = nPortraitId;
}
// PC 0x004F4B70 GOG 0x00504360 Xbox 0x001A2F20
BOOL CSWSObject::AnimationStationary(unsigned short nAnimation)
{
    return nAnimation != 10002 && nAnimation != 10003 && nAnimation != 10004 &&
           nAnimation != 10078 && nAnimation != 10079 && nAnimation != 10085 &&
           nAnimation != 10084 && nAnimation != 10087 && nAnimation != 10086 &&
           nAnimation != 10093 && nAnimation != 10094 && nAnimation != 10133;
}
// PC 0x004F4BD0 GOG 0x005043C0 Xbox 0x001A2F80
short CSWSObject::GetCurrentHitPoints(BOOL bBaseOnly)
{
    if (bBaseOnly == TRUE)
    {
        return m_nCurrentHitPoints;
    }
    return m_nCurrentHitPoints + m_nTemporaryHitPoints;
}
// PC 0x004F4BF0 GOG 0x005043E0 Xbox 0x001A2FA0
char CSWSObject::GetDamageImmunity(unsigned char nType)
{
    return max(-100, min(m_pDamageImmunity[nType], 100));
}
// PC 0x004F4C30 GOG 0x00504420 Xbox 0x001A2FE0
void CSWSObject::SetDamageImmunity(unsigned short nFlags, char nValue)
{
    if (nValue < -100)
    {
        nValue = -100;
    }
    else if (nValue > 100)
    {
        nValue = 100;
    }

    for (int i = 0; i < 15; i++)
    {
        if ((nFlags >> i) & 1)
        {
            m_pDamageImmunity[i] = nValue;
            return;
        }
    }
}
// PC 0x004F4C80 GOG 0x00504470 Xbox 0x001A3030
int CSWSObject::GetDamageImmunityByFlags(unsigned short nFlags)
{
    short nImmunity = 0;

    for (int i = 0; i < 15; i++)
    {
        if ((nFlags >> i) & 1)
        {
            if (nImmunity == 0)
            {
                nImmunity = GetDamageImmunity(i);
            }
            else if (GetDamageImmunity(i) < nImmunity)
            {
                nImmunity = GetDamageImmunity(i);
            }
        }
    }

    if (nImmunity < 100)
    {
        int nResult = nImmunity;
        if (nResult < -100)
        {
            return -100;
        }
        return nResult;
    }
    return 100;
}
// PC 0x004F4CF0 GOG 0x005044E0 Xbox 0x001A30A0
int CSWSObject::GetLastDamageAmountByFlags(int nFlags)
{
    for (int i = 0; i < 15; i++)
    {
        if ((1 << i) == nFlags)
        {
            return m_pLastDamageAmounts[i];
        }
    }
    return 0;
}
// PC 0x004F4D30 GOG 0x00504520 Xbox 0x001A30E0
unsigned char CSWSObject::GetDamageLevel()
{
    float fHitPointRatio;

    if (AsSWSCreature() != NULL)
    {
        fHitPointRatio =
            (float)((CSWSObject*)AsSWSCreature())->GetCurrentHitPoints(0) /
            (float)((CSWSObject*)AsSWSCreature())->GetMaxHitPoints(1);
    }
    else
    {
        fHitPointRatio = (float)GetCurrentHitPoints(FALSE) /
                        (float)GetMaxHitPoints(TRUE);
    }

    if (fHitPointRatio >= 0.95f)
    {
        return DAMAGE_LEVEL_UNINJURED;
    }
    else if (fHitPointRatio >= 0.75f)
    {
        return DAMAGE_LEVEL_SLIGHTLY_INJURED;
    }
    else if (fHitPointRatio >= 0.5f)
    {
        return DAMAGE_LEVEL_INJURED;
    }
    else if (fHitPointRatio >= 0.25f)
    {
        return DAMAGE_LEVEL_BADLY_INJURED;
    }
    else if (fHitPointRatio <= 0.0f)
    {
        return DAMAGE_LEVEL_DEAD;
    }
    return DAMAGE_LEVEL_NEAR_DEATH;
}

// PC 0x004F8A70 GOG 0x00508260 Xbox 0x001A6CC0
void CSWSObject::LoadActionQueue(CResGFF* pRes, CResStruct* pStruct)
{
    CResList ActionList;
    if (pRes->GetList(&ActionList, pStruct, "ActionList"))
    {
        for (unsigned int nAction = 0; nAction < pRes->GetListCount(&ActionList); nAction++)
        {
            CResStruct ActionStruct;
            if (pRes->GetListElement(&ActionStruct, &ActionList, nAction))
            {

                void* apParam[CSWSObjectActionNode::MAX_ACTION_PARAMETERS];
                unsigned long anParamType[CSWSObjectActionNode::MAX_ACTION_PARAMETERS];
                unsigned long anAllocatedType[CSWSObjectActionNode::MAX_ACTION_PARAMETERS];
                for (unsigned int i = 0; i < CSWSObjectActionNode::MAX_ACTION_PARAMETERS; i++)
                    apParam[i] = NULL;
                for (unsigned int i = 0; i < CSWSObjectActionNode::MAX_ACTION_PARAMETERS; i++)
                    anParamType[i] = 0;

                BOOL bSuccess;
                unsigned long nActionId = pRes->ReadFieldDWORD(&ActionStruct, "ActionId", bSuccess, 0);
                unsigned short nGroupActionId = pRes->ReadFieldWORD(&ActionStruct, "GroupActionId", bSuccess, 0);
                unsigned short nNumParams = pRes->ReadFieldWORD(&ActionStruct, "NumParams", bSuccess, 0);
                if (nNumParams > 0)
                {
                    CResList ParameterList;
                    pRes->GetList(&ParameterList, &ActionStruct, "Paramaters");
                    for (unsigned int i = 0; i < nNumParams; i++)
                    {
                        CResStruct ParameterStruct;
                        pRes->GetListElement(&ParameterStruct, &ParameterList, i);
                        anParamType[i] = pRes->ReadFieldDWORD(&ParameterStruct, "Type", bSuccess, 0);
                        switch (anParamType[i])
                        {
                        case ACTION_PARAM_INTEGER:
                        {
                            int* pnValue = new int;
                            *pnValue = pRes->ReadFieldINT(&ParameterStruct, "Value", bSuccess, 0);
                            apParam[i] = pnValue;
                            anAllocatedType[i] = ACTION_PARAM_INTEGER;
                            break;
                        }
                        case ACTION_PARAM_FLOAT:
                        {
                            float* pfValue = new float;
                            *pfValue = pRes->ReadFieldFLOAT(&ParameterStruct, "Value", bSuccess, 0.0f);
                            apParam[i] = pfValue;
                            anAllocatedType[i] = ACTION_PARAM_FLOAT;
                            break;
                        }
                        case ACTION_PARAM_STRING:
                        {
                            CExoString* psValue = new CExoString;
                            *psValue = pRes->ReadFieldCExoString(&ParameterStruct, "Value", bSuccess, "");
                            apParam[i] = psValue;
                            anAllocatedType[i] = ACTION_PARAM_STRING;
                            break;
                        }
                        case ACTION_PARAM_OBJECT:
                        {
                            unsigned long* pnValue = new unsigned long;
                            *pnValue = pRes->ReadFieldDWORD(&ParameterStruct, "Value", bSuccess, 0);
                            apParam[i] = pnValue;
                            anAllocatedType[i] = ACTION_PARAM_OBJECT;
                            break;
                        }
                        case ACTION_PARAM_SCRIPT_SITUATION:
                        {
                            CResStruct ScriptStruct;
                            pRes->GetStructFromStruct(&ScriptStruct, &ParameterStruct, "Value");
                            void* pScript;
                            g_pVirtualMachine->LoadScriptSituation(&pScript, pRes, &ScriptStruct);
                            apParam[i] = pScript;
                            anAllocatedType[i] = ACTION_PARAM_SCRIPT_SITUATION;
                            break;
                        }
                        }
                    }
                }
                AddAction(nActionId, nGroupActionId,
                          anParamType[0], apParam[0], anParamType[1], apParam[1],
                          anParamType[2], apParam[2], anParamType[3], apParam[3],
                          anParamType[4], apParam[4], anParamType[5], apParam[5],
                          anParamType[6], apParam[6], anParamType[7], apParam[7],
                          anParamType[8], apParam[8], anParamType[9], apParam[9],
                          anParamType[10], apParam[10], anParamType[11], apParam[11],
                          anParamType[12], apParam[12]);
                for (unsigned int i = 0; i < nNumParams; i++)
                {
                    switch (anAllocatedType[i])
                    {
                    case ACTION_PARAM_INTEGER:
                        delete (int*)apParam[i];
                        break;
                    case ACTION_PARAM_FLOAT:
                        delete (float*)apParam[i];
                        break;
                    case ACTION_PARAM_STRING:
                        delete (CExoString*)apParam[i];
                        break;
                    case ACTION_PARAM_OBJECT:
                        delete (unsigned long*)apParam[i];
                        break;
                    }
                }
            }
        }
    }
}
// PC 0x004F8F20 GOG 0x00508710 Xbox 0x001A7170
int CSWSObject::DoDamageImmunity(CSWSCreature* pAttacker, int nDamage,
                                unsigned short nDamageFlags,
                                BOOL bSuppressFeedback, BOOL bAttackDamage)
{
    int nImmunity = (char)GetDamageImmunityByFlags(nDamageFlags);
    int nRemainingDamage;
    if (nImmunity > 0)
        nRemainingDamage = nDamage - max(1, nDamage * nImmunity / 100);
    else
        nRemainingDamage = nDamage - nDamage * nImmunity / 100;

    if (!bSuppressFeedback && nImmunity > 0)
    {
        if (bAttackDamage == TRUE && pAttacker != NULL)
        {
            CSWCCMessageData* pData = new CSWCCMessageData;
            pData->SetInteger(0, CSWSCreature::FEEDBACK_DAMAGE_IMMUNITY);
            pData->SetInteger(1, nDamage - nRemainingDamage);
            pData->SetInteger(2, nDamageFlags);
            pData->SetObjectID(0, m_nId);
            CSWSCombatAttackData* pAttack =
                pAttacker->m_pcCombatRound->GetAttack(
                    pAttacker->m_pcCombatRound->m_nCurrentAttack);
            pAttack->m_alstPendingFeedback.Add(pData);
        }
        else
        {
            CSWCCMessageData* pData = new CSWCCMessageData;
            CSWCCMessageData* pAttackerData = new CSWCCMessageData;
            pData->SetInteger(0, CSWSCreature::FEEDBACK_DAMAGE_IMMUNITY);
            pData->SetInteger(1, nDamage - nRemainingDamage);
            pData->SetInteger(2, nDamageFlags);
            pData->SetObjectID(0, m_nId);
            pData->CopyTo(pAttackerData);
            if (AsSWSCreature() != NULL)
                AsSWSCreature()->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_DAMAGE_IMMUNITY, pData);
            else
                delete pData;
            if (pAttacker != NULL)
                pAttacker->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_DAMAGE_IMMUNITY, pAttackerData);
            else
                delete pAttackerData;
        }
    }
    return nRemainingDamage;
}
// PC 0x004F9150 GOG 0x00508940 Xbox 0x001A7340
void CSWSObject::AddLoopingVisualEffect(unsigned short nVisualEffectId,
                                        OBJECT_ID oidCreator,
                                        unsigned char nBeamFlag)
{
    CLoopingVisualEffect* pEffect = new CLoopingVisualEffect;

    pEffect->m_nVisualEffectId = nVisualEffectId;
    pEffect->m_oidCreator = oidCreator;
    pEffect->m_nBeamFlag = nBeamFlag;
    m_lstLoopingVisualEffects.Add(pEffect);
}
// PC 0x004F91B0 GOG 0x005089A0 Xbox 0x001A73A0
void CSWSObject::RemoveEffectTarget(OBJECT_ID oidTarget)
{
    if (NWSOBJECT_DEBUG)
    {
        EXOLOG("CSWSObject::RemoveEffectTarget() spell effect applied %d\n", HasSpellEffectApplied(0));
    }
    CGameObject* pTarget =
        g_pAppManager->m_pServerExoApp->GetGameObject(oidTarget);

    if (pTarget != NULL && pTarget->AsSWSObject() != NULL &&
        m_lstEffectTargets.num > 0)
    {
        CExoArrayList<CGameEffect*>* pEffects =
            &pTarget->AsSWSObject()->m_appliedEffects;
        unsigned long nEffects = pEffects->num;
        BOOL bFound = FALSE;

        for (unsigned long i = 0; i < nEffects && !bFound; i++)
        {
            if ((*pEffects)[i]->m_oidCreator == m_nId)
            {
                bFound = TRUE;
            }
        }
        if (!bFound && m_lstEffectTargets.Contains(oidTarget))
        {
            m_lstEffectTargets.Remove(oidTarget);
        }
    }
}
// PC 0x004F9250 GOG 0x00508A40 Xbox 0x001A7440
BOOL CSWSObject::StartDialog(OBJECT_ID oidTarget,
                             const CExoString& sDialogResRef,
                             int nConversationType)
{
    CGameObject* pTarget = NULL;
    OBJECT_ID oidPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
    CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPlayer);
    g_pAppManager->GetClientExoApp()->SetDialogSent(FALSE);
    g_pAppManager->GetClientExoApp()->SetDialogModelsSent(FALSE);

    if (m_pDialog == NULL)
    {
        m_nDialogDelayCalendar = 0;
        m_nDialogDelayTimeOfDay = 0;
        m_nDialogStartDay = 0;
        m_nDialogStartTime = 0;
        m_bDialogStored = FALSE;
        m_bDialogPaused = FALSE;
        m_bNewDialog = TRUE;
        m_nCameraAngle = 0;
        m_nCameraId = 0;
        m_nCameraAnimState = 0;
        m_nCameraTimeStamp = 0;

        {
            CResRef cDialogResRef;
            if (sDialogResRef == "")
            {
                cDialogResRef = GetDialogResref();
            }
            else
            {
                cDialogResRef = sDialogResRef;
            }
            if (cDialogResRef == "")
                return FALSE;

            CResGFF* pGFF = new CResGFF(RESTYPE_DLG, "DLG ", cDialogResRef);
            if (!pGFF->m_bLoaded)
            {
                delete pGFF;
                return FALSE;
            }
            m_pDialog = new CSWSDialog;
            if (!m_pDialog->LoadDialog(pGFF, TRUE))
            {
                delete m_pDialog;
                m_pDialog = NULL;
                delete pGFF;
                return FALSE;
            }
            delete pGFF;
            CSWSDialog* pDialog = m_pDialog;
            pDialog->m_nConversationType = nConversationType;
            g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(1);
            CExoString sDialog;
            cDialogResRef.CopyToString(sDialog);
        }
        if (g_pAppManager->GetClientExoApp()->m_pcExoAppInternal->m_pClientOptions->m_nCameraMode ==
            CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED)
        {
            g_bShowIndicator = TRUE;
            g_pAppManager->GetClientExoApp()->GetModule()->RestoreCamera();
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
        }
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidTarget, &pTarget) != CGameObjectArray::SUCCESS)
            return FALSE;

        int nGender = CTlkTable::GENDER_MALE;
        OBJECT_ID oidPC = pPlayer->m_oidPCObject;
        CGameObject* pPlayerObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidPC);
        if (pPlayerObject != NULL && pPlayerObject->AsSWSCreature() != NULL)
            nGender = pPlayerObject->AsSWSCreature()->GetGender();

        CSWSObject* pTargetObject = (CSWSObject*)pTarget;
        CSWSDialogPlayer* pDialogPlayer = new CSWSDialogPlayer;
        pDialogPlayer->m_nPlayerId = pPlayer->m_nPlayerId;
        pDialogPlayer->m_oidPlayer = oidTarget;
        pDialogPlayer->m_nGender = nGender;
        m_pDialog->AddPlayer(pDialogPlayer);
        m_pDialog->m_oidLastObject = oidTarget;
        m_pDialog->m_nCurrentPlayerGender = nGender;
        pTargetObject->SetDialogOwner(GetId());
        if (pTargetObject->AsSWSCreature() != NULL)
        {
            pTargetObject->AsSWSCreature()->ActionManager(CSWSCreature::ACTION_MANAGER_DIALOG);
            pTargetObject->AsSWSCreature()->SetActivity(CSWSCreature::ACTIVITY_DIALOG, TRUE, 0);
        }
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_oidCameraAnimationObject = GetId();
        SetDialogOwner(GetId());
        m_nWaitFlags = 0;
        if (AsSWSCreature() != NULL)
        {
            AsSWSCreature()->ActionManager(CSWSCreature::ACTION_MANAGER_DIALOG);
            AsSWSCreature()->SetActivity(CSWSCreature::ACTIVITY_DIALOG, TRUE, 0);
        }
        m_pDialog->SetDialogOwner(this);
        BOOL bResult = SendDialogEntry(m_pDialog->GetStartEntry(this));
        g_pAppManager->GetClientExoApp()->GetInGameGui()->HideContainerGui();
        if (bResult)
        {
            g_pAppManager->GetClientExoApp()->ClearEnemySighted();
        }
        else
        {
            if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bHoldWorldFadeInForDialog)
            {
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bHoldWorldFadeInForDialog = FALSE;
                g_pAppManager->GetClientExoApp()->GetInGameGui()->StartGlobalFade(
                    1, 0.0f, 1.0f, Vector());
            }
            g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(0);
        }
        return bResult;
    }
    if (m_bDialogEnded)
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(0);
    return TRUE;
}
// PC 0x004F96B0 GOG 0x00508EA0 Xbox 0x001A7870
void CSWSObject::SetListenExpression(const CExoString& sPattern, int nNumber)
{
    CSWSExpression* pExpression = GetListenExpressionObj(nNumber);

    if (pExpression == NULL)
    {
        pExpression = new CSWSExpression;
        pExpression->m_nId = nNumber;
        m_lstExpressions.Add(pExpression);
    }
    pExpression->ParseString(sPattern);
}
// PC 0x004F9770 GOG 0x00508F60 Xbox 0x001A78F0
void CSWSObject::AddMatchedExpressionString(const CExoString& sString)
{
    CExoString* pString = new CExoString(sString);

    m_aExpressionStrings.Add(pString);
}
// PC 0x004F9810 GOG 0x00509000 Xbox 0x001A7960
void CSWSObject::ClearMatchedExpressionStrings()
{
    for (int i = 0; i < m_aExpressionStrings.num; i++)
    {
        CExoString* pString = m_aExpressionStrings[i];

        if (pString != NULL)
        {
            delete pString;
            m_aExpressionStrings[i] = NULL;
        }
    }

    m_aExpressionStrings.SetSize(0);
}
// PC 0x004F9880 GOG 0x00509070 Xbox 0x001A79D0
BOOL CSWSObject::AddOpenDoorAction(OBJECT_ID oidDoor, BOOL bSuccess)
{
    if (!m_bCommandable)
    {
        return FALSE;
    }

    AddAction(0x14, 0xffff, ACTION_PARAM_OBJECT, &oidDoor, ACTION_PARAM_INTEGER, &bSuccess, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
              0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x004F98E0 GOG 0x005090D0 Xbox 0x001A7AB0
BOOL CSWSObject::AddCloseDoorAction(OBJECT_ID oidDoor, BOOL bSuccess)
{
    if (!m_bCommandable)
    {
        return FALSE;
    }

    AddAction(0x15, 0xffff, ACTION_PARAM_OBJECT, &oidDoor, ACTION_PARAM_INTEGER, &bSuccess, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
              0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x004F9940 GOG 0x00509130 Xbox 0x001A7B90
BOOL CSWSObject::AddUnlockObjectAction(OBJECT_ID oidObject,
                                       OBJECT_ID oidKey, int bInstant)
{
    if (AsSWSCreature() != NULL)
    {
        CSWSCreatureStats* pStats = AsSWSCreature()->m_pStats;

        if (!pStats->GetCanUseSkill(CSWRules::SKILL_SECURITY))
        {
            AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_CANNOT_USE_SKILL, NULL);
            return FALSE;
        }
    }

    if (!m_bCommandable)
    {
        return FALSE;
    }

    AddAction(0x26, 0xffff, ACTION_PARAM_OBJECT, &oidObject, ACTION_PARAM_OBJECT, &oidKey, ACTION_PARAM_INTEGER, &bInstant, 0, NULL, 0, NULL,
              0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x004F99E0 GOG 0x005091D0 Xbox 0x001A7CC0
BOOL CSWSObject::AddLockObjectAction(OBJECT_ID oidObject)
{
    if (AsSWSCreature() != NULL)
    {
        CSWSCreatureStats* pStats = AsSWSCreature()->m_pStats;

        if (!pStats->GetCanUseSkill(CSWRules::SKILL_SECURITY))
        {
            return FALSE;
        }
    }

    if (!m_bCommandable)
    {
        return FALSE;
    }

    AddAction(0x27, 0xffff, ACTION_PARAM_OBJECT, &oidObject, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
              0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x004F9A70 GOG 0x00509260 Xbox 0x001A7DB0
BOOL CSWSObject::AddDoorSaberAction(OBJECT_ID oidDoor)
{
    if (!m_bCommandable)
    {
        return FALSE;
    }

    AddAction(ACTION_DOOR_SABER, 0xffff, ACTION_PARAM_OBJECT, &oidDoor, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
              0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x004F9AD0 GOG 0x005092C0 Xbox 0x001A7E80
BOOL CSWSObject::AddSwitchWeaponsAction(BOOL bInstant)
{
    if (!m_bCommandable)
    {
        return FALSE;
    }

    CSWSCreature* pCreature = AsSWSCreature();
    if (pCreature == NULL)
    {
        return FALSE;
    }

    if (!bInstant)
    {
        if (pCreature->m_bCombatState != TRUE &&
            !pCreature->m_pcCombatRound->GetActionPending())
        {
            pCreature->ActionManager(4);
        }
        if (pCreature->m_lQueuedActions.GetHead() != NULL)
        {
            pCreature->m_pcCombatRound->AddSwitchWeaponsAction();
            if (GetNodeById(ACTION_COMBAT) == NULL)
            {
                BOOL bCombat = TRUE;
                AddAction(ACTION_COMBAT, ACTION_GROUP_NEW, ACTION_PARAM_INTEGER, &bCombat, 0, NULL,
                          0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                          0, NULL, 0, NULL);
            }
            return TRUE;
        }
        ClearAllActions(TRUE);
        AddAction(ACTION_SWITCH_WEAPONS, ACTION_GROUP_NEW, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                  0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        return TRUE;
    }

    ClearAllActions(TRUE);
    AddAction(ACTION_SWITCH_WEAPONS, ACTION_GROUP_NEW, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
              0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x004F9BF0 GOG 0x005093E0 Xbox 0x001A8110
CSWSObject::CSWSObject(unsigned char nObjectType, OBJECT_ID oidObject,
                       BOOL bCharacterObject)
    : CGameObject(nObjectType, oidObject)
{
    SetPosition(Vector(0.0f, 0.0f, 0.0f), TRUE, FALSE, FALSE);
    SetOrientation(Vector(1.0f, 0.0f, 0.0f));
    m_nAnimation = ANIMATION_IDLE;
    m_nStartActionCalendarDay = 0;
    m_nStartActionTimeOfDay = 0;
    m_fMovementRate = 1.0f;
    m_nCurrentActionState = 0;

    CServerExoApp* pServerApp = g_pAppManager->m_pServerExoApp;
    if (oidObject == OBJECT_INVALID)
        pServerApp->GetObjectArray()->AddInternalObject(m_nId, this, bCharacterObject);
    else
        pServerApp->GetObjectArray()->AddObjectAtPos(m_nId, this);

    m_nCurrentHitPoints = 1;
    m_nMaxHitPoints = 1;
    m_nTemporaryHitPoints = 0;
    m_pDialog = NULL;
    m_oidDialogOwner = CGameObjectArray::INVALIDOBJID;
    m_oidArea = CGameObjectArray::INVALIDOBJID;
    m_bDialogPaused = FALSE;
    m_nDialogAnimation = ANIMATION_COMBAT_READY;
    m_nWaitFlags = 0;
    m_bCommandable = TRUE;
    m_bListening = FALSE;
    m_sTag = "";
    m_bDestroyable = TRUE;
    m_bRaiseable = TRUE;
    m_nSavedAILevel = -1;
    m_nLastSpellCastMetaType = -1;
    m_nLastSpellCastMultiClass = -1;
    m_bDeadSelectable = FALSE;
    m_fAnimSpeed = 1.0f;
    m_nAILevel = -1;
    m_oidLastSpeaker = OBJECT_INVALID;
    m_oidDialogOwner = OBJECT_INVALID;
    m_oidLastHostileActor = OBJECT_INVALID;
    m_oidLastDamager = OBJECT_INVALID;
    m_oidLastAttacker = OBJECT_INVALID;
    m_oidLastKiller = OBJECT_INVALID;
    m_oidLastDisturbed = OBJECT_INVALID;
    m_bLastSpellCastSpontaneous = FALSE;
    m_nLastSpellId = -1;
    m_nLastSpellLevel = 0;
    m_oidLastSpellTarget = OBJECT_INVALID;
    m_vLastSpellTarget = Vector(0.0f, 0.0f, 0.0f);
    m_bLastSpellCast = FALSE;
    m_nLastSpellCastAtMeId = -1;
    m_bLastSpellCastAtMeHarmful = FALSE;
    m_oidLastSpellCaster = OBJECT_INVALID;
    m_nLastSpellForcePointCost = 0;
    m_oidInventoryDisturbItem = OBJECT_INVALID;
    m_nInventoryDisturbType = 0;
    m_nSavingThrowSpellId = -1;
    m_pDamageImmunity = new char[LAST_DAMAGE_TYPE_COUNT];
    for (int i = 0; i < LAST_DAMAGE_TYPE_COUNT; i++)
        m_pDamageImmunity[i] = 0;
    m_pLastDamageAmounts = new int[LAST_DAMAGE_TYPE_COUNT];
    for (int j = 0; j < LAST_DAMAGE_TYPE_COUNT; j++)
        m_pLastDamageAmounts[j] = -1;
    m_nAttackType = 0;
    m_nAttackMode = 0;
    m_oidLastWeaponAttackedWith = OBJECT_INVALID;
    m_bPlotObject = FALSE;
    m_nNextGroupId = 0;
    m_nLastGroupId = 0;
    m_pCurrentActionNode = NULL;
    m_nEffectIterator = 0;
    m_bApplyingPostProcessEffects = FALSE;
    m_bPendingEffectRemoval = FALSE;
    m_nPortraitId = 0xFFFF;
    m_bOpenDoorAnimationPlayed = FALSE;
    m_nDialogReplyState = 0;
    m_nClientState = 0;
    m_aDirtyFlags[0] = 0;
    m_bNotBlastable = FALSE;
    m_bMin1HP = FALSE;
    m_bDeleteNoFade = FALSE;
    m_bKeepCorpse = FALSE;
    m_nFadeOutTime = 0;
    m_bNewDialog = FALSE;
    m_bDialogEnded = FALSE;
    m_nDialogStartDay = 0;
    m_nDialogStartTime = 0;
    m_nCameraAnimState = 0;
    m_nCameraAngle = 0;
    m_nCameraId = 0;
    m_bPartyInteract = FALSE;
    m_bDialogFaceSpeaker = TRUE;
    m_bHologram = FALSE;
    m_nMultiplierSet = 3;
    m_nPCLevelAtSpawn = 0;
    m_bWillNotRender = FALSE;
    m_bConfused = FALSE;
    m_pClientObject = NULL;
    m_bDialogSoundStopped = FALSE;
    pServerApp = g_pAppManager->m_pServerExoApp;
    pServerApp->GetWorldTimer()->GetWorldTime(&m_nLastAnimationCalendarDay, &m_nLastAnimationTimeOfDay);
    m_bForceAlwaysUpdate = FALSE;
}

// Dead code: not in the PC executable
void CSWSObject::CopyScriptVars(CSWSScriptVarTable* pVarTable)
{
    CExoString sName;
    CExoString sValue;
    CScriptLocation lLocation;

    for (int i = 0; i < pVarTable->num; i++)
    {
        sName = (*pVarTable)[i].m_sName;
        switch ((*pVarTable)[i].m_nType)
        {
        case SCRIPTVAR_TYPE_FLOAT:
            m_ScriptVars.SetFloat(sName, pVarTable->GetFloat(sName));
            break;
        case SCRIPTVAR_TYPE_INT:
            m_ScriptVars.SetInt(sName, pVarTable->GetInt(sName), TRUE);
            break;
        case SCRIPTVAR_TYPE_LOCATION:
            lLocation = pVarTable->GetLocation(sName);
            m_ScriptVars.SetLocation(sName, lLocation);
            break;
        case SCRIPTVAR_TYPE_OBJECT:
            m_ScriptVars.SetObject(sName, pVarTable->GetObject(sName));
            break;
        case SCRIPTVAR_TYPE_STRING:
            sValue = pVarTable->GetString(sName);
            m_ScriptVars.SetString(sName, sValue);
            break;
        }
    }
}
// PC 0x004FA1A0 GOG 0x00509990 Xbox 0x001A8690
CSWSObject::~CSWSObject()
{
    if (m_pDialog != NULL)
    {
        delete m_pDialog;
        m_pDialog = NULL;
    }

    for (int i = 0; i < m_lstExpressions.num; i++)
        delete m_lstExpressions[i];

    ClearMatchedExpressionStrings();
    CServerExoApp* pServerApp = g_pAppManager->m_pServerExoApp;
    pServerApp->GetObjectArray()->Delete(m_nId);

    int nEffects = m_appliedEffects.num;
    for (int j = nEffects - 1; j >= 0; j--)
        delete m_appliedEffects[j];
    m_appliedEffects.SetSize(0);

    if (m_pDamageImmunity != NULL)
    {
        delete m_pDamageImmunity;
        m_pDamageImmunity = NULL;
    }
    if (m_pLastDamageAmounts != NULL)
    {
        delete m_pLastDamageAmounts;
        m_pLastDamageAmounts = NULL;
    }

    while (!m_lQueuedActions.IsEmpty())
        delete m_lQueuedActions.RemoveHead();

    if (m_pClientObject != NULL)
    {
        m_pClientObject->DetachFromServerObject();
        m_pClientObject = NULL;
    }
}
// PC 0x004FA400 GOG 0x00509BF0 Xbox 0x001A8880
void CSWSObject::LoadListenData(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cExpressionList;
    CResStruct cExpressionStruct;
    BOOL bSuccess;
    CExoString sPattern;

    if (pRes->GetList(&cExpressionList, pStruct, "ExpressionList"))
    {
        for (unsigned long i = 0; i < pRes->GetListCount(&cExpressionList); i++)
        {
            pRes->GetListElement(&cExpressionStruct, &cExpressionList, i);
            int nId = pRes->ReadFieldINT(&cExpressionStruct, "ExpressionId",
                                         bSuccess, 0);
            sPattern = pRes->ReadFieldCExoString(
                &cExpressionStruct, "ExpressionString", bSuccess, "");
            SetListenExpression(sPattern, nId);
        }
    }
}
// PC 0x004FA540 GOG 0x00509D30 Xbox 0x001A8980
void CSWSObject::RemoveEffect(CGameEffect* pEffect)
{
    CServerAIMaster* pAIMaster =
        g_pAppManager->m_pServerExoApp->GetServerAIMaster();
    if (pAIMaster->OnEffectRemoved(this, pEffect) ==
        CSWSEffectListHandler::DELETE_EFFECT)
    {
        m_appliedEffects.DelIndex(m_appliedEffects.IndexOf(pEffect));

        CGameObject* pCreator =
            g_pAppManager->m_pServerExoApp->GetGameObject(pEffect->m_oidCreator);
        if (pCreator != NULL && pCreator->AsSWSObject() != NULL)
        {
            OBJECT_ID oidTarget = m_nId;
            pCreator->AsSWSObject()->RemoveEffectTarget(oidTarget);
        }
        if (m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
        {
            UpdateAttributesOnEffect(pEffect);
        }
        delete pEffect;
        if (m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
        {
            UpdateEffectPtrs();
        }
    }
}
// PC 0x004FA960 GOG 0x0050A150 Xbox 0x001A8DA0
int CSWSObject::DoDamageReduction(CSWSCreature* pAttacker, int nDamage,
                                 unsigned char nDamagePower,
                                 BOOL bSuppressFeedback, BOOL bAttackDamage)
{
    int nReductionPower = 0;
    int nReduction = 0;
    int nEffectIndex = 0;
    int nStart;
    if (AsSWSCreature() != NULL)
    {
        CSWSCreatureStats* pStats = AsSWSCreature()->m_pStats;
        nStart = pStats->m_nDamageReductionPtr;
    }
    else
        nStart = 0;
    BOOL bFound = FALSE;

    if (m_appliedEffects.num > 0)
    {
        for (int i = nStart; i < m_appliedEffects.num; i++)
        {
            CGameEffect* pEffect = m_appliedEffects.element[i];
            if (m_appliedEffects[i]->m_nType > CSWSEffectListHandler::EFFECT_DAMAGE_REDUCTION)
                break;
            if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_DAMAGE_REDUCTION)
            {
                int nAmount = pEffect->GetInteger(0);
                int nPower = pEffect->GetInteger(1);
                if (nAmount > nReduction)
                {
                    nEffectIndex = i;
                    nReduction = nAmount;
                    nReductionPower = nPower;
                    bFound = TRUE;
                }
            }
        }
    }

    if (!bFound)
    {
        if (AsSWSCreature() != NULL && nDamage < 0)
            return 0;
        return nDamage;
    }

    int nRemaining = m_appliedEffects[nEffectIndex]->GetInteger(2);
    if (nRemaining != 0)
    {
        if (nRemaining - nDamage > 0)
        {
            if (!bSuppressFeedback)
                m_appliedEffects[nEffectIndex]->SetInteger(2, nRemaining - nDamage);
        }
        else
        {
            nReduction = nRemaining;
            if (!bSuppressFeedback)
            {
                unsigned __int64 nEffectId = m_appliedEffects[nEffectIndex]->m_nID;
                RemoveEffectById(nEffectId);
            }
        }
    }

    if (FALSE)
    {
        if (bAttackDamage == TRUE && pAttacker != NULL)
        {
            CSWCCMessageData* pData = new CSWCCMessageData;
            pData->SetObjectID(0, m_nId);
            pData->SetInteger(0, CSWSCreature::FEEDBACK_DAMAGE_REDUCTION);
            pData->SetInteger(1, min(nDamage, nReduction));
            CSWSCombatRound* pCombatRound = pAttacker->m_pcCombatRound;
            pCombatRound->GetAttack(pCombatRound->m_nCurrentAttack)
                ->m_alstPendingFeedback.Add(pData);
        }
        else
        {
            CSWCCMessageData* pData = new CSWCCMessageData;
            CSWCCMessageData* pAttackerData = new CSWCCMessageData;
            pData->SetObjectID(0, m_nId);
            pData->SetInteger(1, min(nDamage, nReduction));
            pData->CopyTo(pAttackerData);
            if (AsSWSCreature() != NULL)
                AsSWSCreature()->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_DAMAGE_REDUCTION, pData);
            else
                delete pData;
            if (pAttacker != NULL)
                pAttacker->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_DAMAGE_REDUCTION, pAttackerData);
            else
                delete pAttackerData;
        }
    }
    if (!bSuppressFeedback && nDamagePower < nReductionPower)
    {
        if (bAttackDamage == TRUE && pAttacker != NULL)
        {
            CSWCCMessageData* pData = new CSWCCMessageData;
            pData->SetObjectID(0, m_nId);
            int nAttack = pAttacker->m_pcCombatRound->m_nCurrentAttack;
            if (nRemaining != 0)
            {
                pData->SetInteger(0, CSWSCreature::FEEDBACK_DAMAGE_REDUCTION_REMAINING);
                if (nRemaining - nDamage > 0)
                {
                    pData->SetInteger(1, min(nDamage, nReduction));
                    pData->SetInteger(2, nRemaining - min(nDamage, nReduction));
                }
                else
                {
                    pData->SetInteger(1, nRemaining);
                    pData->SetInteger(2, 0);
                }
                CSWSCombatRound* pCombatRound = pAttacker->m_pcCombatRound;
                pCombatRound->GetAttack(nAttack)->m_alstPendingFeedback.Add(pData);
            }
            else
            {
                pData->SetInteger(0, CSWSCreature::FEEDBACK_DAMAGE_REDUCTION);
                pData->SetInteger(1, min(nDamage, nReduction));
                CSWSCombatRound* pCombatRound = pAttacker->m_pcCombatRound;
                pCombatRound->GetAttack(nAttack)->m_alstPendingFeedback.Add(pData);
            }
        }
        else
        {
            CSWCCMessageData* pData = new CSWCCMessageData;
            CSWCCMessageData* pAttackerData = new CSWCCMessageData;
            pData->SetObjectID(0, m_nId);
            if (nRemaining != 0)
            {
                if (nRemaining - nDamage > 0)
                {
                    pData->SetInteger(1, min(nDamage, nReduction));
                    pData->SetInteger(2, nRemaining - min(nDamage, nReduction));
                }
                else
                {
                    pData->SetInteger(1, nRemaining);
                    pData->SetInteger(2, 0);
                }
                pData->CopyTo(pAttackerData);
                if (AsSWSCreature() != NULL)
                    AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_DAMAGE_REDUCTION_REMAINING, pData);
                else
                    delete pData;
                if (pAttacker != NULL)
                    pAttacker->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_DAMAGE_REDUCTION_REMAINING, pAttackerData);
                else
                    delete pAttackerData;
            }
            else
            {
                pData->SetInteger(1, min(nDamage, nReduction));
                pData->CopyTo(pAttackerData);
                if (AsSWSCreature() != NULL)
                    AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_DAMAGE_REDUCTION, pData);
                else
                    delete pData;
                if (pAttacker != NULL)
                    pAttacker->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_DAMAGE_REDUCTION, pAttackerData);
                else
                    delete pAttackerData;
            }
        }
    }
    if (nDamagePower < nReductionPower)
        return nDamage - nReduction <= 0 ? 0 : nDamage - nReduction;
    return nDamage;
}
// PC 0x004FADC0 GOG 0x0050A5B0 Xbox 0x001A91A0
int CSWSObject::DoDamageResistance(CSWSCreature* pAttacker, int nDamage,
                                  unsigned short nDamageFlags,
                                  BOOL bSuppressFeedback, BOOL bAttackDamage,
                                  BOOL bRemainingDamage)
{
    int nResistance = 0;
    BOOL bVulnerable = FALSE;
    int nDamageType = 0;
    int nBestEffect;
    int nEffects = m_appliedEffects.num;
    if (nEffects > 0)
    {
        for (int i = 0; i < CSWSCombatAttackData::DAMAGE_COUNT; i++)
        {
            if (((nDamageFlags >> i) & 1) != 0)
            {
                int nTypeResistance = 0;
                int nEffectIndex = 0;
                int j;
                if (AsSWSCreature() != NULL)
                {
                    unsigned short nIndex = AsSWSCreature()->GetStats()->m_nDamageResistancePtr;
                    j = nIndex;
                }
                else
                    j = 0;
                for (; j < m_appliedEffects.num; j++)
                {
                    CGameEffect* pEffect = m_appliedEffects.element[j];
                    if (m_appliedEffects[j]->GetEffectType() > CSWSEffectListHandler::EFFECT_DAMAGE_RESISTANCE)
                        break;
                    if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_DAMAGE_RESISTANCE)
                    {
                        int nFlags = pEffect->GetInteger(CSWSEffectListHandler::RESISTANCE_INTEGER_TYPE);
                        int nAmount = pEffect->GetInteger(CSWSEffectListHandler::RESISTANCE_INTEGER_AMOUNT);
                        if ((nDamageFlags & nFlags) != 0 && nAmount > nTypeResistance)
                        {
                            nTypeResistance = nAmount;
                            nEffectIndex = j;
                        }
                        int nVulnerability = pEffect->GetInteger(CSWSEffectListHandler::RESISTANCE_INTEGER_VULNERABILITY_TYPE);
                        if ((nDamageFlags & nVulnerability) != 0)
                            bVulnerable = TRUE;
                    }
                }
                if (nTypeResistance > nResistance)
                {
                    nResistance = nTypeResistance;
                    nBestEffect = nEffectIndex;
                }
                if (bRemainingDamage)
                    nDamageType = nDamageFlags >> i;
            }
        }
    }
    if (nResistance != 0)
    {
        int nLimit = m_appliedEffects[nBestEffect]->GetInteger(CSWSEffectListHandler::RESISTANCE_INTEGER_LIMIT);
        int nMultiplier = 1;
        if (bVulnerable)
            nMultiplier = 2;
        if (pAttacker != NULL &&
            m_appliedEffects[nBestEffect]->GetInteger(CSWSEffectListHandler::RESISTANCE_INTEGER_POWER_ATTACK_VULNERABLE) == 1)
        {
            unsigned char nAttack = pAttacker->m_pcCombatRound->m_nCurrentAttack;
            if (pAttacker->m_pcCombatRound->GetAttack(nAttack)->m_nAttackType == CSWFeat::FEAT_POWER_ATTACK ||
                pAttacker->m_pcCombatRound->GetAttack(nAttack)->m_nAttackType == CSWFeat::FEAT_IMPROVED_POWER_ATTACK ||
                pAttacker->m_pcCombatRound->GetAttack(nAttack)->m_nAttackType == CSWFeat::FEAT_MASTER_POWER_ATTACK)
            {
                nMultiplier++;
            }
        }
        int nScaledDamage = nDamage * nMultiplier;
        if (nLimit != 0)
        {
            if (nLimit - nScaledDamage > 0)
            {
                if (!bSuppressFeedback)
                    m_appliedEffects[nBestEffect]->SetInteger(CSWSEffectListHandler::RESISTANCE_INTEGER_LIMIT, nLimit - nScaledDamage);
            }
            else
            {
                nResistance = nLimit;
                if (!bSuppressFeedback)
                {
                    unsigned __int64 nEffectId = m_appliedEffects[nBestEffect]->m_nID;
                    RemoveEffectById(nEffectId);
                }
            }
        }
        if (!bSuppressFeedback)
        {
            if (bAttackDamage == TRUE && pAttacker != NULL)
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(CSWCCMessageData::RESISTANCE_FEEDBACK_TARGET, m_nId);
                int nAttack = pAttacker->m_pcCombatRound->m_nCurrentAttack;
                if (nLimit != 0)
                {
                    pData->SetInteger(CSWCCMessageData::RESISTANCE_FEEDBACK_MESSAGE, CSWSCreature::FEEDBACK_DAMAGE_RESISTANCE_REMAINING);
                    if (nLimit - nScaledDamage > 0)
                    {
                        pData->SetInteger(CSWCCMessageData::RESISTANCE_FEEDBACK_ABSORBED, min(nScaledDamage, nResistance));
                        pData->SetInteger(CSWCCMessageData::RESISTANCE_FEEDBACK_REMAINING, nLimit - min(nScaledDamage, nResistance));
                    }
                    else
                    {
                        pData->SetInteger(CSWCCMessageData::RESISTANCE_FEEDBACK_ABSORBED, nLimit);
                        pData->SetInteger(CSWCCMessageData::RESISTANCE_FEEDBACK_REMAINING, 0);
                    }
                    CSWSCombatRound* pCombatRound = pAttacker->m_pcCombatRound;
                    pCombatRound->GetAttack(nAttack)->m_alstPendingFeedback.Add(pData);
                }
                else
                {
                    pData->SetInteger(CSWCCMessageData::RESISTANCE_FEEDBACK_MESSAGE, CSWSCreature::FEEDBACK_DAMAGE_RESISTED);
                    pData->SetInteger(CSWCCMessageData::RESISTANCE_FEEDBACK_ABSORBED, min(nScaledDamage, nResistance));
                    CSWSCombatRound* pCombatRound = pAttacker->m_pcCombatRound;
                    pCombatRound->GetAttack(nAttack)->m_alstPendingFeedback.Add(pData);
                }
            }
            else
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                CSWCCMessageData* pAttackerData = new CSWCCMessageData;
                pData->SetObjectID(CSWCCMessageData::RESISTANCE_FEEDBACK_TARGET, m_nId);
                if (nLimit != 0)
                {
                    if (nLimit - nScaledDamage > 0)
                    {
                        pData->SetInteger(CSWCCMessageData::RESISTANCE_FEEDBACK_ABSORBED, min(nScaledDamage, nResistance));
                        pData->SetInteger(CSWCCMessageData::RESISTANCE_FEEDBACK_REMAINING, nLimit - min(nScaledDamage, nResistance));
                    }
                    else
                    {
                        pData->SetInteger(CSWCCMessageData::RESISTANCE_FEEDBACK_ABSORBED, nLimit);
                        pData->SetInteger(CSWCCMessageData::RESISTANCE_FEEDBACK_REMAINING, 0);
                    }
                    pData->CopyTo(pAttackerData);
                    if (AsSWSCreature() != NULL)
                        AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_DAMAGE_RESISTANCE_REMAINING, pData);
                    else
                        delete pData;
                    if (pAttacker != NULL)
                        pAttacker->SendFeedbackMessage(CSWSCreature::FEEDBACK_DAMAGE_RESISTANCE_REMAINING, pAttackerData);
                    else
                        delete pAttackerData;
                }
                else
                {
                    pData->SetInteger(CSWCCMessageData::RESISTANCE_FEEDBACK_ABSORBED, min(nScaledDamage, nResistance));
                    pData->CopyTo(pAttackerData);
                    if (AsSWSCreature() != NULL)
                        AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_DAMAGE_RESISTED, pData);
                    else
                        delete pData;
                    if (pAttacker != NULL)
                        pAttacker->SendFeedbackMessage(CSWSCreature::FEEDBACK_DAMAGE_RESISTED, pAttackerData);
                    else
                        delete pAttackerData;
                }
            }
        }
    }
    if (AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature = AsSWSCreature();
        if (pCreature->m_pStats->HasFeat(CSWFeat::FEAT_DAMAGE_REDUCTION_3) ||
            pCreature->m_pStats->HasFeat(CSWFeat::FEAT_DAMAGE_REDUCTION_3B))
        {
            nDamage += (int)(nDamage * -0.15f);
        }
        else if (pCreature->m_pStats->HasFeat(CSWFeat::FEAT_DAMAGE_REDUCTION_2) ||
                 pCreature->m_pStats->HasFeat(CSWFeat::FEAT_DAMAGE_REDUCTION_2B))
        {
            nDamage += (int)(nDamage * -0.1f);
        }
        else if (pCreature->m_pStats->HasFeat(CSWFeat::FEAT_DAMAGE_REDUCTION_1) ||
                 pCreature->m_pStats->HasFeat(CSWFeat::FEAT_DAMAGE_REDUCTION_1B))
        {
            nDamage += (int)(nDamage * -0.05f);
        }
        if (pCreature->m_pStats->HasFeat(CSWFeat::FEAT_IMPROVED_TOUGHNESS))
        {
            int nToughness = (int)(nDamage * 0.1f);
            if (nToughness < 2)
                nToughness = 2;
            nDamage -= nToughness;
            if (bRemainingDamage)
            {
                CSWSCombatAttackData* pAttack = pAttacker->m_pcCombatRound->GetAttack(pAttacker->m_pcCombatRound->m_nCurrentAttack);
                pAttack->m_DamageBreakdown.m_nToughnessDamage = nDamage;
                pAttack->m_DamageBreakdown.m_nToughnessReduction = nToughness;
                pAttack->m_DamageBreakdown.m_nResistedDamageType = nDamageType;
            }
        }
        int nEndurance = 0;
        if (pCreature->m_pStats->HasFeat(CSWFeat::FEAT_WOOKIE_ENDURANCE_3))
        {
            nEndurance = 8;
            if (nDamage - 8 > 0)
                nEndurance = 10 * (nDamage - 8) / 100 + 8;
            nDamage -= nEndurance;
        }
        else if (pCreature->m_pStats->HasFeat(CSWFeat::FEAT_WOOKIE_ENDURANCE_2))
        {
            nEndurance = 5;
            if (nDamage - 5 > 0)
                nEndurance = 5 * (nDamage - 5) / 100 + 5;
            nDamage -= nEndurance;
        }
        else if (pCreature->m_pStats->HasFeat(CSWFeat::FEAT_WOOKIE_ENDURANCE))
        {
            nEndurance = 2;
            nDamage -= nEndurance;
        }
        if (nEndurance > 0 && bRemainingDamage)
        {
            CSWSCombatAttackData* pAttack = pAttacker->m_pcCombatRound->GetAttack(pAttacker->m_pcCombatRound->m_nCurrentAttack);
            pAttack->m_DamageBreakdown.m_nEnduranceDamage = nDamage;
            pAttack->m_DamageBreakdown.m_nEnduranceReduction = nEndurance;
            pAttack->m_DamageBreakdown.m_nResistedDamageType = nDamageType;
        }
    }
    return nDamage - nResistance > 0 ? nDamage - nResistance : 0;
}

int CSWSObject::DoSpellLevelAbsorption(CSWSObject* pCaster)  // PC 0x004FB4F0 GOG 0x0050ACE0 Xbox 0x001A9880
{
    if (pCaster != NULL && pCaster->AsSWSCreature() != NULL &&
        m_appliedEffects.num > 0)
    {
        int nSpellId = pCaster->m_nLastSpellId;
        CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
        if (pSpell != NULL)
        {
            BOOL bFromItem = pCaster->AsSWSCreature()->m_bCasterLevelOverride;
            int nClass = CSWClass::CCLASS_INVALID;
            if (bFromItem != TRUE)
            {
                unsigned char nMultiClass = pCaster->m_nLastSpellCastMultiClass;
                CSWSCreatureStats* pStats = pCaster->AsSWSCreature()->m_pStats;
                nClass = pStats->GetClass(nMultiClass);
            }
            if (bFromItem != TRUE && nClass != CSWClass::CCLASS_INVALID)
                pSpell->GetSpellLevel(nClass);
            if (pSpell->m_nUserType != CSWSpell::USER_TYPE_FORCE_POWER)
                return SPELL_RESISTANCE_UNRESOLVED;

            int nAbsorbIndex = -1;
            CSWSCreature* pCreature = AsSWSCreature();
            CSWSCreatureStats* pStats = pCreature->m_pStats;
            int i = pStats->m_nSpellLevelAbsorptionPtr;
            while (i < m_appliedEffects.num)
            {
                if (m_appliedEffects[i]->GetEffectType() >
                    CSWSEffectListHandler::EFFECT_SPELL_LEVEL_ABSORPTION)
                    break;
                i++;
            }
            if (nAbsorbIndex != -1 && pStats != NULL)
                RemoveEffectById(m_appliedEffects[nAbsorbIndex]->m_nID);
            pStats = AsSWSCreature()->m_pStats;
            i = pStats->m_nSpellLevelAbsorptionPtr;
            while (i < m_appliedEffects.num)
            {
                if (m_appliedEffects[i]->GetEffectType() >
                    CSWSEffectListHandler::EFFECT_SPELL_LEVEL_ABSORPTION)
                    break;
                i++;
            }
            if (AsSWSCreature() != NULL)
                pCaster->AsSWSCreature();
        }
    }
    return SPELL_RESISTANCE_UNRESOLVED;
}
void CSWSObject::ApplyEffect(CGameEffect* pEffect, BOOL bLoadingGame,  // PC 0x004FB640 GOG 0x0050AE30 Xbox 0x001A99E0
                           BOOL bLoadingModule)
{
    unsigned long nCurrentDay, nCurrentTime;
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(
        &nCurrentDay, &nCurrentTime);

    pEffect->m_bSkipOnLoad = m_bApplyingPostProcessEffects || !pEffect->m_bExposed;
    if (g_pAppManager->GetServerExoApp()->GetServerAIMaster()->OnEffectApplied(
            this, pEffect, bLoadingGame) != CSWSEffectListHandler::DELETE_EFFECT)
    {
        if ((pEffect->m_nType != CSWSEffectListHandler::EFFECT_VISUALEFFECT &&
             pEffect->m_nType != CSWSEffectListHandler::EFFECT_EFFECT_ICON) ||
            (pEffect->m_nType == CSWSEffectListHandler::EFFECT_VISUALEFFECT &&
             (pEffect->GetInteger(0) == VFX_ARD_LIGHT_YELLOW_10 ||
              pEffect->GetInteger(0) == VFX_ARD_LIGHT_YELLOW_20)))
        {
            m_bPendingEffectRemoval = FALSE;
        }

        if ((pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                CGameEffect::DURATION_TYPE_TEMPORARY &&
            !bLoadingGame)
        {
            float fDuration = pEffect->m_fDuration;
            unsigned long nDurationDay =
                g_pAppManager->GetServerExoApp()->GetWorldTimer()->
                    GetCalendarDayFromSeconds(fDuration);
            fDuration = pEffect->m_fDuration;
            unsigned long nDurationTime =
                g_pAppManager->GetServerExoApp()->GetWorldTimer()->
                    GetTimeOfDayFromSeconds(fDuration);
            unsigned long nExpiryDay, nExpiryTime;
            g_pAppManager->GetServerExoApp()->GetWorldTimer()->AddWorldTimes(
                nCurrentDay, nCurrentTime, nDurationDay, nDurationTime,
                &nExpiryDay, &nExpiryTime);
            pEffect->SetExpiryTime(nExpiryDay, nExpiryTime);
        }

        int nIndex;
        for (nIndex = 0; nIndex < m_appliedEffects.num; nIndex++)
        {
            if (pEffect->m_nType < m_appliedEffects[nIndex]->m_nType)
                break;
        }
        m_appliedEffects.Insert(pEffect, nIndex);
        if (m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
        {
            UpdateEffectPtrs();
            UpdateAttributesOnEffect(pEffect);
        }

        if ((pEffect->m_nSubType & CGameEffect::SUBTYPE_MASK) ==
            SUBTYPE_MAGICAL)
        {
            OBJECT_ID oidCreator = pEffect->m_oidCreator;
            CGameObject* pCreator =
                g_pAppManager->GetServerExoApp()->GetGameObject(oidCreator);
            if (pCreator != NULL && pCreator->AsSWSObject() != NULL)
            {
                OBJECT_ID oidTarget = m_nId;
                CSWSObject* pCreatorObject = pCreator->AsSWSObject();
                pCreatorObject->m_lstEffectTargets.AddUnique(oidTarget);
            }
        }
    }
    else if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_LINK &&
             bLoadingModule == TRUE && m_bPendingEffectRemoval == TRUE)
    {
        RemoveEffectById(pEffect->m_nID);
    }
    else
    {
        delete pEffect;
    }
}
// PC 0x004FA640 GOG 0x00509E30 Xbox 0x001A8A80
BOOL CSWSObject::RemoveEffectById(unsigned __int64 nEffectId)
{
    int bRemoved = FALSE;
    CServerAIMaster* pAIMaster =
        g_pAppManager->m_pServerExoApp->GetServerAIMaster();

    int i = 0;
    while (i < m_appliedEffects.num)
    {
        CGameEffect* pEffect = m_appliedEffects[i];

        if (pEffect->m_nID == nEffectId)
        {
            OBJECT_ID oidCreator = pEffect->m_oidCreator;
            CGameObject* pCreator =
                g_pAppManager->m_pServerExoApp->GetGameObject(oidCreator);
            if (pAIMaster->OnEffectRemoved(this, pEffect) ==
                CSWSEffectListHandler::DELETE_EFFECT)
            {
                int nIndex;
                for (nIndex = 0; nIndex < m_appliedEffects.num; nIndex++)
                {
                    if (m_appliedEffects[nIndex] == pEffect)
                        break;
                }
                m_appliedEffects.num--;
                for (; nIndex < m_appliedEffects.num; nIndex++)
                {
                    m_appliedEffects.element[nIndex] = m_appliedEffects.element[nIndex + 1];
                }
                if (m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                {
                    UpdateEffectPtrs();
                }
                if (m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                {
                    UpdateAttributesOnEffect(pEffect);
                }
                delete pEffect;
                bRemoved = TRUE;

                if (pCreator != NULL && pCreator->AsSWSObject() != NULL)
                {
                    OBJECT_ID oidTarget = m_nId;
                    pCreator->AsSWSObject()->RemoveEffectTarget(oidTarget);
                }
            }
            else
            {
                i++;
            }
        }
        else
        {
            i++;
        }
    }
    return bRemoved;
}
// PC 0x004FA7A0 GOG 0x00509F90 Xbox 0x001A8BE0
void CSWSObject::RemoveEffectByCreator(OBJECT_ID oidCreator)
{
    if (m_appliedEffects.num > 0)
    {
        for (int i = 0; i < m_appliedEffects.num; i++)
        {
            if (m_appliedEffects[i]->m_oidCreator == oidCreator)
            {
                RemoveEffect(m_appliedEffects[i]);
            }
        }
    }
}
// PC 0x004FA7F0 GOG 0x00509FE0 Xbox 0x001A8C30
void CSWSObject::RemoveSomeEffectsOfDurationType(unsigned short nDurationType)
{
    unsigned long nRemoved = 0;

    for (unsigned long i = 0; i < m_appliedEffects.num; i++)
    {
        CGameEffect* pEffect = m_appliedEffects[i];

        if ((pEffect->m_nSubType & CGameEffect::DURATION_MASK) == nDurationType)
        {
            RemoveEffectById(pEffect->m_nID);
            i = 0;
            if (++nRemoved > 20)
            {
                break;
            }
        }
    }
}
// PC 0x004FA850 GOG 0x0050A040 Xbox 0x001A8C90
void CSWSObject::RemoveEffectByType(unsigned long nSpellId, int nType,
                                    int nInteger)
{
    for (int i = 0; i < m_appliedEffects.num; i++)
    {
        CGameEffect* pEffect = m_appliedEffects.element[i];

        if (pEffect->m_nSpellId == nSpellId && pEffect->m_nType == nType &&
            pEffect->GetInteger(0) == nInteger)
        {
            RemoveEffect(m_appliedEffects.element[i]);
        }
    }
}
// PC 0x004FA8C0 GOG 0x0050A0B0 Xbox 0x001A8D00
void CSWSObject::ClearAllEffects(BOOL bKeepOwnEffects)
{
    if (m_appliedEffects.num != 0)
    {
        for (int i = m_appliedEffects.num - 1; i >= 0; i--)
        {
            CGameEffect* pEffect = m_appliedEffects.element[i];

            if (pEffect != NULL &&
                (pEffect->m_nSubType & CGameEffect::DURATION_MASK) !=
                    CGameEffect::DURATION_TYPE_INNATE &&
                (pEffect->m_nSubType & CGameEffect::DURATION_MASK) !=
                    CGameEffect::DURATION_TYPE_EQUIPPED &&
                pEffect->m_nType !=
                    CSWSEffectListHandler::EFFECT_SETSTATE_INTERNAL &&
                (!bKeepOwnEffects || pEffect->m_oidCreator != m_nId))
            {
                RemoveEffect(pEffect);
                i = m_appliedEffects.num;
            }
        }
        m_bCommandable = TRUE;
    }
}
// PC 0x004FB880 GOG 0x0050B070 Xbox 0x001A9C20
void CSWSObject::UpdateEffectList(unsigned long nDay, unsigned long nTime)
{
    unsigned long nElapsedDay = 0;
    unsigned long nElapsedTime = 0;
    CWorldTimer* pTimer = g_pAppManager->GetServerExoApp()->GetActiveTimer(GetId());

    if (m_appliedEffects.num != 0)
    {
        unsigned long nEffect = 0;
        while (nEffect < m_appliedEffects.num)
        {
            BOOL bRestart = FALSE;
            CGameEffect* pEffect = m_appliedEffects[nEffect];
            if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_REGENERATE)
            {
                unsigned long nLastDay = pEffect->GetInteger(2);
                unsigned long nLastTime = pEffect->GetInteger(3);
                pTimer->SubtractWorldTimes(nDay, nTime, nLastDay, nLastTime,
                                           &nElapsedDay, &nElapsedTime);
                BOOL bRegenerate = FALSE;
                if (AsSWSCreature() != NULL)
                {
                    if (!AsSWSCreature()->GetDead() && !AsSWSCreature()->GetDeadTemp())
                    {
                        if (pEffect->GetInteger(4) == CSWSEffectListHandler::HEAL_FORCE_POINTS)
                        {
                            if (AsSWSCreature()->GetStats()->m_nCurrentForcePoints <
                                AsSWSCreature()->GetMaxForcePoints())
                                bRegenerate = TRUE;
                        }
                        else
                        {
                            CSWSCreature* pCreature = AsSWSCreature();
                            if (pCreature->GetCurrentHitPoints(TRUE) <
                                AsSWSCreature()->GetMaxHitPoints(TRUE))
                                bRegenerate = TRUE;
                        }
                    }
                }
                else if (GetCurrentHitPoints(TRUE) < GetMaxHitPoints(TRUE) && !GetDead())
                    bRegenerate = TRUE;

                if (bRegenerate && nElapsedTime > (unsigned long)pEffect->GetInteger(1))
                {
                    CGameEffect* pHeal = new CGameEffect(1);
                    pHeal->m_nType = CSWSEffectListHandler::EFFECT_HEAL;
                    pHeal->SetInteger(0, pEffect->GetInteger(0));
                    pHeal->SetInteger(1, pEffect->GetInteger(4));
                    pHeal->SetInteger(CSWSEffectListHandler::HEAL_INTEGER_NO_FEEDBACK, 1);
                    pHeal->m_nSubType = (pHeal->m_nSubType & ~CGameEffect::DURATION_MASK) |
                                        CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                    pHeal->SetCreator(pEffect->m_oidCreator);
                    ApplyEffect(pHeal, FALSE, FALSE);
                    pEffect->SetInteger(2, nDay);
                    pEffect->SetInteger(3, nTime);
                    bRestart = TRUE;
                }
            }
            else if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_POISON)
            {
                unsigned long nStartDay = pEffect->GetInteger(1);
                unsigned long nStartTime = pEffect->GetInteger(2);
                int nDuration = pEffect->GetInteger(5);
                unsigned long nDurationDay, nDurationTime;
                pTimer->SubtractWorldTimes(nDay, nTime, nStartDay, nStartTime,
                                           &nDurationDay, &nDurationTime);
                if (nDurationTime > (unsigned long)(1000 * nDuration))
                {
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, GetId(), GetId(), CServerAIMaster::EVENT_REMOVE_EFFECT, pEffect);
                }
                else
                {
                    unsigned long nLastDay = pEffect->GetInteger(3);
                    unsigned long nLastTime = pEffect->GetInteger(4);
                    int nInterval = pEffect->GetInteger(6);
                    unsigned long nIntervalDay, nIntervalTime;
                    pTimer->SubtractWorldTimes(nDay, nTime, nLastDay, nLastTime,
                                               &nIntervalDay, &nIntervalTime);
                    if (nIntervalTime > (unsigned long)(1000 * nInterval))
                    {
                        if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState)
                            pEffect->SetInteger(5, nDuration + nInterval);
                        else
                        {
                            AsSWSCreature()->ApplyPoisonDamage(pEffect->GetInteger(0), pEffect,
                                pEffect->GetInteger(7), pEffect->GetFloat(0));
                            pEffect->SetFloat(0, pEffect->GetFloat(0) + 1.0f);
                        }
                        pEffect->SetInteger(3, nDay);
                        pEffect->SetInteger(4, nTime);
                    }
                }
            }
            else if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_DISEASE)
            {
                unsigned long nNextDay = pEffect->GetInteger(3);
                unsigned long nNextTime = pEffect->GetInteger(4);
                if (pTimer->CompareWorldTimes(nDay, nTime, nNextDay, nNextTime) >= 0 &&
                    AsSWSCreature() != NULL)
                {
                    AsSWSCreature()->ApplyDiseasePayload(pEffect, nDay, nTime);
                    bRestart = TRUE;
                }
            }
            if ((pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                CGameEffect::DURATION_TYPE_TEMPORARY)
            {
                pEffect->GetExpiryTime(&nElapsedDay, &nElapsedTime);
                if (pTimer->CompareWorldTimes(nDay, nTime, nElapsedDay, nElapsedTime) == 1)
                {
                    RemoveEffectById(pEffect->m_nID);
                    bRestart = TRUE;
                }
                else
                    nEffect++;
            }
            else
                nEffect++;
            if (bRestart)
                nEffect = 0;
        }
    }
}

// Dead code: not in the PC executable
void CSWSObject::ClearSpellEffectsOnOthers()
{
    for (int i = m_lstEffectTargets.num - 1; i >= 0; i--)
    {
        CGameObject* pObject =
            g_pAppManager->m_pServerExoApp->GetGameObject(m_lstEffectTargets[i]);
        if (pObject != NULL && pObject->AsSWSObject() != NULL)
        {
            if (pObject->AsSWSAreaOfEffectObject() != NULL &&
                pObject->AsSWSAreaOfEffectObject()->m_oidCreator == m_nId)
            {
                g_pAppManager->m_pServerExoApp->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_nId, m_lstEffectTargets[i],
                    CServerAIMaster::EVENT_DESTROY_OBJECT, NULL);
            }
            else
            {
                CSWSObject* pTarget = pObject->AsSWSObject();
                for (int j = 0; j < pTarget->m_appliedEffects.num; j++)
                {
                    if (pTarget->m_appliedEffects[j]->m_oidCreator == m_nId &&
                        (pTarget->m_appliedEffects[j]->m_nSubType & CGameEffect::SUBTYPE_MASK) ==
                            SUBTYPE_MAGICAL)
                    {
                        pObject->AsSWSObject()->RemoveEffectById(
                            pTarget->m_appliedEffects[j]->m_nID);
                        j = 0;
                    }
                }
            }
        }
    }
    m_lstEffectTargets.num = 0;
}
// PC 0x004FBD50 GOG 0x0050B540 Xbox 0x001AA0D0
void CSWSObject::LoadEffectList(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cEffectList;
    CResStruct cEffectStruct;

    if (pRes->GetList(&cEffectList, pStruct, "EffectList"))
    {
        for (unsigned long i = 0; i < pRes->GetListCount(&cEffectList); i++)
        {
            pRes->GetListElement(&cEffectStruct, &cEffectList, i);
            CGameEffect* pEffect = new CGameEffect(0);

            pEffect->LoadGameEffect(pRes, &cEffectStruct);
            if (pEffect->m_bSkipOnLoad == TRUE ||
                (pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                    CGameEffect::DURATION_TYPE_EQUIPPED)
            {
                delete pEffect;
            }
            else
            {
                ApplyEffect(pEffect, TRUE, FALSE);
            }
        }
    }
}

// Dead code: not in the PC executable
void CSWSObject::LoadVarTable(CResGFF* pRes, CResStruct* pStruct)
{
    m_ScriptVars.LoadVarTable(pRes, pStruct);
    m_lVarTable.LoadVarTable(pRes, pStruct);
}
// PC 0x004FBE60 GOG 0x0050B650 Xbox 0x001AA1B0
unsigned char CSWSObject::LoadObjectState(CResGFF* pRes, CResStruct* pStruct)
{
    int bSuccess;
    unsigned char bCommandable;

    LoadEffectList(pRes, pStruct);
    LoadVarTable(pRes, pStruct);
    LoadActionQueue(pRes, pStruct);
    bCommandable = pRes->ReadFieldBYTE(pStruct, "Commandable", bSuccess, 1);
    m_bCommandable = bCommandable;
    return bCommandable;
}
#ifndef _XBOX
unsigned short CSWSObject::GetActionByGroupId(unsigned short nGroupId,  // PC 0x004F6120 GOG 0x00505910
                                              CSWSObjectActionNode** ppNode)
{
    *ppNode = NULL;
    CExoLinkedListNode* pNode = m_lQueuedActions.GetHeadPos();
    unsigned short nActionType = 0xffff;

    if (pNode == NULL)
    {
        return 0xffff;
    }

    CExoLinkedListNode* pPos = pNode;
    CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pNode);
    BOOL bFound = FALSE;

    while (pAction != NULL)
    {
        if (pAction->m_nGroupActionId == nGroupId)
        {
            bFound = TRUE;
            if (GetAcceptableAction(pAction->m_nActionId) == 1)
            {
                nActionType = pAction->m_nActionId;
                *ppNode = pAction;
            }
        }
        else if (bFound == TRUE)
        {
            break;
        }
        pAction = m_lQueuedActions.GetNext(pPos);
    }
    return nActionType;
}
// PC 0x004F61B0 GOG 0x005059A0
CExoLinkedListNode* CSWSObject::GetPositionByGroupIndex(int nIndex)
{
    CExoLinkedListNode* pNode = m_lQueuedActions.GetHeadPos();
    int nGroup = 0;

    if (pNode == NULL)
    {
        return NULL;
    }

    CExoLinkedListNode* pPos = pNode;
    CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pNode);
    unsigned short nGroupId = pAction->m_nGroupActionId;

    if (nIndex == 0)
    {
        return pPos;
    }

    while (1)
    {
        if (pAction->m_nGroupActionId != nGroupId)
        {
            nGroupId = pAction->m_nGroupActionId;
            nGroup++;
        }
        if (nGroup == nIndex)
        {
            break;
        }
        pAction = m_lQueuedActions.GetNext(pPos);
        if (pAction == NULL)
        {
            return NULL;
        }
    }
    return pPos;
}
#endif
CSWSObjectActionNode* CSWSObject::GetNodeById(unsigned short nNodeId)  // PC 0x004F6220 GOG 0x00505A10 Xbox 0x001A4590
{
#ifdef _XBOX
    if (m_lQueuedActions.GetHeadPos() == NULL) return NULL;
    CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos(); CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pPos);
#else
    CExoLinkedListNode* pNode = m_lQueuedActions.GetHeadPos();
    if (pNode == NULL) { return NULL; }
    CExoLinkedListNode* pPos = pNode;
    CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pNode);
#endif

    while (pPos != NULL)
    {
        if (pAction->m_nActionId == nNodeId)
        {
            return pAction;
        }
        pAction = m_lQueuedActions.GetNext(pPos);
    }
    return NULL;
}
// PC 0x004F6280 GOG 0x00505A70 Xbox 0x001A45F0
int CSWSObject::GetNumActionGroups()
{
#ifdef _XBOX
    if (m_lQueuedActions.GetHeadPos() == NULL) return 0;
    CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos(); CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pPos);
#else
    CExoLinkedListNode* pNode = m_lQueuedActions.GetHeadPos();
    if (pNode == NULL) { return 0; }
    CExoLinkedListNode* pPos = pNode;
    CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pNode);
#endif
    int nGroups = pAction != NULL;
    unsigned short nGroupId = pAction->m_nGroupActionId;

    while (pPos != NULL)
    {
        if (pAction->m_nGroupActionId != nGroupId)
        {
            nGroupId = pAction->m_nGroupActionId;
            nGroups++;
        }
        pAction = m_lQueuedActions.GetNext(pPos);
    }
    return nGroups;
}
#ifndef _XBOX
void CSWSObject::RemoveGroup(unsigned short nGroupId)  // PC 0x004F62E0 GOG 0x00505AD0
{
    CExoLinkedListNode* pNode = m_lQueuedActions.GetHeadPos();

    if (pNode != NULL)
    {
        CExoLinkedListNode* pPos = pNode;
        CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pNode);

        while (pPos != NULL)
        {
            pNode = pPos;
            if (pAction->m_nGroupActionId == nGroupId)
            {
                CSWSObjectActionNode* pRemove = pAction;
                pAction = m_lQueuedActions.GetNext(pPos);
                m_lQueuedActions.Remove(pNode);
                if (pRemove != NULL)
                {
                    delete pRemove;
                }
            }
            else
            {
                pAction = m_lQueuedActions.GetNext(pPos);
            }
        }
    }
}
#endif
void CSWSObject::SetGroupInterruptable(unsigned short nGroupId,  // PC 0x004F6380 GOG 0x00505B70 Xbox 0x001A46F0
                                       BOOL bInterruptable)
{
    CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos();
    CSWSObjectActionNode* pAction = m_lQueuedActions.GetHead();

    while (pAction != NULL)
    {
        if (pAction->m_nGroupActionId == nGroupId)
        {
            pAction->m_bInterruptable = bInterruptable;
        }
        pAction = m_lQueuedActions.GetNext(pPos);
    }
}

// Dead code: not in the PC executable
unsigned short CSWSObject::GetNewGroupID()
{
    unsigned short nNewGroupId = m_nNextGroupId;
    m_nNextGroupId = nNewGroupId + 1;
    if (m_nNextGroupId == ACTION_GROUP_NEW)
    {
        m_nNextGroupId = 0;
    }
    m_nLastGroupId = nNewGroupId;
    return nNewGroupId;
}
// PC 0x004F63D0 GOG 0x00505BC0 Xbox 0x001A4740
void CSWSObject::SaveActionQueue(CResGFF* pRes, CResStruct* pStruct)
{
    CResList ActionList;
    pRes->AddList(&ActionList, pStruct, "ActionList");
    CExoLinkedListNode* pPosition = m_lQueuedActions.GetHeadPos();
    while (pPosition != NULL)
    {
        CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pPosition);
        CResStruct ActionStruct;
        pRes->AddListElement(&ActionStruct, &ActionList, 0);
        pRes->WriteFieldDWORD(&ActionStruct, pAction->m_nActionId, "ActionId");
        pRes->WriteFieldWORD(&ActionStruct, pAction->m_nGroupActionId, "GroupActionId");
        pRes->WriteFieldWORD(&ActionStruct, pAction->m_nNumParams, "NumParams");
        if (pAction->m_nNumParams > 0)
        {
            CResList ParameterList;
            pRes->AddList(&ParameterList, &ActionStruct, "Paramaters");
            for (unsigned int i = 0; i < pAction->m_nNumParams; i++)
            {
                CResStruct ParameterStruct;
                pRes->AddListElement(&ParameterStruct, &ParameterList, 1);
                pRes->WriteFieldDWORD(&ParameterStruct, pAction->m_anParamType[i], "Type");
                switch (pAction->m_anParamType[i])
                {
                case ACTION_PARAM_INTEGER:
                    pRes->WriteFieldINT(&ParameterStruct, (int)pAction->m_pParameter[i], "Value");
                    break;
                case ACTION_PARAM_FLOAT:
                    pRes->WriteFieldFLOAT(&ParameterStruct, *(float*)&pAction->m_pParameter[i], "Value");
                    break;
                case ACTION_PARAM_STRING:
                    pRes->WriteFieldCExoString(&ParameterStruct, *(CExoString*)pAction->m_pParameter[i], "Value");
                    break;
                case ACTION_PARAM_OBJECT:
                    pRes->WriteFieldDWORD(&ParameterStruct, (unsigned long)pAction->m_pParameter[i], "Value");
                    break;
                case ACTION_PARAM_SCRIPT_SITUATION:
                    CResStruct ScriptStruct;
                    pRes->AddStructToStruct(&ScriptStruct, &ParameterStruct, "Value", 2);
                    g_pVirtualMachine->SaveScriptSituation(pAction->m_pParameter[i], pRes, &ScriptStruct);
                    break;
                }
            }
        }
        m_lQueuedActions.GetNext(pPosition);
    }
}
// PC 0x004F65C0 GOG 0x00505DB0 Xbox 0x001A4930
void CSWSObject::SaveEffectList(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cEffectList;
    CResStruct cEffectStruct;

    if (m_appliedEffects.num > 0)
    {
        pRes->AddList(&cEffectList, pStruct, "EffectList");
        for (int i = 0; i < m_appliedEffects.num; i++)
        {
            pRes->AddListElement(&cEffectStruct, &cEffectList, 2);
            m_appliedEffects[i]->SaveGameEffect(pRes, &cEffectStruct);
        }
    }
}
// PC 0x004F6640 GOG 0x00505E30 Xbox 0x001A49B0
void CSWSObject::SaveListenData(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cExpressionList;
    CResStruct cExpressionStruct;

    if (m_lstExpressions.num > 0)
    {
        pRes->AddList(&cExpressionList, pStruct, "ExpressionList");
        for (int i = 0; i < m_lstExpressions.num; i++)
        {
            pRes->AddListElement(&cExpressionStruct, &cExpressionList, 5);
            pRes->WriteFieldINT(&cExpressionStruct,
                                m_lstExpressions[i]->m_nId,
                                "ExpressionId");
            pRes->WriteFieldCExoString(&cExpressionStruct,
                                       m_lstExpressions[i]->m_sParsedString,
                                       "ExpressionString");
        }
    }
}
// PC 0x004F66F0 GOG 0x00505EE0 Xbox 0x001A4A60
void CSWSObject::AddActionToFront(
    unsigned long nActionType, unsigned short nGroupId,
    unsigned long nParamType1, void* pParameter1, unsigned long nParamType2,
    void* pParameter2, unsigned long nParamType3, void* pParameter3,
    unsigned long nParamType4, void* pParameter4, unsigned long nParamType5,
    void* pParameter5, unsigned long nParamType6, void* pParameter6,
    unsigned long nParamType7, void* pParameter7, unsigned long nParamType8,
    void* pParameter8, unsigned long nParamType9, void* pParameter9,
    unsigned long nParamType10, void* pParameter10, unsigned long nParamType11,
    void* pParameter11, unsigned long nParamType12, void* pParameter12,
    unsigned long nParamType13, void* pParameter13)
{
    CSWSObjectActionNode* pNode = new CSWSObjectActionNode;

    unsigned short nNewGroupId;

    pNode->m_nActionId = nActionType;
    nNewGroupId = nGroupId;
    pNode->m_bInterruptable = TRUE;
    if (nGroupId == ACTION_GROUP_NEW)
    {
        nNewGroupId = m_nNextGroupId;
        m_nNextGroupId = nNewGroupId + 1;
        if (m_nNextGroupId == ACTION_GROUP_NEW)
        {
            m_nNextGroupId = 0;
        }
        m_nLastGroupId = nNewGroupId;
        pNode->m_nGroupActionId = nNewGroupId;
    }
    else if (nGroupId == ACTION_GROUP_LAST)
    {
        pNode->m_nGroupActionId = m_nLastGroupId;
    }
    else
    {
        pNode->m_nGroupActionId = nNewGroupId;
    }
    if (nParamType1 != 0)
    {
        AddActionNodeParameter(pNode, 0, nParamType1, pParameter1);
        if (nParamType2 != 0)
        {
            AddActionNodeParameter(pNode, 1, nParamType2, pParameter2);
            if (nParamType3 != 0)
            {
                AddActionNodeParameter(pNode, 2, nParamType3, pParameter3);
                if (nParamType4 != 0)
                {
                    AddActionNodeParameter(pNode, 3, nParamType4, pParameter4);
                    if (nParamType5 != 0)
                    {
                        AddActionNodeParameter(pNode, 4, nParamType5, pParameter5);
                        if (nParamType6 != 0)
                        {
                            AddActionNodeParameter(pNode, 5, nParamType6,
                                                   pParameter6);
                            if (nParamType7 != 0)
                            {
                                AddActionNodeParameter(pNode, 6, nParamType7,
                                                       pParameter7);
                                if (nParamType8 != 0)
                                {
                                    AddActionNodeParameter(
                                        pNode, 7, nParamType8, pParameter8);
                                    if (nParamType9 != 0)
                                    {
                                        AddActionNodeParameter(
                                            pNode, 8, nParamType9, pParameter9);
                                        if (nParamType10 != 0)
                                        {
                                            AddActionNodeParameter(pNode, 9,
                                                                   nParamType10,
                                                                   pParameter10);
                                            if (nParamType11 != 0)
                                            {
                                                AddActionNodeParameter(
                                                    pNode, 10, nParamType11,
                                                    pParameter11);
                                                if (nParamType12 != 0)
                                                {
                                                    AddActionNodeParameter(
                                                        pNode, 11, nParamType12,
                                                        pParameter12);
                                                    if (nParamType13 != 0)
                                                    {
                                                        AddActionNodeParameter(
                                                            pNode, 12,
                                                            nParamType13,
                                                            pParameter13);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    m_lQueuedActions.AddHead(pNode);

    TestActionList();
}
// PC 0x004F6920 GOG 0x00506110 Xbox 0x001A4C90
void CSWSObject::DeleteCurrentAIAction()
{
    if (!m_lQueuedActions.IsEmpty())
    {
        if (ClearAction(m_lQueuedActions.GetHead(), TRUE) == TRUE)
        {
            CSWSObjectActionNode* pAction = m_lQueuedActions.RemoveHead();

            if (pAction != NULL)
            {
                delete pAction;
            }
        }
    }
}
// PC 0x004F6970 GOG 0x00506160 Xbox 0x001A4CE0
void CSWSObject::ClearAllActions(BOOL bClearAll)
{
    if (RenderPartyFollow && AsSWSCreature() && AsSWSCreature()->m_bInParty)
        m_sTag.CStr();

    if (m_bCommandable == TRUE)
    {
        CExoLinkedListNode* pPosition = m_lQueuedActions.GetHeadPos();
        if (pPosition != NULL)
        {
            do
            {
                CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pPosition);
                CExoLinkedListNode* pCurrent = pPosition;
                m_lQueuedActions.GetNext(pPosition);
                if (ClearAction(pAction, pAction == m_lQueuedActions.GetHead()) == TRUE)
                {
                    CSWSObjectActionNode* pRemoved = m_lQueuedActions.Remove(pCurrent);
                    if (pRemoved != NULL)
                        delete pRemoved;
                }
            } while (pPosition != NULL);
        }

        if (AsSWSCreature() != NULL)
        {
            AsSWSCreature()->m_pPathfindInformation->ResetAtEndOfPath();
            AsSWSCreature()->m_nAnimationState = 1;
            AsSWSCreature()->m_oidAttemptedMovementTarget = OBJECT_INVALID;
            AsSWSCreature()->m_pPathfindInformation->SetBlockingCreature(OBJECT_INVALID);
            if (bClearAll)
                AsSWSCreature()->m_pcCombatRound->ClearAllAttacks();

            CSWSCreature* pCreature = AsSWSCreature();
            pCreature->m_sTag.CStr();
            if (AsSWSCreature()->m_bInParty)
            {
                OBJECT_ID oidServer = AsSWSCreature()->m_nId;
                CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
                OBJECT_ID oidClient = pClient->ServerToClientObjectId(oidServer);
                int nIndex = g_pAppManager->m_pClientExoApp->GetSWParty()->GetIndex(oidClient);
                if (nIndex != -1)
#ifdef _XBOX
                    g_pAppManager->GetClientExoApp()->GetSWParty()
                        ->GetMemberData(nIndex)->m_nCharacterIndex =
                            CSWPartyMemberData::FOLLOW_UNINITIALIZED;
#else
                    g_pAppManager->m_pClientExoApp->GetSWParty()
                        ->m_aPartyMemberData[nIndex].m_nCharacterIndex =
                            CSWPartyMemberData::FOLLOW_UNINITIALIZED;
#endif
            }
        }
    }
}
// PC 0x004F6B50 GOG 0x00506340 Xbox 0x001A4EC0
void CSWSObject::SetAnimation(int nAnimation)
{
    SetDirtyFlag(DIRTY_ANIMATION_INDEX);
    m_nAnimation = nAnimation;
}
// PC 0x004F6B70 GOG 0x00506360 Xbox 0x001A4EE0
void CSWSObject::DoDamage(int nDamage)
{
    SetCurrentHitPoints(GetCurrentHitPoints(TRUE) - nDamage);
}
// PC 0x004F6BB0 GOG 0x005063A0 Xbox 0x001A4F20
int CSWSObject::DoSpellImmunity(CSWSObject* pCaster)
{
    int nSpellId = pCaster->m_nLastSpellId;
    if (AsSWSCreature() != NULL && m_appliedEffects.num > 0)
    {
#ifdef _XBOX
        for (int i = AsSWSCreature()->m_pStats->m_nSpellImmunityPtr;
             i < m_appliedEffects.num; i++)
#else
        CSWSCreatureStats* pStats = AsSWSCreature()->m_pStats;
        for (int i = pStats->m_nSpellImmunityPtr;
             i < m_appliedEffects.num; i++)
#endif
        {
            CGameEffect* pEffect = m_appliedEffects.element[i];
            if (m_appliedEffects[i]->m_nType > CSWSEffectListHandler::EFFECT_SPELL_IMMUNITY)
            {
                break;
            }
            if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_SPELL_IMMUNITY &&
                (pEffect->GetInteger(0) == nSpellId || pEffect->GetInteger(0) == -1))
            {
                CSWCCMessageData* pTargetData = new CSWCCMessageData;
                CSWCCMessageData* pCasterData = new CSWCCMessageData;
                pTargetData->SetInteger(1, nSpellId);
                pTargetData->SetObjectID(0, m_nId);
                pTargetData->CopyTo(pCasterData);
                if (AsSWSCreature() != NULL)
                {
                    AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_SPELL_IMMUNITY, pTargetData);
                }
                else
                {
                    delete pTargetData;
                }
                if (pCaster->AsSWSCreature() != NULL)
                {
                    pCaster->AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_SPELL_IMMUNITY, pCasterData);
                }
                else
                {
                    delete pCasterData;
                }
                return SPELL_RESISTANCE_IMMUNE;
            }
        }
    }
    return SPELL_RESISTANCE_UNRESOLVED;
}
// PC 0x004F6D60 GOG 0x00506550 Xbox 0x001A50A0
void CSWSObject::SetOrientation(const Vector& vOrientation)
{
    m_vOrientation = vOrientation;
    SetDirtyFlag(DIRTY_ORIENTATION_INDEX);
}
// PC 0x004F6D90 GOG 0x00506580 Xbox 0x001A50D0
void CSWSObject::SetPosition(const Vector& vPosition, BOOL bUpdateArea,
                             BOOL bUnused, BOOL bNoDirty)
{
    if (equal(m_vPosition, vPosition) == 0)
    {
        if (!bNoDirty)
        {
            m_aDirtyFlags[0] |= DIRTY_POSITION_MASK;
        }
        CSWSArea* pArea = GetArea();
        m_vPosition = vPosition;
        if (bUpdateArea)
        {
            if (AsSWSCreature() != NULL)
            {
                AsSWSCreature();
            }
            if (pArea != NULL)
            {
                pArea->UpdatePositionInObjectsArray(this);
            }
        }
    }
}
// PC 0x004F6E30 GOG 0x00506620 Xbox 0x001A5150
void CSWSObject::RemoveLoopingVisualEffect(unsigned short nVisualEffectId)
{
    for (int i = m_lstLoopingVisualEffects.num - 1; i >= 0; i--)
    {
        if (m_lstLoopingVisualEffects[i]->m_nVisualEffectId ==
            nVisualEffectId)
        {
            delete m_lstLoopingVisualEffects[i];
            m_lstLoopingVisualEffects[i] = NULL;
            m_lstLoopingVisualEffects.DelIndex(i);
            return;
        }
    }
}

// Dead code: not in the PC executable
int CSWSObject::IsSoundPlayingInDialog()
{
    return g_pAppManager->m_pClientExoApp->IsSoundPlayingInDialog();
}

// Dead code: not in the PC executable
int CSWSObject::IsStuntAnimationPlayingInDialog()
{
    return g_pAppManager->m_pClientExoApp->GetInGameGui()->IsAnimationPlayingInDialog();
}

// Dead code: not in the PC executable
int CSWSObject::IsFadingInDialog()
{
    return g_pAppManager->m_pClientExoApp->GetInGameGui()->IsFadingInDialog();
}
// PC 0x004F6EC0 GOG 0x005066B0 Xbox 0x001A51E0
BOOL CSWSObject::IsDialogDelay()
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;

    if (g_pAppManager->GetClientExoApp()->GetCanSendDialog(
            GetId(), m_pDialog->GetCurrentPlayerId(), m_pDialog) == 0)
    {
        return TRUE;
    }

    unsigned long nWaitFlags = m_nWaitFlags;
    BOOL bDelay = FALSE;
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(
        &nCalendarDay, &nTimeOfDay);

    if (nWaitFlags & DIALOG_WAIT_FLAG_SOUND)
    {
        bDelay = IsSoundPlayingInDialog();
    }
    if (nWaitFlags & DIALOG_WAIT_FLAG_ANIMATION)
    {
        bDelay |= IsStuntAnimationPlayingInDialog();
    }
    if (nWaitFlags & DIALOG_WAIT_FLAG_CAMERA)
    {
        bDelay |= g_pAppManager->GetClientExoApp()->GetModule()
                      ->IsCameraAnimated();
        CGuiInGame* pGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
        unsigned __int64 nTime =
            g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    }
    if (nWaitFlags & DIALOG_WAIT_FLAG_FADE)
    {
        bDelay |= IsFadingInDialog();
    }

    if (m_nDialogReplyState != 0 && m_pDialog->m_bSkippable &&
        !m_pDialog->m_bNodeUnskippable)
    {
        StopSoundPlayingInDialog();
        g_pAppManager->GetServerExoApp()->GetWorldTimer()->AddWorldTimes(
            nCalendarDay, nTimeOfDay, 0, 1, &m_nDialogDelayCalendar,
            &m_nDialogDelayTimeOfDay);
        return FALSE;
    }

    if (bDelay)
    {
        return TRUE;
    }

    return g_pAppManager->GetServerExoApp()->GetWorldTimer()->CompareWorldTimes(
               nCalendarDay, nTimeOfDay, m_nDialogDelayCalendar,
               m_nDialogDelayTimeOfDay) == -1;
}
// PC 0x004F7050 GOG 0x00506840 Xbox 0x001A5370
BOOL CSWSObject::SendDialogEntry(unsigned long nEntry)
{
    if (m_pDialog == NULL)
    {
        return FALSE;
    }

    if (nEntry != 0xffffffff && (m_bDialogPaused || IsDialogDelay()))
    {
        m_nDialogStoredEntry = nEntry;
        m_bDialogStored = TRUE;
        return TRUE;
    }

    m_nDialogReplyState = 0;
    unsigned long nResult = 0;
    BOOL bSent = m_pDialog->SendDialogEntry(this, 0xffffffff, nEntry, nResult);

    if (nResult == 10)
    {
        m_nDialogStoredEntry = nEntry;
        m_bDialogStored = TRUE;
        return TRUE;
    }
    if (!bSent)
    {
        if (m_pDialog != NULL)
        {
            m_pDialog->RunEndConversationScript(this, FALSE);
            m_nDialogDelayCalendar = 0;
            m_nDialogDelayTimeOfDay = 0;
            m_bDialogStored = FALSE;
            m_bDialogEnded = TRUE;
        }
        return FALSE;
    }
    return TRUE;
}

// Dead code: not in the PC executable
void CSWSObject::SendDialogModels(unsigned long oidPlayer)
{
    m_pDialog->SendDialogModels(this, oidPlayer);
}
// PC 0x004F70F0 GOG 0x005068E0 Xbox 0x001A5410
BOOL CSWSObject::SendDialogReplies()
{
    if (m_pDialog == NULL)
    {
        return FALSE;
    }

    if (m_bDialogPaused || IsDialogDelay())
    {
        m_bDialogStored = TRUE;
        m_nDialogStoredEntry = -1;
    }
    else
    {
        m_nDialogReplyState = 0;
        if (!m_pDialog->SendDialogReplies(this, 0xffffffff))
        {
            m_pDialog->RunEndConversationScript(this, FALSE);
            m_nDialogDelayCalendar = 0;
            m_nDialogDelayTimeOfDay = 0;
            m_bDialogStored = FALSE;
            m_bDialogEnded = TRUE;
        }
    }
    return TRUE;
}
// PC 0x004F7170 GOG 0x00506960 Xbox 0x001A5490
BOOL CSWSObject::UpdateDialog()
{
    if (m_oidDialogOwner == OBJECT_INVALID)
    {
        return FALSE;
    }

    if (m_oidDialogOwner != m_nId)
    {
        return FALSE;
    }

    g_pAppManager->m_pClientExoApp->GetInGameGui()->UpdateDialogLipSync();
    m_pDialog->ClearAllPlayerHostileActions();

    if (m_bDialogPaused)
    {
        return TRUE;
    }

    if (IsDialogDelay() || !m_bDialogStored)
    {
        if (m_pDialog->m_bEndPending &&
            IsSoundPlayingInDialog() == 0)
        {
            StopDialog();
        }
        return TRUE;
    }

    if (!g_pAppManager->m_pClientExoApp->GetInGameGui()->m_bAnimatedCut &&
        m_bDialogSoundStopped &&
        IsSoundPlayingInDialog() != 0)
    {
        return TRUE;
    }

    unsigned long nStoredEntry = m_nDialogStoredEntry;
    m_bDialogStored = FALSE;
    m_bDialogSoundStopped = FALSE;
    if (nStoredEntry != 0xffffffff)
    {
        return SendDialogEntry(nStoredEntry);
    }
    return SendDialogReplies();
}
// PC 0x004F7250 GOG 0x00506A40 Xbox 0x001A5570
BOOL CSWSObject::RemoveObjectFromDialog(OBJECT_ID oidObject)
{
    if (m_pDialog != NULL && m_nId != oidObject)
    {
        if ((m_pDialog->m_lPlayers.IsEmpty() &&
             m_pDialog->GetCurrentPlayerId() == oidObject) ||
            (!m_pDialog->m_lPlayers.IsEmpty() &&
             !m_pDialog->RemovePlayer(oidObject)))
        {
            return StopDialog();
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x004F72B0 GOG 0x00506AA0 Xbox 0x001A55D0
CSWSExpression* CSWSObject::GetListenExpressionObj(int nId)
{
    for (int i = 0; i < m_lstExpressions.num; i++)
    {
        if (m_lstExpressions[i]->m_nId == nId)
        {
            return m_lstExpressions[i];
        }
    }
    return NULL;
}
// PC 0x004F72F0 GOG 0x00506AE0 Xbox 0x001A5610
int CSWSObject::TestListenExpression(const CExoString& sString)
{
    int nResult = -1;

    for (int i = 0; i < m_lstExpressions.num; i++)
    {
        CSWSExpression* pExpression = m_lstExpressions[i];
        if (pExpression != NULL && pExpression->TestString(sString, TRUE))
        {
            nResult = m_lstExpressions[i]->m_nId;
            break;
        }
    }
    return nResult;
}
// PC 0x004F7350 GOG 0x00506B40 Xbox 0x001A5680
void CSWSObject::BroadcastDialog(const CExoString& sString, float fRange,
                                BOOL bCheckVisibility)
{
    int nObjectIndex = -1;
    CSWSObject* pObject = NULL;
    CSWSArea* pArea = GetArea();
    CGameObjectArray* pObjectArray =
        g_pAppManager->m_pServerExoApp->GetObjectArray();

    if (pArea != NULL)
    {
        pArea->GetFirstObjectIndiceByX(&nObjectIndex, m_vPosition.m_fX - fRange);
        while (nObjectIndex >= 0)
        {
            if (nObjectIndex >= pArea->m_aGameObjects.num)
                break;
            OBJECT_ID oidObject = pArea->m_aGameObjects[nObjectIndex++];
            if (pObjectArray->GetGameObject(oidObject, (CGameObject**)&pObject) !=
                CGameObjectArray::SUCCESS)
                break;
            if (pObject == NULL || oidObject == GetId())
                continue;

            Vector vPosition = pObject->m_vPosition;
            if (vPosition.m_fX > m_vPosition.m_fX + fRange)
                break;
            Vector vDelta = m_vPosition - vPosition;
            float fDistanceSquared = vDelta * vDelta;
            if (fDistanceSquared <= fRange * fRange && pObject->m_bListening)
            {
                BOOL bHeard = TRUE;
                if (pObject->AsSWSCreature() != NULL &&
                    AsSWSCreature() != NULL)
                {
                    CSWVisibilityNode* pVisible =
                        pObject->AsSWSCreature()->GetVisibleListElement(GetId());
                    if (pVisible == NULL ||
                        pVisible->m_bHeard == 0)
                        continue;
                    if (bCheckVisibility &&
                        pVisible->m_bSeen == 0 &&
                        fDistanceSquared >= OBJECT_DIALOG_UNSEEN_HEARING_DISTANCE_SQUARED)
                        bHeard = FALSE;
                }
                else if (pObject->AsSWSCreature() != NULL &&
                         AsSWSCreature() == NULL)
                {
                    Vector vDistance = m_vPosition - vPosition;
                    float fListenDistance =
                        pObject->AsSWSCreature()->GetListenCheckDistance();
                    if (vDistance * vDistance > fListenDistance * fListenDistance)
                        continue;
                }

                if (!bHeard)
                    continue;

                int nExpression = pObject->TestListenExpression(sString);
                if (nExpression >= 0)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DIALOGUE;
                    pEvent->SetInteger(0,
                        pObject->GetListenExpressionObj(nExpression)->m_aStored.num);
                    pEvent->SetInteger(1, nExpression);
                    for (int i = 1;
                         i < pObject->GetListenExpressionObj(nExpression)->m_aStored.num;
                         i++)
                    {
                        pEvent->SetString(i,
                            *pObject->GetListenExpressionObj(nExpression)->m_aStored.element[i]);
                    }
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, GetId(), oidObject,
                        CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                }
            }
        }
    }
}
// PC 0x004F76B0 GOG 0x00506EA0 Xbox 0x001A59F0
BOOL CSWSObject::HasSpellEffectApplied(unsigned long nSpellId)
{
    if (nSpellId != -1)
    {
        int nEffects = m_appliedEffects.num;

        for (int i = 0; i < nEffects; i++)
        {
            if (m_appliedEffects[i]->m_nSpellId == nSpellId)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Dead code: not in the PC executable
void CSWSObject::RemoveEffectBySpellId(unsigned long nSpellId)
{
    if (nSpellId != -1)
    {
        for (int i = 0; i < m_appliedEffects.num; i++)
        {
            if (m_appliedEffects[i]->m_nSpellId == nSpellId)
            {
                RemoveEffect(m_appliedEffects[i]);
            }
        }
    }
}
// PC 0x004F76F0 GOG 0x00506EE0 Xbox 0x001A5A30
void CSWSObject::BroadcastSafeProjectile(
    OBJECT_ID oidSource, OBJECT_ID oidTarget, const Vector& vStart,
    const Vector& vEnd, unsigned long nProjectileType,
    unsigned char nProjectileFlags, int nDelay, unsigned char nSpellType,
    unsigned char nSpellLevel, int nSpellId)
{
    if (GetArea() != NULL)
    {
        if (&GetArea()->m_aGameObjects != NULL)
        {
            CExoArrayList<OBJECT_ID>* pObjects = &GetArea()->m_aGameObjects;
            for (int i = 0; i < pObjects->num; i++)
            {
                CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
                CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                    (*pObjects)[i]);
                if (pCreature != NULL)
                {
                    CSWSPlayer* pPlayer =
                        g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(
                            pCreature->m_nId);
                    if (pPlayer != NULL)
                    {
                        Vector vStartDistance;
                        vStartDistance.m_fX =
                            pCreature->m_vPosition.m_fX - vStart.m_fX;
                        vStartDistance.m_fY =
                            pCreature->m_vPosition.m_fY - vStart.m_fY;
                        vStartDistance.m_fZ =
                            pCreature->m_vPosition.m_fZ - vStart.m_fZ;
                        Vector vEndDistance;
                        vEndDistance.m_fX =
                            pCreature->m_vPosition.m_fX - vEnd.m_fX;
                        vEndDistance.m_fY =
                            pCreature->m_vPosition.m_fY - vEnd.m_fY;
                        vEndDistance.m_fZ =
                            pCreature->m_vPosition.m_fZ - vEnd.m_fZ;
                        float fRangeSquared =
                            CSWSArea::MAX_OBJECT_VISIBLE_DISTANCE *
                            CSWSArea::MAX_OBJECT_VISIBLE_DISTANCE;
                        if (vStartDistance.m_fX * vStartDistance.m_fX +
                                vStartDistance.m_fY * vStartDistance.m_fY +
                                vStartDistance.m_fZ * vStartDistance.m_fZ <=
                                    fRangeSquared ||
                            vEndDistance.m_fX * vEndDistance.m_fX +
                                vEndDistance.m_fY * vEndDistance.m_fY +
                                vEndDistance.m_fZ * vEndDistance.m_fZ <=
                                    fRangeSquared)
                        {
                            CServerExoApp* pServer =
                                g_pAppManager->m_pServerExoApp;
                            pServer->GetSWSMessage()
                                ->SendServerToPlayerSafeProjectileProjectile(
                                    pPlayer, oidSource, oidTarget, vStart, vEnd,
                                    nProjectileType, nProjectileFlags, nDelay,
                                    nSpellType, nSpellLevel, nSpellId);
                        }
                    }
                }
            }
        }
    }
}
// PC 0x004F7920 GOG 0x00507110 Xbox 0x001A5C00
void CSWSObject::BroadcastSafeProjectile(
    OBJECT_ID oidSource, OBJECT_ID oidTarget, const Vector& vStart,
    const Vector& vEnd, unsigned long nProjectileType, unsigned char nSpellType,
    unsigned long nSpellId, unsigned char nSpellLevel,
    unsigned char nCasterLevel, int nDelay, int nVisualEffect)
{

    const unsigned char INVALID_BASE_ITEM = 255;
    unsigned char nBaseItem = INVALID_BASE_ITEM;
    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    CSWSCreature* pSource = pServer->GetCreatureByGameObjectID(oidSource);
    if (pSource != NULL)
    {
        CSWInventory* pInventory = pSource->m_pInventory;
        CSWSItem* pWeapon = pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
        if (pWeapon != NULL)
        {
            nBaseItem = pWeapon->m_nBaseItem;
        }
    }

    CSWSArea* pArea = GetArea();
    if (pArea != NULL)
    {
        CExoArrayList<OBJECT_ID>* pObjects = &pArea->m_aGameObjects;
        if (pObjects != NULL)
        {
            for (int i = 0; i < pObjects->num; i++)
            {
                CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
                CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                    (*pObjects)[i]);
                if (pCreature != NULL)
                {
                    CSWSPlayer* pPlayer =
                        g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(
                            pCreature->m_nId);
                    if (pPlayer != NULL)
                    {
                        Vector vStartDistance;
                        vStartDistance.m_fX =
                            pCreature->m_vPosition.m_fX - vStart.m_fX;
                        vStartDistance.m_fY =
                            pCreature->m_vPosition.m_fY - vStart.m_fY;
                        vStartDistance.m_fZ =
                            pCreature->m_vPosition.m_fZ - vStart.m_fZ;
                        Vector vEndDistance;
                        vEndDistance.m_fX =
                            pCreature->m_vPosition.m_fX - vEnd.m_fX;
                        vEndDistance.m_fY =
                            pCreature->m_vPosition.m_fY - vEnd.m_fY;
                        vEndDistance.m_fZ =
                            pCreature->m_vPosition.m_fZ - vEnd.m_fZ;
                        float fRangeSquared =
                            CSWSArea::MAX_OBJECT_VISIBLE_DISTANCE *
                            CSWSArea::MAX_OBJECT_VISIBLE_DISTANCE;
                        if (vStartDistance.m_fX * vStartDistance.m_fX +
                                vStartDistance.m_fY * vStartDistance.m_fY +
                                vStartDistance.m_fZ * vStartDistance.m_fZ <=
                                    fRangeSquared ||
                            vEndDistance.m_fX * vEndDistance.m_fX +
                                vEndDistance.m_fY * vEndDistance.m_fY +
                                vEndDistance.m_fZ * vEndDistance.m_fZ <=
                                    fRangeSquared)
                        {
                            CServerExoApp* pServer =
                                g_pAppManager->m_pServerExoApp;
                            pServer->GetSWSMessage()
                                ->SendServerToPlayerSafeProjectileSpell(
                                    pPlayer, oidSource, oidTarget, vStart, vEnd,
                                    nProjectileType, nSpellType, nSpellId,
                                    nBaseItem, nSpellLevel, nCasterLevel,
                                    nDelay, nVisualEffect);
                        }
                    }
                }
            }
        }
    }
}
// PC 0x004F7B40 GOG 0x00507330 Xbox 0x001A5E00
void CSWSObject::SpellCastAndImpact(
    unsigned long nSpellId, const Vector& vTargetPosition,
    OBJECT_ID oidTarget, unsigned char nMultiClass,
    OBJECT_ID oidItem, BOOL bSpellCountered, BOOL bCounteringSpell,
    unsigned char nProjectilePathType, BOOL bInstantSpell)
{
    CExoString sScript;
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
    if (pSpell != NULL)
    {
        unsigned char nSpellType = nProjectilePathType ?
            SPELL_PROJECTILE_TYPE_CUSTOM_PATH : SPELL_PROJECTILE_TYPE_NORMAL;
        if (!m_bLastSpellCast)
        {
            int nForceCost = 0;
            int nForceBodyCost = 0;
            if (!bInstantSpell && AsSWSCreature() != NULL)
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(0, GetId());
                pData->SetObjectID(1, oidItem);
                pData->SetObjectID(2, oidTarget);
                pData->SetInteger(0, nSpellId);
                pData->SetInteger(1, pSpell->m_nForcePoints);
                short nAlignment = AsSWSCreature()->GetStats()->m_nGoodEvilAlignment;
                CSWSArea* pArea = AsSWSCreature()->GetArea();
                int nRoomForceRating = 0;
                if (pArea != NULL)
                {
                    CSWSCreature* pCreature = AsSWSCreature();
                    nRoomForceRating = pArea->GetRoomForceRating(pCreature->m_vPosition);
                }
                int nForceBodyLevel = -1;
                CSWSCreature* pCaster = AsSWSCreature();
                for (int i = 0; i < pCaster->m_appliedEffects.num; i++)
                {
                    CGameEffect* pEffect = pCaster->m_appliedEffects[i];
                    if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_FORCE_BODY)
                    {
                        nForceBodyLevel = pEffect->GetInteger(0);
                        break;
                    }
                }
                if (nForceBodyLevel != -1)
                {
                    int nPercent = 0;
                    int nFullCost = pSpell->GetAdjustedForcePoints(nAlignment,
                        AsSWSCreature()->GetInParty(), nRoomForceRating,
                        AsSWSCreature()->GetForm(), AsSWSCreature()->GetStats()->GetCHAMod());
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
                    default:
                        EXOXBOXASSERT(0);
                        break;
                    }
                    nForceCost = nPercent * nFullCost / 100;
                    nForceBodyCost = nForceCost;
                }
                else
                {
                    nForceCost = pSpell->GetAdjustedForcePoints(nAlignment,
                        AsSWSCreature()->GetInParty(), nRoomForceRating,
                        AsSWSCreature()->GetForm(), AsSWSCreature()->GetStats()->GetCHAMod());
                }
                pData->SetInteger(2, nForceCost);
                int nForcePoints = AsSWSCreature()->m_pStats->GetCurrentForcePoints();
                pData->SetInteger(3, nForcePoints);
                pData->SetInteger(4, nForceBodyCost);
                int nHitPoints = AsSWSCreature()->GetCurrentHitPoints(FALSE);
                pData->SetInteger(5, nHitPoints);
                BroadcastSpellData(pSpell, pData);
                delete pData;
            }

            CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()
                ->GetCreatureByGameObjectID(oidTarget);
            if (pTarget != NULL)
                BroadcastSafeProjectile(GetId(), oidTarget, m_vPosition,
                    pTarget->m_vPosition, m_nLastSpellProjectileTime,
                    nSpellType, nSpellId, 0, nProjectilePathType, 0, 0);
            else
                BroadcastSafeProjectile(GetId(), oidTarget, m_vPosition,
                    m_vLastSpellTarget, m_nLastSpellProjectileTime,
                    nSpellType, nSpellId, 0, nProjectilePathType, 0, 0);

            CSWSSpellScriptData* pScriptData = new CSWSSpellScriptData;
            pScriptData->m_nSpellId = nSpellId;
            pScriptData->m_sScript = pSpell->m_sImpactScript;
            pScriptData->m_oidTarget = oidTarget;
            pScriptData->m_vTargetPosition = vTargetPosition;
            pScriptData->m_oidCaster = m_nId;
            pScriptData->m_oidItem = oidItem;
            pScriptData->m_nFinalForceCost = nForceCost;
            if (GetArea() != NULL)
                pScriptData->m_oidArea = GetArea()->GetId();
            else
                pScriptData->m_oidArea = CGameObjectArray::INVALIDOBJID;
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()
                ->AddEventDeltaTime(0, m_nLastSpellProjectileTime, GetId(),
                    GetId(), CServerAIMaster::EVENT_SPELL_IMPACT, pScriptData);
        }
        m_bLastSpellCast = TRUE;
    }
}
// PC 0x004F7FE0 GOG 0x005077D0 Xbox 0x001A6220
OBJECT_ID CSWSObject::SpawnBodyBag()
{
    if (m_nObjectType != CGameObject::OBJECT_TYPE_CREATURE &&
        m_nObjectType != CGameObject::OBJECT_TYPE_PLACEABLE)
        return OBJECT_INVALID;

    CSWSCreature* pCreature = AsSWSCreature();
    CSWSPlaceable* pPlaceable = AsSWSPlaceable();
    CSWSPlaceable* pBodyBag = NULL;
    if (pCreature == NULL && pPlaceable == NULL)
        return OBJECT_INVALID;

    g_pAppManager->GetServerExoApp()->GetSWSMessage()
        ->SendServerToAllPlayersCreatureUpdate_StripEquippedItems(GetId());

    if (GetArea() == NULL)
        return OBJECT_INVALID;

    BOOL bCorpse = FALSE;
    int nAppearance;
    if (pCreature != NULL)
    {
        nAppearance = pCreature->GetBodyBagAppearance();
        int nBodyBag = pCreature->m_nBodyBag;
        if (nBodyBag == 0)
        {
            bool bFailed;
            {
                CExoString sColumn("BODY_BAG");
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                C2DA* pAppearance = p2DArrays->m_pAppearance;
                bFailed = !pAppearance->GetINTEntry(
                    pCreature->m_cAppearanceInfo.m_nAppearance, sColumn, &nBodyBag);
            }
            if (bFailed)
                nBodyBag = 0;
        }
        int nCorpse;
        BOOL bFoundCorpse;
        {
            CExoString sColumn("Corpse");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pBodyBag);
            C2DA* pBodyBagTable = p2DArrays->m_pBodyBag;
            bFoundCorpse = pBodyBagTable->GetINTEntry(
                nBodyBag, sColumn, &nCorpse);
        }
        if (bFoundCorpse)
            bCorpse = nCorpse != 0;
        if (!bCorpse && pCreature->GetItemCount(TRUE, FALSE, FALSE) == 0 &&
            pCreature->GetGold() == 0)
            return OBJECT_INVALID;
    }
    else if (pPlaceable != NULL)
    {
        if (pPlaceable->GetItemCount(FALSE) == 0)
            return OBJECT_INVALID;
        nAppearance = pPlaceable->GetBodyBagAppearance();
    }

    pBodyBag = new CSWSPlaceable(OBJECT_INVALID);
    if (pBodyBag == NULL)
        return OBJECT_INVALID;
    if (!pBodyBag->LoadBodyBag(nAppearance))
    {
        delete pBodyBag;
        return OBJECT_INVALID;
    }
    pBodyBag->AcquireItemsFromObject(GetId(), TRUE);
    pBodyBag->m_bIsBodyBag = TRUE;
    if (pCreature != NULL)
    {
        pBodyBag->m_oidBodyBagCreature = GetId();
        pBodyBag->m_bIsBodyBagVisible = FALSE;
    }

    CServerAIBodyBagInfo* pInfo = new CServerAIBodyBagInfo;
    if (pInfo == NULL)
    {
        delete pBodyBag;
        return OBJECT_INVALID;
    }
    pInfo->m_nBodyBagId = pBodyBag->GetId();
    Vector vPosition = m_vPosition;
    pInfo->m_vPosition = vPosition;

    CExoLocString lsName;
    int nName;
    if (pCreature != NULL)
    {
        BOOL bFoundName;
        {
            CExoString sColumn("Name");
            unsigned char nBodyBag = pCreature->m_nBodyBag;
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pBodyBagTable = p2DArrays->m_pBodyBag;
            bFoundName = pBodyBagTable->GetINTEntry(
                nBodyBag, sColumn, &nName);
        }
        if (bFoundName)
        {
            lsName.m_dwStringRef = nName;
            pBodyBag->m_lsLocName = lsName;
        }
    }
    else if (pPlaceable != NULL)
    {
        BOOL bFoundName;
        {
            CExoString sColumn("Name");
            unsigned char nBodyBag = pPlaceable->m_nBodyBag;
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pBodyBagTable = p2DArrays->m_pBodyBag;
            bFoundName = pBodyBagTable->GetINTEntry(
                nBodyBag, sColumn, &nName);
        }
        if (bFoundName)
        {
            lsName.m_dwStringRef = nName;
            pBodyBag->m_lsLocName = lsName;
        }
    }
    pBodyBag->m_bIsCorpse = bCorpse;
    pBodyBag->m_bDieWhenEmpty = !bCorpse;
    if (bCorpse)
    {
        CItemRepository* pRepository = pBodyBag->m_pcItemRepository;
        if (pRepository->m_lstItems.num <= 0u)
            pBodyBag->m_bHasInventory = FALSE;
    }
    pBodyBag->m_bPlotObject = !bCorpse;
    pBodyBag->SetOrientation(YawPitchRoll(Yaw(m_vOrientation), Pitch(m_vOrientation), 0.0f));
    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
        0, BODY_BAG_SPAWN_DELAY, GetId(), GetArea()->GetId(), CServerAIMaster::EVENT_SPAWN_BODY_BAG, pInfo);
    pBodyBag->m_bPartyInteract = TRUE;
    return pBodyBag->GetId();
}
// PC 0x004F4E30 GOG 0x00504620 Xbox 0x001A31B0
CSWSArea* CSWSObject::GetArea()
{
    CGameObject* pObject = NULL;

    CGameObjectArray* pArray = g_pAppManager->GetServerExoApp()->GetObjectArray();

    EXOXBOXASSERT(pArray);
    pArray->GetGameObject(m_oidArea, &pObject);
    if (pObject != NULL)
    {
        return pObject->AsSWSArea();
    }
    return NULL;
}
// PC 0x004F4E70 GOG 0x00504660 Xbox 0x001A3200
void CSWSObject::SetArea(CSWSArea* pArea)
{
    if (pArea != NULL)
    {
        m_oidArea = pArea->m_nId;
    }
    else
    {
        m_oidArea = CGameObjectArray::INVALIDOBJID;
    }
}
// PC 0x004F4EA0 GOG 0x00504690 Xbox 0x001A3230
unsigned char CSWSObject::GetGender()
{
    return CTlkTable::GENDER_MALE;
}
// PC 0x004F4EB0 GOG 0x005046A0 Xbox 0x001A3240
void CSWSObject::SetDialogDelay(float fDelay)
{
    g_pAppManager->m_pServerExoApp->GetWorldTimer()->GetWorldTime(
        &m_nDialogStartDay, &m_nDialogStartTime);

    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    pServerExoApp->GetWorldTimer()->AddWorldTimes(
        m_nDialogStartDay, m_nDialogStartTime, 0,
        (unsigned __int64)(CWorldTimer::MILLISECONDS_IN_SECOND * fDelay),
        &m_nDialogDelayCalendar, &m_nDialogDelayTimeOfDay);
}
// PC 0x004F4F30 GOG 0x00504720 Xbox 0x001A32C0
BOOL CSWSObject::RunDialogOneLiner(const CExoString& sDialogResRef,
                                   OBJECT_ID oidTokenTarget)
{
    CResRef cDialogResRef;
    CSWSDialog cDialog;
    CExoLocString lsText;
    CResRef cSound;
    CResRef cScript;
    unsigned char nGender = CTlkTable::GENDER_MALE;
    CGameObjectArray* pObjectArray =
        g_pAppManager->m_pServerExoApp->GetObjectArray();
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();

    if (sDialogResRef == "")
    {
        cDialogResRef = GetDialogResref();
    }
    else
    {
        cDialogResRef = sDialogResRef;
    }

    if (!(cDialogResRef == ""))
    {
        CResGFF* pGFF = new CResGFF(RESTYPE_DLG, "DLG ", cDialogResRef);
        if (!pGFF->m_bLoaded)
        {
            delete pGFF;
            return FALSE;
        }

        if (!cDialog.LoadDialog(pGFF, FALSE))
        {
            delete pGFF;
            return FALSE;
        }
        delete pGFF;

        if (!cDialog.GetStartEntryOneLiner(this, lsText, cSound, cScript))
        {
            return FALSE;
        }

        CGameObject* pTarget;
        if (pObjectArray->GetGameObject(oidTokenTarget, &pTarget) ==
                CGameObjectArray::SUCCESS &&
            pTarget->AsSWSObject() != NULL)
        {
            nGender = pTarget->AsSWSObject()->GetGender();
        }

        pMessage->SendServerToPlayerChatMultiLangMessage(
            CSWSMessage::CHAT_TYPE_MULTILANG, GetId(), lsText, oidTokenTarget,
            nGender, NULL, 0, FALSE, cSound, OBJECT_INVALID, 0);
        cDialog.RunScript(this, cScript);
        return TRUE;
    }
    return FALSE;
}
// PC 0x004F5190 GOG 0x00504980 Xbox 0x001A34C0
BOOL CSWSObject::ReplyDialog(unsigned long nEntry, unsigned long nReply,
                             BOOL bEscape, unsigned long oidSpeaker, BOOL bSkip)
{
    if (m_pDialog == NULL)
    {
        return FALSE;
    }

    if (!m_pDialog->HandleReply(nEntry, this, nReply, bEscape, oidSpeaker,
                               bSkip))
    {
        if (m_pDialog != NULL)
        {
            m_pDialog->RunEndConversationScript(this, FALSE);
            m_nDialogDelayCalendar = 0;
            m_nDialogDelayTimeOfDay = 0;
            m_bDialogStored = FALSE;
            m_bDialogEnded = TRUE;
        }
    }
    return TRUE;
}
// PC 0x004F5200 GOG 0x005049F0 Xbox 0x001A3530
BOOL CSWSObject::StopDialog()
{
    CSWSObject* pOwner;

    if (AsSWSCreature() != NULL)
    {
        AsSWSCreature()->SetLockOrientationToObject(
            CGameObjectArray::INVALIDOBJID, FALSE);
    }

    if (m_oidDialogOwner == OBJECT_INVALID)
    {
        return FALSE;
    }

    if (m_oidDialogOwner != m_nId)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;

        if (pServerExoApp->GetObjectArray()->GetGameObject(
                m_oidDialogOwner, (CGameObject**)&pOwner) ==
            CGameObjectArray::SUCCESS)
        {
            pOwner->RemoveObjectFromDialog(m_nId);
            m_oidDialogOwner = OBJECT_INVALID;
        }
        return TRUE;
    }

    if (m_pDialog == NULL)
    {
        return FALSE;
    }

    m_pDialog->RunEndConversationScript(this, FALSE);
    m_nDialogDelayCalendar = 0;
    m_nDialogDelayTimeOfDay = 0;
    m_bDialogStored = FALSE;
    m_bDialogPaused = FALSE;
    delete m_pDialog;
    m_pDialog = NULL;
    return TRUE;
}
// PC 0x004F52B0 GOG 0x00504AA0 Xbox 0x001A35E0
void CSWSObject::StopSoundPlayingInDialog()
{
    m_bDialogSoundStopped = TRUE;
    g_pAppManager->m_pClientExoApp->StopSoundPlayingInDialog();
}
// PC 0x004F52D0 GOG 0x00504AC0 Xbox 0x001A3600
OBJECT_ID CSWSObject::GetNearestObjectByName(const CExoString& sName,
                                               float fDistance)
{
    OBJECT_ID oidNearest = OBJECT_INVALID;
    BOOL bDistanceLimit = fDistance != 0.0f;
    float fNearestDistance = fDistance * fDistance;
    CSWSArea* pArea = GetArea();
    if (pArea == NULL || sName == "")
    {
        return OBJECT_INVALID;
    }

    Vector vPosition = m_vPosition;
    OBJECT_ID oidObject;
    BOOL bMore = pArea->GetFirstObjectInArea(oidObject);
    while (bMore == TRUE)
    {
        CGameObject* pGameObject;
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidObject, &pGameObject) != CGameObjectArray::SUCCESS)
        {
            bMore = pArea->GetNextObjectInArea(oidObject);
            continue;
        }
        CSWSObject* pObject = (CSWSObject*)pGameObject;
        Vector vObjectPosition = pObject->m_vPosition;
        if (pObject->GetArea() == pArea &&
            pObject->m_sTag.CompareNoCase(sName))
        {
            Vector vDifference = vObjectPosition - vPosition;
            float fDistanceSquared = vDifference * vDifference;
            if (!bDistanceLimit || fDistanceSquared <= fNearestDistance ||
                pObject->m_bForceAlwaysUpdate)
            {
                oidNearest = pObject->GetId();
                bDistanceLimit = TRUE;
                fNearestDistance = (float)sqrt(fDistanceSquared);
            }
        }
        bMore = pArea->GetNextObjectInArea(oidObject);
    }
    return oidNearest;
}

// Dead code: not in the PC executable
void CSWSObject::PlaySoundSet(CSWSPlayer* pPlayer, unsigned char nVoiceChat)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();

    if (pPlayer != NULL)
    {
        pMessage->SendServerToPlayerVoiceChat_Play(pPlayer, m_nId, nVoiceChat);
    }
    else
    {
        CExoLinkedList<CSWSClient>* pPlayerList =
            g_pAppManager->m_pServerExoApp->GetPlayerList();
        if (pPlayerList != NULL)
        {
            CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
            while (pPosition != NULL)
            {
                CSWSPlayer* pListPlayer =
                    (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
                if (pListPlayer != NULL)
                {
                    pMessage->SendServerToPlayerVoiceChat_Play(pListPlayer, m_nId,
                                                              nVoiceChat);
                }
                pPlayerList->GetNext(pPosition);
            }
        }
    }
}
// PC 0x004F54C0 GOG 0x00504CB0 Xbox 0x001A37E0
void CSWSObject::SetDialogOwner(OBJECT_ID oidOwner)
{
    m_oidDialogOwner = oidOwner;
}
// PC 0x004F54D0 GOG 0x00504CC0 Xbox 0x001A37F0
CScriptLocation CSWSObject::GetScriptLocation()
{
    CScriptLocation cLocation;

    cLocation.m_vPosition = m_vPosition;
    cLocation.m_vOrientation = m_vOrientation;
    return cLocation;
}
// PC 0x004F5530 GOG 0x00504D20 Xbox 0x001A3830
BOOL CSWSObject::GetDead()
{
    if (AsSWSCreature() != NULL &&
        AsSWSCreature()->m_nAreaWaitState != 0)
    {
        return ((CSWSObject*)AsSWSCreature())->GetCurrentHitPoints(0) <=
               -10;
    }
    else if (AsSWSCreature() != NULL)
    {
        return ((CSWSObject*)AsSWSCreature())->GetCurrentHitPoints(0) <=
               0;
    }
    else
    {
        return GetCurrentHitPoints(FALSE) <= 0;
    }
}
// PC 0x004F55B0 GOG 0x00504DA0 Xbox 0x001A38B0
void CSWSObject::BroadcastSpellData(CSWSpell* pSpell, CSWCCMessageData* pData)
{
    if (GetArea() != NULL)
    {
        OBJECT_ID oidPlayer =
            g_pAppManager->GetServerExoApp()->GetFirstPCObject();
        CSWSCreature* pCreature =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidPlayer);
        if (pCreature != NULL)
        {
            CSWSPlayer* pPlayer =
                g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPlayer);
            Vector vDistance = pCreature->m_vPosition - m_vPosition;
            if (pPlayer != NULL &&
                vDistance * vDistance <= SPELL_DATA_BROADCAST_RANGE_SQUARED)
            {
                if (AsSWSCreature() != NULL &&
                    pData->GetObjectID(CSWCCMessageData::SPELL_DATA_ITEM) != OBJECT_INVALID)
                {
                    CSWSItem* pItem =
                        g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(
                            pData->GetObjectID(CSWCCMessageData::SPELL_DATA_ITEM));
                    if (pItem != NULL)
                        pData->SetInteger(CSWCCMessageData::SPELL_DATA_BASE_ITEM,
                                          pItem->GetBaseItemType());
                }
                unsigned long nPlayerId = pPlayer->m_nPlayerId;
                g_pAppManager->GetServerExoApp()->GetSWSMessage()
                    ->SendServerToPlayerCCMessage(nPlayerId,
                        CSWSMessage::CC_MESSAGE_SPELL_DATA, pData, NULL);
            }
        }
    }
}
// PC 0x004F5700 GOG 0x00504EF0 Xbox 0x001A39D0
void CSWSObject::CalculateLastSpellProjectileTime(unsigned char nProjectileType)
{
    Vector vDistance;
    int nSpellId = m_nLastSpellId;
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
    if (pSpell == NULL)
        return;
    if (!pSpell->m_nProjectile)
    {
        m_nLastSpellProjectileTime = 0;
        return;
    }

    if (m_oidLastSpellTarget != CGameObjectArray::INVALIDOBJID)
    {
        CGameObject* pTarget;
        CGameObjectArray* pArray = g_pAppManager->m_pServerExoApp->GetObjectArray();
        if (pArray->GetGameObject(
                m_oidLastSpellTarget, &pTarget) == CGameObjectArray::SUCCESS)
            vDistance = ((CSWSObject*)pTarget)->m_vPosition - m_vPosition;
    }
    else
        vDistance = m_vLastSpellTarget - m_vPosition;

    float fSpeed = (float)log(magnitude(vDistance)) * 3.0f + 2.0f;
    if (nProjectileType == 0)
        nProjectileType = pSpell->m_nProjectileType;
    switch (nProjectileType)
    {
    case CSWSpell::PROJECTILE_TYPE_HOMING:
        fSpeed *= 2.0f;
        break;
    case CSWSpell::PROJECTILE_TYPE_HIGH_BALLISTIC:
        m_nLastSpellProjectileTime = SPELL_PROJECTILE_FIXED_TIME;
        return;
    case CSWSpell::PROJECTILE_TYPE_ACCELERATING:
        fSpeed *= 1.5f;
        break;
    case CSWSpell::PROJECTILE_TYPE_LINKED:
        fSpeed = magnitude(vDistance) * 0.5f;
        break;
    case CSWSpell::PROJECTILE_TYPE_BOUNCE:
        fSpeed *= 0.4f;
        break;
    }

    if (fSpeed <= 0.0f)
        m_nLastSpellProjectileTime = 1;
    else
    {
        m_nLastSpellProjectileTime = (unsigned long)(magnitude(vDistance) / fSpeed * 1000.0f);
        if (pSpell->m_nProjectileType == CSWSpell::PROJECTILE_TYPE_SPIRAL)
            m_nLastSpellProjectileTime += SPELL_PROJECTILE_EXTRA_DELAY;
    }
}
// PC 0x004F5920 GOG 0x00505110 Xbox 0x001A3C30
Vector CSWSObject::CalculateSpellRangedMissTarget(OBJECT_ID oidSource,
                                                 OBJECT_ID oidTarget)
{
    float fPersonalSpace = 0.5f;
    Vector vMiss;
    Vector vResult;
    CGameObject* pObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidSource);
    if (pObject == NULL || pObject->AsSWSObject() == NULL)
        return vResult;
    CSWSObject* pSource = pObject->AsSWSObject();
    pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pObject == NULL || pObject->AsSWSObject() == NULL)
        return vResult;
    CSWSObject* pTarget = pObject->AsSWSObject();
    if (pTarget->AsSWSCreature() != NULL)
    {
        g_pRules->Get2DArrays()->GetAppearance()->GetFLOATEntry(
            pTarget->AsSWSCreature()->GetStats()->GetAppearanceType(),
            "creperspace", &fPersonalSpace);
        fPersonalSpace -= 0.1f;
    }
    float fDistance =
        (float)(rand() % SPELL_RANGED_MISS_DISTANCE_STEPS + 1) / 1000.0f;
    Vector vDistanceToTarget = pSource->m_vPosition - pTarget->m_vPosition;
    if (vDistanceToTarget * vDistanceToTarget >
        SPELL_RANGED_MISS_LONG_DISTANCE_SQUARED)
    {
        Vector vDirection;
        vDirection = normalize(pSource->m_vPosition - pTarget->m_vPosition);
        float fAngle = (float)atan(vDirection.m_fY / vDirection.m_fX);
        if (rand() % 2)
            fAngle -= (float)(rand() % SPELL_RANGED_MISS_ANGLE_STEPS) / 1000.0f;
        else
            fAngle += (float)(rand() % SPELL_RANGED_MISS_ANGLE_STEPS) / 1000.0f;
        if (fAngle > TWO_PI)
            fAngle -= TWO_PI;
        if (fAngle < 0.0f)
            fAngle += TWO_PI;
        vMiss.m_fX = (float)cos(fAngle);
        vMiss.m_fY = (float)sin(fAngle);
        if (vDirection.m_fX < 0.0f)
            vMiss = -vMiss;
        vMiss *= fDistance;
        vMiss += pTarget->m_vPosition;
    }
    else
    {
        vMiss = pTarget->m_vPosition - pSource->m_vPosition;
        Vector vDirection;
        if (rand() % 2)
        {
            vDirection.m_fX = normalize(vMiss).m_fY;
            vDirection.m_fY = -normalize(vMiss).m_fX;
        }
        else
        {
            vDirection.m_fX = -normalize(vMiss).m_fY;
            vDirection.m_fY = normalize(vMiss).m_fX;
        }
        vDirection += fPersonalSpace * vDirection;
        Vector vDistance = pTarget->m_vPosition - pSource->m_vPosition;
        if (vDistance * vDistance >
            SPELL_RANGED_MISS_SCATTER_DISTANCE_SQUARED)
            vDirection += ((float)(rand() % (int)(fDistance * 1000.0f)) / 1000.0f) * vDirection;
        vMiss += vDirection;
        vMiss = normalize(vMiss) * ((float)(rand() % 10) + 10.0f);
        vMiss.m_fZ = pTarget->m_vPosition.m_fZ + 1.0f;
        vMiss += pTarget->m_vPosition;
    }
    return vResult;
}
// PC 0x004F5CB0 GOG 0x005054A0 Xbox 0x001A4080
void CSWSObject::SetLastHostileActor(OBJECT_ID oidActor, BOOL bForce)
{
    if (bForce == TRUE)
    {
        m_oidLastHostileActor = oidActor;
        return;
    }
    if (m_bPlotObject == TRUE)
    {
        m_oidLastHostileActor = OBJECT_INVALID;
        return;
    }

    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    CSWSObject* pObject = (CSWSObject*)pServer->GetGameObject(oidActor);
    if (pObject != NULL)
    {
        CSWSCreature* pCreature = NULL;
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT)
        {
            OBJECT_ID oidCreator = pObject->AsSWSAreaOfEffectObject()->m_oidCreator;
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            pCreature = pServer->GetCreatureByGameObjectID(oidCreator);
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE &&
                 pObject->m_nId != m_nId)
        {
            pCreature = pObject->AsSWSCreature();
        }

        if (pCreature != NULL &&
            ((CSWSObject*)pCreature)->GetDead() != TRUE &&
            pCreature->GetDeadTemp() != 1)
        {
            if (AsSWSCreature() != NULL && GetArea() != NULL)
            {
                int nFactionId = pCreature->m_pStats->m_nFactionId;
                if (nFactionId == AsSWSCreature()->m_pStats->m_nFactionId)
                {
                    return;
                }
            }
            m_oidLastHostileActor = pCreature->m_nId;
        }
        else
        {
            m_oidLastHostileActor = OBJECT_INVALID;
        }
    }
}

// Dead code: not in the PC executable
int CSWSObject::AnimationPause(unsigned short nAnimation)
{
    return nAnimation == 10000 || nAnimation == 10092;
}
// PC 0x004F5DB0 GOG 0x005055A0 Xbox 0x001A4180
int CSWSObject::AnimationWalking(unsigned short nAnimation)
{
    return nAnimation == 10002 || nAnimation == 10093 || nAnimation == 10133;
}

// Dead code: not in the PC executable
int CSWSObject::AnimationRunning(unsigned short nAnimation)
{
    return nAnimation == 10004 || nAnimation == 10094;
}
// PC 0x004F5DE0 GOG 0x005055D0 Xbox 0x001A41B0
void CSWSObject::SetDirtyFlag(unsigned long nFlag)
{
#ifdef _XBOX
    unsigned long nWord = nFlag >> 5;
    unsigned long nBit = nFlag - 32 * nWord;
    EXOXBOXASSERT(nWord <= 0);
    EXOXBOXASSERT(nBit <= 31);
    m_aDirtyFlags[nWord] |= 1 << nBit;
#else
    m_aDirtyFlags[nFlag >> 5] |= 1 << (nFlag - 32 * (nFlag >> 5));
#endif
}
// PC 0x004F5E10 GOG 0x00505600 Xbox 0x001A4200
BOOL CSWSObject::IsDirtyFlagSet(unsigned long nFlag)
{
#ifdef _XBOX
    unsigned long nWord = nFlag >> 5;
    unsigned long nBit = nFlag - 32 * nWord;
    EXOXBOXASSERT(nWord <= 0);
    EXOXBOXASSERT(nBit <= 31);
    return (m_aDirtyFlags[nWord] & (1 << nBit)) != 0;
#else
    return (m_aDirtyFlags[nFlag >> 5] & (1 << (nFlag - 32 * (nFlag >> 5)))) !=
           0;
#endif
}
// PC 0x004F5E40 GOG 0x00505630 Xbox 0x001A4250
void CSWSObject::ClearDirtyFlag(unsigned long nFlag)
{
#ifdef _XBOX
    unsigned long nWord = nFlag >> 5;
    unsigned long nBit = nFlag - 32 * nWord;
    EXOXBOXASSERT(nWord <= 0);
    EXOXBOXASSERT(nBit <= 31);
    m_aDirtyFlags[nWord] &= -1 - (1 << nBit);
#else
    m_aDirtyFlags[nFlag >> 5] &= -1 - (1 << (nFlag - 32 * (nFlag >> 5)));
#endif
}
// PC 0x004F5E70 GOG 0x00505660 Xbox 0x001A42A0
void CSWSObject::SetCurrentHitPoints(int nHitPoints)
{
    m_nCurrentHitPoints = nHitPoints;
    if (m_bMin1HP && nHitPoints < 1)
    {
        m_nCurrentHitPoints = 1;
    }
}
// PC 0x004F5EA0 GOG 0x00505690 Xbox 0x001A42D0
CSWCObject* CSWSObject::GetClientObject()
{
    if (m_pClientObject == NULL)
    {
        OBJECT_ID oidClient =
            g_pAppManager->m_pClientExoApp->ServerToClientObjectId(m_nId);
        CSWCObject* pObject =
            g_pAppManager->m_pClientExoApp->GetGameObject(oidClient);
        if (pObject != NULL)
        {
            m_pClientObject = pObject->AsSWCObject();
            if (m_pClientObject != NULL)
            {
                m_pClientObject->AttachmentFromServerObject(this);
            }
        }
    }
    return m_pClientObject;
}
// PC 0x004F5F00 GOG 0x005056F0 Xbox 0x001A4330
void CSWSObject::AttachmentFromClientObject(CSWCObject* pObject)
{
    m_pClientObject = pObject;
}
// PC 0x004F5F10 GOG 0x00505700 Xbox 0x001A4340
void CSWSObject::DetachFromClientObject()
{
    m_pClientObject = NULL;
}
// PC 0x004F5F20 GOG 0x00505710 Xbox 0x001A4350
void CSWSObject::DeleteDialog()
{
    if (m_pDialog != NULL)
    {
        delete m_pDialog;
        m_pDialog = NULL;
    }
    m_bDialogEnded = FALSE;
}
// PC 0x004F5F50 GOG 0x00505740 Xbox 0x001A4380
void CSWSObject::TimeStampCameraAnimation()
{
    m_nCameraAnimState = 0;
    m_nCameraTimeStamp =
        g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000;
}
// PC 0x004F5F80 GOG 0x00505770 Xbox 0x001A43B0
BOOL CSWSObject::ClearAction(CSWSObjectActionNode* pNode, BOOL bRemove)
{
    if (pNode->m_nActionId == 24)
    {
        g_pAppManager->m_pClientExoApp->GetInGameGui()->SetGlobalDialogState(0);
        return TRUE;
    }
    if (pNode->m_nActionId == 32)
    {
        m_bDialogPaused = FALSE;
    }
    return TRUE;
}
// PC 0x004F8440 GOG 0x00507C30 Xbox 0x001A65E0
BOOL CSWSObject::GetHasFeatEffectApplied(unsigned short nFeat)
{
    CSWFeat* pFeat = g_pRules->GetFeat(nFeat);

    if (pFeat == NULL)
    {
        return FALSE;
    }

    unsigned short nSpellId = pFeat->m_nSpellId;

    if (nSpellId != -1)
    {
        int nEffects = m_appliedEffects.num;

        for (int i = 0; i < nEffects; i++)
        {
            if (m_appliedEffects[i]->m_nSpellId == nSpellId)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
// PC 0x004F84A0 GOG 0x00507C90 Xbox 0x001A6640
void CSWSObject::ReportOverflow(int nType, int nTotal, int nLimit, BOOL bCritical)
{
    if (g_pAppManager->m_pServerExoApp->GetDebugMode() == TRUE)
    {
        CSWSMessage* pMessage =
            g_pAppManager->m_pServerExoApp->GetSWSMessage();
        CExoLinkedList<CSWSClient>* pPlayerList =
            g_pAppManager->m_pServerExoApp->GetPlayerList();
        if (pMessage != NULL && pPlayerList != NULL)
        {
            CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
            while (pPosition != NULL)
            {
                CSWSPlayer* pPlayer =
                    (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
                if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
                {
                    CSWSCreature* pCreature =
                        pPlayer->GetGameObject()->AsSWSCreature();
                    if (pCreature != NULL)
                    {
                        CSWCCMessageData* pData = new CSWCCMessageData;
                        pData->SetInteger(0, nTotal);
                        pData->SetInteger(1, nLimit);
                        pData->SetObjectID(0, OBJECT_INVALID);
                        pData->SetObjectID(1, m_nId);
                        pData->SetString(1, m_sTag);
                        if (nType == CSWSCreature::FEEDBACK_AI_UPDATE_TIME_OVERFLOW)
                        {
                            CServerAIMaster* pAIMaster =
                                g_pAppManager->m_pServerExoApp->GetServerAIMaster();
                            pData->SetString(2, pAIMaster->m_sLastEvent);
                            pData->SetInteger(2, pAIMaster->m_nLastEvent[5]);
                            pData->SetInteger(3,
                                pAIMaster->m_nLastEvent[0] + 2 *
                                (pAIMaster->m_nLastEvent[1] + 2 *
                                (pAIMaster->m_nLastEvent[2] + 2 *
                                (pAIMaster->m_nLastEvent[3] + 2 *
                                 pAIMaster->m_nLastEvent[4]))));
                        }
                        pCreature->SendFeedbackMessage(nType, pData);
                    }
                }
                pPlayerList->GetNext(pPosition);
            }
        }
    }
}
// PC 0x004F8660 GOG 0x00507E50 Xbox 0x001A67D0
void CSWSObject::SetFadeOutTime(unsigned long nFadeOutTime)
{
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    CSWSPlayer* pPlayer = pServerExoApp->GetClientObjectByObjectId(
        pServerExoApp->GetPlayerCreatureId());

    if (pPlayer != NULL)
    {
        CExoLinkedListNode* pNode =
            pPlayer->m_pActiveObjectsLastUpdate->GetHeadPos();

        while (pNode != NULL)
        {
            CLastUpdateObject* pLastUpdateObject =
                pPlayer->m_pActiveObjectsLastUpdate->GetAtPos(pNode);

            if (pLastUpdateObject->m_oidObject == m_nId)
            {
                pLastUpdateObject->m_nFadeOutTime = nFadeOutTime;
                return;
            }
            pPlayer->m_pActiveObjectsLastUpdate->GetNext(pNode);
        }
    }
    m_nFadeOutTime = nFadeOutTime;
}
// PC 0x004F86E0 GOG 0x00507ED0 Xbox 0x001A6850
void CSWSObject::SetDeleteNoFade(BOOL bDeleteNoFade)
{
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    CSWSPlayer* pPlayer = pServerExoApp->GetClientObjectByObjectId(
        pServerExoApp->GetPlayerCreatureId());

    if (pPlayer != NULL)
    {
        CExoLinkedListNode* pNode =
            pPlayer->m_pActiveObjectsLastUpdate->GetHeadPos();

        while (pNode != NULL)
        {
            CLastUpdateObject* pLastUpdateObject =
                pPlayer->m_pActiveObjectsLastUpdate->GetAtPos(pNode);

            if (pLastUpdateObject->m_oidObject == m_nId)
            {
                pLastUpdateObject->m_bDeleteNoFade = bDeleteNoFade;
                return;
            }
            pPlayer->m_pActiveObjectsLastUpdate->GetNext(pNode);
        }
    }
    m_bDeleteNoFade = bDeleteNoFade;
}
// PC 0x004F8760 GOG 0x00507F50 Xbox 0x001A68D0
void CSWSObject::SetKeepCorpse(BOOL bKeepCorpse)
{
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    CSWSPlayer* pPlayer = pServerExoApp->GetClientObjectByObjectId(
        pServerExoApp->GetPlayerCreatureId());

    if (pPlayer != NULL)
    {
        CExoLinkedListNode* pNode =
            pPlayer->m_pActiveObjectsLastUpdate->GetHeadPos();

        while (pNode != NULL)
        {
            CLastUpdateObject* pLastUpdateObject =
                pPlayer->m_pActiveObjectsLastUpdate->GetAtPos(pNode);

            if (pLastUpdateObject->m_oidObject == m_nId)
            {
                pLastUpdateObject->m_bKeepCorpse = bKeepCorpse;
                return;
            }
            pPlayer->m_pActiveObjectsLastUpdate->GetNext(pNode);
        }
    }
    m_bKeepCorpse = bKeepCorpse;
}
// PC 0x004F87E0 GOG 0x00507FD0 Xbox 0x001A6A30
void CSWSObject::AddAction(
    unsigned long nActionType, unsigned short nGroupId,
    unsigned long nParamType1, void* pParameter1, unsigned long nParamType2,
    void* pParameter2, unsigned long nParamType3, void* pParameter3,
    unsigned long nParamType4, void* pParameter4, unsigned long nParamType5,
    void* pParameter5, unsigned long nParamType6, void* pParameter6,
    unsigned long nParamType7, void* pParameter7, unsigned long nParamType8,
    void* pParameter8, unsigned long nParamType9, void* pParameter9,
    unsigned long nParamType10, void* pParameter10, unsigned long nParamType11,
    void* pParameter11, unsigned long nParamType12, void* pParameter12,
    unsigned long nParamType13, void* pParameter13)
{
    CSWSObjectActionNode* pNode = new CSWSObjectActionNode;

    unsigned short nNewGroupId;

    pNode->m_nActionId = nActionType;
    nNewGroupId = nGroupId;
    pNode->m_bInterruptable = TRUE;
    if (nGroupId == ACTION_GROUP_NEW)
    {
        nNewGroupId = m_nNextGroupId;
        m_nNextGroupId = nNewGroupId + 1;
        if (m_nNextGroupId == ACTION_GROUP_NEW)
        {
            m_nNextGroupId = 0;
        }
        m_nLastGroupId = nNewGroupId;
        pNode->m_nGroupActionId = nNewGroupId;
    }
    else if (nGroupId == ACTION_GROUP_LAST)
    {
        pNode->m_nGroupActionId = m_nLastGroupId;
    }
    else
    {
        pNode->m_nGroupActionId = nNewGroupId;
    }
    if (nParamType1 != 0)
    {
        AddActionNodeParameter(pNode, 0, nParamType1, pParameter1);
        if (nParamType2 != 0)
        {
            AddActionNodeParameter(pNode, 1, nParamType2, pParameter2);
            if (nParamType3 != 0)
            {
                AddActionNodeParameter(pNode, 2, nParamType3, pParameter3);
                if (nParamType4 != 0)
                {
                    AddActionNodeParameter(pNode, 3, nParamType4, pParameter4);
                    if (nParamType5 != 0)
                    {
                        AddActionNodeParameter(pNode, 4, nParamType5, pParameter5);
                        if (nParamType6 != 0)
                        {
                            AddActionNodeParameter(pNode, 5, nParamType6,
                                                   pParameter6);
                            if (nParamType7 != 0)
                            {
                                AddActionNodeParameter(pNode, 6, nParamType7,
                                                       pParameter7);
                                if (nParamType8 != 0)
                                {
                                    AddActionNodeParameter(
                                        pNode, 7, nParamType8, pParameter8);
                                    if (nParamType9 != 0)
                                    {
                                        AddActionNodeParameter(
                                            pNode, 8, nParamType9, pParameter9);
                                        if (nParamType10 != 0)
                                        {
                                            AddActionNodeParameter(pNode, 9,
                                                                   nParamType10,
                                                                   pParameter10);
                                            if (nParamType11 != 0)
                                            {
                                                AddActionNodeParameter(
                                                    pNode, 10, nParamType11,
                                                    pParameter11);
                                                if (nParamType12 != 0)
                                                {
                                                    AddActionNodeParameter(
                                                        pNode, 11, nParamType12,
                                                        pParameter12);
                                                    if (nParamType13 != 0)
                                                    {
                                                        AddActionNodeParameter(
                                                            pNode, 12,
                                                            nParamType13,
                                                            pParameter13);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    m_lQueuedActions.AddTail(pNode);

    TestActionList();
}

// Dead code: not in the PC executable
int RemoveFromObjectDialog(CSWSObject* pObject, OBJECT_ID oidObject)
{
    return pObject->RemoveObjectFromDialog(oidObject);
}

#ifdef _XBOX

unsigned short CSWSObject::GetActionByGroupId(unsigned short nGroupId,  // Xbox 0x001A4470
                                              CSWSObjectActionNode** ppNode)
{
    *ppNode = NULL;
    unsigned short nActionType = 0xffff;

    if (m_lQueuedActions.GetHeadPos() == NULL)
    {
        return 0xffff;
    }

    CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos();
    CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pPos);
    BOOL bFound = FALSE;

    while (pAction != NULL)
    {
        if (pAction->m_nGroupActionId == nGroupId)
        {
            bFound = TRUE;
            if (GetAcceptableAction(pAction->m_nActionId) == 1)
            {
                nActionType = pAction->m_nActionId;
                *ppNode = pAction;
            }
        }
        else if (bFound == TRUE)
        {
            break;
        }
        pAction = m_lQueuedActions.GetNext(pPos);
    }
    return nActionType;
}

CExoLinkedListNode* CSWSObject::GetPositionByGroupIndex(int nIndex)  // Xbox 0x001A4510
{
    int nGroup = 0;

    if (m_lQueuedActions.GetHeadPos() == NULL)
    {
        return NULL;
    }

    CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos();
    CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pPos);
    unsigned short nGroupId = pAction->m_nGroupActionId;

    if (nIndex == 0)
    {
        return pPos;
    }

    while (1)
    {
        if (pAction->m_nGroupActionId != nGroupId)
        {
            nGroupId = pAction->m_nGroupActionId;
            nGroup++;
        }
        if (nGroup == nIndex)
        {
            break;
        }
        pAction = m_lQueuedActions.GetNext(pPos);
        if (pAction == NULL)
        {
            return NULL;
        }
    }
    return pPos;
}

void CSWSObject::RemoveGroup(unsigned short nGroupId)  // Xbox 0x001A4660
{
    CExoLinkedListNode* pNode;

    if (m_lQueuedActions.GetHeadPos() != NULL)
    {
        CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos();
        CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pPos);

        while (pPos != NULL)
        {
            pNode = pPos;
            if (pAction->m_nGroupActionId == nGroupId)
            {
                CSWSObjectActionNode* pRemove = pAction;
                pAction = m_lQueuedActions.GetNext(pPos);
                m_lQueuedActions.Remove(pNode);
                if (pRemove != NULL)
                {
                    delete pRemove;
                }
            }
            else
            {
                pAction = m_lQueuedActions.GetNext(pPos);
            }
        }
    }
}

#endif
