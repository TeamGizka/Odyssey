///////////////////////////////////////////////////////////////////////////////
//  csoundobject.cpp
//
//  The sound objects of an area: a sound cue placed in the world.
///////////////////////////////////////////////////////////////////////////////

#include "csoundobject.h"
#include "cressoundobject.h"
#include "artplaceable.h"
#include "aimaster.h"
#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"

// PC 0x004F95D0
CSoundObject::CSoundObject()
{
    SetParents();
}

// PC 0x004F9650
CSoundObject::~CSoundObject()
{
}

// PC 0x004F96D0
void CSoundObject::Clean()
{
    CGameObject::Clean();
    if (m_pDebugModel != NULL)
    {
        delete m_pDebugModel;
        m_pDebugModel = NULL;
    }
}

// PC 0x004F9700
void CSoundObject::Init()
{
    CGameObject::Init();
    m_bActive = TRUE;
    m_pDebugModel = NULL;
    m_fVolume = -1.0f;
    m_bShowDebugModel = FALSE;
}

// PC 0x004F9730
void CSoundObject::EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData,
                                unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    cData.Free();
}

BOOL CSoundObject::AIUpdate()
{
    return TRUE;
}

void CSoundObject::UpdateTimeOfDay()
{
    m_bActive = TRUE;
}

// PC 0x004F9780
void CSoundObject::SetPosition(const Vector& vPosition)
{
    m_cPositional.SetPosition(vPosition);
    if (m_bShowDebugModel && m_pDebugModel != NULL)
    {
        m_pDebugModel->SetPosition(vPosition);
    }
}

// PC 0x004F97B0
BOOL CSoundObject::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = TRUE;
    if (!CGameObject::Load(pRes, pStruct))
    {
        return FALSE;
    }
    m_sSoundCue = pRes->ReadFieldCExoString(pStruct, "SoundCue", bSuccess, "");
    m_fVolume = pRes->ReadFieldFLOAT(pStruct, "Volume", bSuccess, -1.0f);
    m_bActive = pRes->ReadFieldBYTE(pStruct, "Active", bSuccess, 0);
    return TRUE;
}

// PC 0x004F98C0
BOOL CSoundObject::Save(CResGFF* pRes, CResStruct* pStruct)
{
    if (!CGameObject::Save(pRes, pStruct))
    {
        return FALSE;
    }
    {
        CExoString sDefault("");
        if (!(m_sSoundCue == sDefault))
        {
            pRes->WriteFieldCExoString(pStruct, m_sSoundCue, "SoundCue");
        }
    }
    float fVolume = m_fVolume;
    if (fVolume != -1.0f)
    {
        pRes->WriteFieldFLOAT(pStruct, fVolume, "Volume");
    }
    BOOL bActive = m_bActive;
    if ((unsigned char)bActive)
    {
        pRes->WriteFieldBYTE(pStruct, bActive, "Active");
    }
    return TRUE;
}

// PC 0x004F99B0
void CSoundObject::Activate()
{
    if (!m_cSoundCue.IsPlaying())
    {
        m_cSoundCue.Stop(TRUE);
        SoundSource_PlayCue(&m_cSoundCue, m_sSoundCue, 0xFFFFFFFF, m_fVolume);
        m_bActive = TRUE;
    }
}

// PC 0x004F9A00
void CSoundObject::Stop()
{
    m_cSoundCue.Stop(TRUE);
    m_bActive = FALSE;
    if (m_bShowDebugModel)
    {
        CResRef("VCO_ATO2RED");
    }
}

void CSoundObject::EnableVisualization(BOOL bEnable)
{
    if (m_pDebugModel)
    {
        delete m_pDebugModel;
        m_pDebugModel = NULL;
    }
    if (bEnable)
    {
        m_pDebugModel = new CArtPlaceable;
    }
    m_bShowDebugModel = bEnable;
}

// PC 0x004F9A40
void CSoundObject::Update()
{
    DefaultUpdate();
    if (m_nRoom >= 0)
    {
        m_bActive = TRUE;
        AIUpdate();
    }
}

// PC 0x004F9AC0
void CSoundObject::CreateStaticCResObject()
{
    m_pStaticCResObject = g_pExoResMan->GetResObject(m_cResRef, RESTYPE_SND);
    if (!m_pStaticCResObject)
    {
        m_pStaticCResObject = new CResSoundObject();
        strncpy(((CResSoundObject*)m_pStaticCResObject)->m_szFileType, "SND ", 4);
        g_pExoResMan->SetResObject(m_cResRef, RESTYPE_SND, m_pStaticCResObject);
    }
    m_pStaticCResObject->Demand();
}

char* VisibleSoundObjects(char* sArguments)
{
    BOOL bEnable = atoi(sArguments);
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (!pArea)
    {
        return "Could not get area for VisibleSoundObjects";
    }
    if (!bEnable)
    {
        return "System Disabled";
    }
    AurPostString("Sound Object Visualization System", 24, 3, 12.2f);
    AurPostString("Color Code", 35, 5, 9.0f);
    AurPostString("Yellow = Deactivated", 27, 7, 9.2f);
    AurPostString("Red    = Active not playing", 27, 8, 9.4f);
    AurPostString("Blue   = Active playing", 27, 9, 9.6f);
    AurPostString("Purple = Active looping", 27, 10, 9.8f);
    return "System Enabled";
}
