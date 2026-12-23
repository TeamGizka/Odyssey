#include "nwcspellvisual.h"
#include "exobase.h"
#include "nwcanimbase.h"
#include "nwcobject.h"
#include <string.h>
// PC 0x006EFCB0 GOG 0x006EF8A0 Xbox 0x000BEE90
CSWCSpellCastVisual::CSWCSpellCastVisual()
{
    m_pHeadConjureVisual = NULL;
    m_pHandConjureVisual = NULL;
    m_pGroundConjureVisual = NULL;
    m_pHeadCastVisual = NULL;
    m_pHandCastVisual = NULL;
    m_pGroundCastVisual = NULL;
    m_nConjureTime = 0;
    m_nCastTime = 0;
    m_bTimerRunning = FALSE;
    m_bHeadConjureFaded = FALSE;
    m_bHandConjureFaded = FALSE;
    m_bGroundConjureFaded = FALSE;
}
// PC 0x006EFCE0 GOG 0x006EF8D0 Xbox 0x000BEEC0
void CSWCSpellCastVisual::UnloadConjureVisual()
{
    if (m_pHeadConjureVisual != NULL)
    {
        m_pHeadConjureVisual->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
        delete m_pHeadConjureVisual;
        m_pHeadConjureVisual = NULL;
    }
    if (m_pHandConjureVisual != NULL)
    {
        m_pHandConjureVisual->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
        delete m_pHandConjureVisual;
        m_pHandConjureVisual = NULL;
    }
    if (m_pGroundConjureVisual != NULL)
    {
        m_pGroundConjureVisual->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
        delete m_pGroundConjureVisual;
        m_pGroundConjureVisual = NULL;
    }
}
// PC 0x006EFD60 GOG 0x006EF950 Xbox 0x000BEF40
void CSWCSpellCastVisual::UnloadCastVisual()
{
    if (m_pHeadCastVisual != NULL)
    {
        m_pHeadCastVisual->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
        delete m_pHeadCastVisual;
        m_pHeadCastVisual = NULL;
    }
    if (m_pHandCastVisual != NULL)
    {
        m_pHandCastVisual->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
        delete m_pHandCastVisual;
        m_pHandCastVisual = NULL;
    }
    if (m_pGroundCastVisual != NULL)
    {
        m_pGroundCastVisual->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
        delete m_pGroundCastVisual;
        m_pGroundCastVisual = NULL;
    }
}
// PC 0x006EFDE0 GOG 0x006EF9D0 Xbox 0x000BEFC0
void CSWCSpellCastVisual::UpdateTimer(unsigned long nTime)
{
    if (m_bHeadConjureFaded)
    {
        if (m_pHeadConjureVisual != NULL)
        {
            m_pHeadConjureVisual->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
            delete m_pHeadConjureVisual;
            m_pHeadConjureVisual = NULL;
        }
    }
    if (m_bHandConjureFaded)
    {
        if (m_pHandConjureVisual != NULL)
        {
            m_pHandConjureVisual->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
            delete m_pHandConjureVisual;
            m_pHandConjureVisual = NULL;
        }
    }
    if (m_bGroundConjureFaded)
    {
        if (m_pGroundConjureVisual != NULL)
        {
            m_pGroundConjureVisual->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
            delete m_pGroundConjureVisual;
            m_pGroundConjureVisual = NULL;
        }
    }
    if (m_bTimerRunning)
    {
        if (m_nConjureTime == 0 && m_nCastTime == 0)
        {
            m_bTimerRunning = FALSE;
        }
        else if (m_nConjureTime > 0)
        {
            if (m_nConjureTime <= nTime)
            {
                UnloadConjureVisual();
                m_nConjureTime = 0;
            }
            else
            {
                m_nConjureTime -= nTime;
            }
        }
        else if (m_nCastTime > 0)
        {
            if (m_nCastTime <= nTime)
            {
                UnloadCastVisual();
                m_nCastTime = 0;
                m_bTimerRunning = FALSE;
            }
            else
            {
                m_nCastTime -= nTime;
            }
        }
    }
}
// PC 0x006EFEC0 GOG 0x006EFAB0 Xbox 0x000BF0A0
void FadeAnimDoneEvent(CAurObject* pObject, char*, void* pData)
{
    CSWCSpellCastVisual* pVisual = static_cast<CSWCSpellCastVisual*>(pData);
    if (pVisual != NULL)
    {
        if (pObject == pVisual->m_pHeadConjureVisual)
        {
            pVisual->m_bHeadConjureFaded = TRUE;
        }
        if (pObject == pVisual->m_pHandConjureVisual)
        {
            pVisual->m_bHandConjureFaded = TRUE;
        }
        if (pObject == pVisual->m_pGroundConjureVisual)
        {
            pVisual->m_bGroundConjureFaded = TRUE;
        }
    }
}
// PC 0x006EFEF0 GOG 0x006EFAE0 Xbox 0x000BF0D0
CSWCSpellCastVisual::~CSWCSpellCastVisual()
{
    UnloadConjureVisual();
    UnloadCastVisual();
}
// PC 0x006EFF00 GOG 0x006EFAF0 Xbox 0x000BF0E0
BOOL CSWCSpellCastVisual::LoadConjureVisual(
    CResRef cHeadVisual, CResRef cHandVisual, CResRef cGroundVisual,
    CResRef cSound, CResRef cVocalization, CSWCCreature* pCreature)
{
    CExoString sVisual;
    CSWCObject* pObject = reinterpret_cast<CSWCObject*>(pCreature);

    UnloadConjureVisual();
    cHeadVisual.CopyToString(sVisual);
    if (sVisual.GetLength() > 0)
    {
        m_pHeadConjureVisual =
            NewCAurObject((char*)sVisual.CStr(), "conjurevisual", 0, 0);
        if (m_pHeadConjureVisual != NULL)
        {
            m_bHeadConjureFaded = FALSE;
            m_pHeadConjureVisual->RegisterCallBack(
                FadeAnimDoneEvent, "donefade", this, 9999.0f, 0);
            m_pHeadConjureVisual->AttachToObject(pObject->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE),
                                                 "headconjure", 0);
            m_pHeadConjureVisual->PlayAnimation("conjure01", 1.0f, 0, 0.0f);
        }
    }
    cHandVisual.CopyToString(sVisual);
    if (sVisual.GetLength() > 0)
    {
        m_pHandConjureVisual =
            NewCAurObject((char*)sVisual.CStr(), "conjurevisual", 0, 0);
        if (m_pHandConjureVisual != NULL)
        {
            m_bHandConjureFaded = FALSE;
            m_pHandConjureVisual->RegisterCallBack(
                FadeAnimDoneEvent, "donefade", this, 9999.0f, 0);
            m_pHandConjureVisual->AttachToObject(pObject->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE),
                                                 "handconjure", 0);
            m_pHandConjureVisual->PlayAnimation("conjure01", 1.0f, 0, 0.0f);
        }
    }
    cGroundVisual.CopyToString(sVisual);
    if (sVisual.GetLength() > 0)
    {
        m_pGroundConjureVisual =
            NewCAurObject((char*)sVisual.CStr(), "conjuregroundvisual", 0, 0);
        if (m_pGroundConjureVisual != NULL)
        {
            m_bGroundConjureFaded = FALSE;
            m_pGroundConjureVisual->RegisterCallBack(
                FadeAnimDoneEvent, "donefade", this, 9999.0f, 0);
            m_pGroundConjureVisual->AttachToObject(pObject->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE),
                                                   "root", 0);
            m_pGroundConjureVisual->PlayAnimation("conjure01", 1.0f, 0, 0.0f);
        }
    }

    Quaternion qOrientation;
    qOrientation.m_fZ = 0.0f;
    qOrientation.m_fY = 0.0f;
    qOrientation.m_fX = 0.0f;
    qOrientation.m_fW = 1.0f;
    Vector vPosition;
    CAurObject* pModel = pObject->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
    if (pModel == NULL ||
        pModel->GetPartPosition("handconjure", &vPosition, &qOrientation) == 0)
    {
        vPosition = pObject->m_vPosition;
    }
    if (*cSound.GetResRef() != 0)
    {
        g_pExoSound->Play3DOneShotSound(cSound, vPosition, 1.5f, 13, 0, 0, 0.0f,
                                        0.0f);
    }
    if (*cVocalization.GetResRef() != 0)
    {
        g_pExoSound->Play3DOneShotSound(cVocalization, vPosition, 1.5f, 13, 0,
                                        0, 0.0f, 0.0f);
    }
    return TRUE;
}
// PC 0x006F0250 GOG 0x006EFE40 Xbox 0x000BF420
BOOL CSWCSpellCastVisual::LoadCastVisual(CResRef cHeadVisual,
                                         CResRef cHandVisual,
                                         CResRef cGroundVisual,
                                         CSWCCreature* pCreature)
{
    char sVisual[20];
    CSWCObject* pObject = reinterpret_cast<CSWCObject*>(pCreature);

    UnloadCastVisual();
    cHeadVisual.CopyToString(sVisual);
    if (strlen(sVisual) != 0)
    {
        m_pHeadCastVisual =
            NewCAurObject(sVisual, "castvisual", 0, 0);
        if (m_pHeadCastVisual != NULL)
        {
            m_pHeadCastVisual->AttachToObject(pObject->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE),
                                              "headconjure", 0);
            m_pHeadCastVisual->PlayAnimation("cast01", 1.0f, 1, 0.0f);
        }
    }
    cHandVisual.CopyToString(sVisual);
    if (strlen(sVisual) != 0)
    {
        m_pHandCastVisual =
            NewCAurObject(sVisual, "castvisual", 0, 0);
        if (m_pHandCastVisual != NULL)
        {
            m_pHandCastVisual->AttachToObject(pObject->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE),
                                              "handconjure", 0);
            m_pHandCastVisual->PlayAnimation("cast01", 1.0f, 1, 0.0f);
        }
    }
    cGroundVisual.CopyToString(sVisual);
    if (strlen(sVisual) != 0)
    {
        m_pGroundCastVisual =
            NewCAurObject(sVisual, "castgroundvisual", 0, 0);
        if (m_pGroundCastVisual != NULL)
        {
            m_pGroundCastVisual->AttachToObject(pObject->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE),
                                                "root", 0);
            m_pGroundCastVisual->PlayAnimation("cast01", 1.0f, 1, 0.0f);
        }
    }
    if (m_pHandConjureVisual != NULL)
    {
        m_pHandConjureVisual->PlayAnimation("fade", 1.0f, 1, 0.0f);
    }
    if (m_pHeadConjureVisual != NULL)
    {
        m_pHeadConjureVisual->PlayAnimation("fade", 1.0f, 1, 0.0f);
    }
    if (m_pGroundConjureVisual != NULL)
    {
        m_pGroundConjureVisual->PlayAnimation("fade", 1.0f, 1, 0.0f);
    }
    return TRUE;
}

// Dead code: not in the PC executable
void CSWCSpellCastVisual::SetConjureDone(CAurObject* pObject)
{
    if (pObject == m_pHeadConjureVisual)
    {
        m_bHeadConjureFaded = TRUE;
    }
    if (pObject == m_pHandConjureVisual)
    {
        m_bHandConjureFaded = TRUE;
    }
    if (pObject == m_pGroundConjureVisual)
    {
        m_bGroundConjureFaded = TRUE;
    }
}
