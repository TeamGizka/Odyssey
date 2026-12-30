///////////////////////////////////////////////////////////////////////////////
//  controllerrumble.cpp
//
//  The rumble of the controller: patterns read from rumble.2da and
//  movierumble.2da, played on the two motors.
///////////////////////////////////////////////////////////////////////////////

#include "controllerrumble.h"
#include "exo2da.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"

// How long a SetRumble call holds the motors
#define RUMBLE_DURATION             600000

CRumbleMotorData::CRumbleMotorData()
{
    m_pMagnitudes = NULL;
    m_pTimes = NULL;
    m_nNumSamplePoints = 0;
    m_nCurrentSample = 0;
}

// PC 0x00510970
void CRumbleMotorData::SetNumSamplePoints(int nNumSamplePoints)
{
    if (nNumSamplePoints <= 1)
    {
        m_nNumSamplePoints = 0;
        if (m_pMagnitudes)
        {
            delete[] m_pMagnitudes;
            m_pMagnitudes = NULL;
        }
        if (m_pTimes)
        {
            delete[] m_pTimes;
            m_pTimes = NULL;
        }
    }
    else
    {
        m_nNumSamplePoints = nNumSamplePoints;
        m_pMagnitudes = new float[nNumSamplePoints];
        m_pTimes = new float[m_nNumSamplePoints];
        for (int nSample = 0; nSample < m_nNumSamplePoints; nSample++)
        {
            m_pMagnitudes[nSample] = 0.0f;
            m_pTimes[nSample] = 0.0f;
        }
    }
}

void CRumbleMotorData::SetSamplePoint(int nSample, float fMagnitude, float fTime)
{
    if (nSample >= 0 && nSample < m_nNumSamplePoints && m_pTimes && m_pMagnitudes)
    {
        m_pMagnitudes[nSample] = fMagnitude;
        m_pTimes[nSample] = fTime;
    }
}

// PC 0x00510A00
float CRumbleMotorData::GetMagnitude(float fTime, BOOL bLooping)
{
    if (m_pTimes == NULL || m_pMagnitudes == NULL)
    {
        return 0.0f;
    }
    if (bLooping)
    {
        while (fTime > m_pTimes[m_nNumSamplePoints - 1])
        {
            fTime -= m_pTimes[m_nNumSamplePoints - 1];
        }
    }
    else if (fTime > m_pTimes[m_nNumSamplePoints - 1])
    {
        return 0.0f;
    }

    // From the last sample found to the end, then from the start
    BOOL bFound = FALSE;
    int nSample;
    for (nSample = m_nCurrentSample; nSample < m_nNumSamplePoints - 1; nSample++)
    {
        if (bFound)
        {
            break;
        }
        if (fTime >= m_pTimes[nSample] && fTime < m_pTimes[nSample + 1])
        {
            bFound = TRUE;
            m_nCurrentSample = nSample;
        }
    }
    for (nSample = 0; nSample < m_nCurrentSample; nSample++)
    {
        if (bFound)
        {
            break;
        }
        if (fTime >= m_pTimes[nSample] && fTime < m_pTimes[nSample + 1])
        {
            bFound = TRUE;
            m_nCurrentSample = nSample;
        }
    }
    if (!bFound)
    {
        return 0.0f;
    }
    return (fTime - m_pTimes[m_nCurrentSample]) / (m_pTimes[m_nCurrentSample + 1] - m_pTimes[m_nCurrentSample]) *
           (m_pMagnitudes[m_nCurrentSample + 1] - m_pMagnitudes[m_nCurrentSample]) + m_pMagnitudes[m_nCurrentSample];
}

// PC 0x00510B40
CRumblePattern::CRumblePattern()
{
    m_bLooping = FALSE;
}

// PC 0x00510B70
CRumblePattern::~CRumblePattern()
{
    m_cLeftMotor.SetNumSamplePoints(0);
    m_cRightMotor.SetNumSamplePoints(0);
}

// PC 0x00510C10
void CRumblePattern::LoadPattern(int nRow, C2DA* p2DA)
{
    if (nRow < p2DA->GetNumRows())
    {
        CExoString sColumn;
        p2DA->GetCExoStringEntry(nRow, "Movie", &m_sMovie);
        m_sMovie = m_sMovie.UpperCase();
        p2DA->GetINTEntry(nRow, "Looping", &m_bLooping);

        float fMagnitude;
        float fTime;
        int nSamples;
        p2DA->GetINTEntry(nRow, "LSamples", &nSamples);
        m_cLeftMotor.SetNumSamplePoints(nSamples);
        int nSample;
        for (nSample = 0; nSample < m_cLeftMotor.GetNumSamplePoints(); nSample++)
        {
            sColumn.Format("LMagnitude%d", nSample + 1);
            p2DA->GetFLOATEntry(nRow, sColumn, &fMagnitude);
            sColumn.Format("LTime%d", nSample + 1);
            p2DA->GetFLOATEntry(nRow, sColumn, &fTime);
            m_cLeftMotor.SetSamplePoint(nSample, fMagnitude, fTime);
        }

        p2DA->GetINTEntry(nRow, "RSamples", &nSamples);
        m_cRightMotor.SetNumSamplePoints(nSamples);
        for (nSample = 0; nSample < m_cRightMotor.GetNumSamplePoints(); nSample++)
        {
            sColumn.Format("RMagnitude%d", nSample + 1);
            p2DA->GetFLOATEntry(nRow, sColumn, &fMagnitude);
            sColumn.Format("RTime%d", nSample + 1);
            p2DA->GetFLOATEntry(nRow, sColumn, &fTime);
            m_cRightMotor.SetSamplePoint(nSample, fMagnitude, fTime);
        }
    }
}

// PC 0x00510ED0
BOOL CRumblePattern::GetMagnitudes(float fTime, float& fLeft, float& fRight)
{
    fLeft = m_cLeftMotor.GetMagnitude(fTime, m_bLooping);
    fRight = m_cRightMotor.GetMagnitude(fTime, m_bLooping);
    if (!m_bLooping && !(fTime < m_cLeftMotor.GetSampleTime(m_cLeftMotor.GetNumSamplePoints() - 1)) && !(fTime < m_cRightMotor.GetSampleTime(m_cRightMotor.GetNumSamplePoints() - 1)))
    {
        return FALSE;
    }
    return TRUE;
}

// PC 0x00511920
CControllerRumble::CControllerRumble()
{
    m_bEnabled = TRUE;
    m_bMovieRumble = FALSE;
    C2DA* pRumble = new C2DA("rumble", FALSE);
    pRumble->Load2DArray();
    C2DA* pMovieRumble = new C2DA("movierumble", FALSE);
    pMovieRumble->Load2DArray();
    m_nNumGamePatterns = pRumble->GetNumRows();
    m_lPatterns.SetSize(m_nNumGamePatterns + pMovieRumble->GetNumRows());
    int nRow;
    for (nRow = 0; nRow < pRumble->GetNumRows(); nRow++)
    {
        m_lPatterns[nRow].LoadPattern(nRow, pRumble);
    }
    for (nRow = 0; nRow < pMovieRumble->GetNumRows(); nRow++)
    {
        m_lPatterns[nRow + m_nNumGamePatterns].LoadPattern(nRow, pMovieRumble);
    }
    delete pMovieRumble;
    delete pRumble;
}

// PC 0x00511B10
CControllerRumble::~CControllerRumble()
{
    m_lInstances.SetSize(0);
    m_lPatterns.SetSize(0);
}

// PC 0x005115D0
BOOL CControllerRumble::PlayRumblePattern(int nPattern, BOOL bRealTime, BOOL bForce)
{
    if (!m_bMovieRumble)
    {
        if (g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetHexGridSize() <= 0 && g_pAppBase->GetCampaign()->GetPlayerCreature() &&
            g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCombatState() == FALSE && !bForce)
        {
            return FALSE;
        }
    }
    if (!m_bEnabled)
    {
        return FALSE;
    }
    if (nPattern < 0 || nPattern >= m_lPatterns.num)
    {
        return FALSE;
    }

    // A looping pattern plays once at a time
    int nInstances = m_lInstances.num;
    if (m_lPatterns[nPattern].m_bLooping)
    {
        for (int nInstance = 0; nInstance < nInstances; nInstance++)
        {
            if (m_lInstances[nInstance].m_nPattern == nPattern)
            {
                return FALSE;
            }
        }
    }
    m_lInstances.SetSize(nInstances + 1);
    m_lInstances[nInstances].m_nPattern = nPattern;
    m_lInstances[nInstances].m_fTime = 0.0f;
    m_lInstances[nInstances].m_bJustStarted = TRUE;
    m_lInstances[nInstances].m_bRealTime = bRealTime;
    return TRUE;
}

// PC 0x005110F0
BOOL CControllerRumble::StopRumblePattern(int nPattern)
{
    for (int nInstance = 0; nInstance < m_lInstances.num; nInstance++)
    {
        if (m_lInstances[nInstance].m_nPattern == nPattern)
        {
            m_lInstances.DelIndex(nInstance);
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00511160
void CControllerRumble::UpdateRumble(float fFrameTime, float fRealFrameTime)
{
    if (!m_bEnabled)
    {
        return;
    }
    float fLeft = 0.0f;
    float fRight = 0.0f;
    if (fFrameTime > 0.0f)
    {
        for (int nInstance = m_lInstances.num - 1; nInstance >= 0; nInstance--)
        {
            CRumbleInstance& cInstance = m_lInstances[nInstance];
            int nPattern = cInstance.m_nPattern;
            if ((m_bMovieRumble && nPattern < m_nNumGamePatterns) || (!m_bMovieRumble && nPattern >= m_nNumGamePatterns))
            {
                m_lInstances.DelIndex(nInstance);
            }
            else
            {
                if (cInstance.m_bJustStarted)
                {
                    cInstance.m_bJustStarted = FALSE;
                }
                else
                {
                    cInstance.m_fTime += cInstance.m_bRealTime ? fRealFrameTime : fFrameTime;
                }
                float fPatternLeft;
                float fPatternRight;
                if (m_lPatterns[nPattern].GetMagnitudes(cInstance.m_fTime, fPatternLeft, fPatternRight))
                {
                    if (!(fLeft > fPatternLeft))
                    {
                        fLeft = fPatternLeft;
                    }
                    if (!(fRight > fPatternRight))
                    {
                        fRight = fPatternRight;
                    }
                }
                else
                {
                    m_lInstances.DelIndex(nInstance);
                }
            }
        }
    }
    g_pAppBase->m_cXbInput.SetRumble(RUMBLE_LEFT_MOTOR, fLeft > fRight ? fLeft : fRight, RUMBLE_DURATION, -1);
}

// PC 0x00511300
void CControllerRumble::Disable(bool bKeepRumble)
{
    while (m_lInstances.num)
    {
        m_lInstances.DelIndex(m_lInstances.num - 1);
    }
    if (!bKeepRumble)
    {
        g_pAppBase->m_cXbInput.SetRumble(RUMBLE_LEFT_MOTOR, 0.0f, RUMBLE_DURATION, -1);
        g_pAppBase->m_cXbInput.SetRumble(RUMBLE_RIGHT_MOTOR, 0.0f, RUMBLE_DURATION, -1);
    }
    m_bEnabled = FALSE;
}

void CControllerRumble::PerformRumbleWithCutOff(int nPattern, float fCutOff, const Vector& vPosition, BOOL bRealTime)
{
    if (m_bEnabled && !m_bMovieRumble && nPattern < m_nNumGamePatterns)
    {
        CExoString sMessage;
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer)
        {
            Vector vDistance = pPlayer->m_cPositional.m_vPosition - vPosition;
            if (vDistance * vDistance <= fCutOff * fCutOff)
            {
                PlayRumblePattern(nPattern, bRealTime, FALSE);
            }
        }
    }
}

// PC 0x00511780
void CControllerRumble::PlayMovieRumblePatterns(CExoString sMovie)
{
    if (!m_bEnabled || sMovie.IsEmpty())
        return;
    m_bMovieRumble = TRUE;
    sMovie = sMovie.UpperCase();
    int nPattern = m_lPatterns.num;
    while (nPattern > m_nNumGamePatterns)
    {
        nPattern--;
        if (m_lPatterns[nPattern].m_sMovie == sMovie)
            PlayRumblePattern(nPattern, FALSE, FALSE);
    }
}

// PC 0x00511370
void CControllerRumble::StopMovieRumblePatterns()
{
    if (m_bEnabled && m_bMovieRumble)
    {
        int nInstance = m_lInstances.num;
        while (nInstance > 0)
        {
            nInstance--;
            if (m_lInstances[nInstance].m_nPattern >= m_nNumGamePatterns)
                m_lInstances.DelIndex(nInstance);
        }
        m_bMovieRumble = FALSE;
    }
}
