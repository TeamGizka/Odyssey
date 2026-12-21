///////////////////////////////////////////////////////////////////////////////
//  cameraparameters.cpp
//
//  What the camera of an area is set up with.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cameraparameters.h"
#include "beziertrack.h"

// PC 0x00404DD0
void CCameraParameters::SetBezierTrack(CBezierTrack* pTrack)
{
    delete m_pBezierTrack;
    m_pBezierTrack = pTrack;
}

// PC 0x00404DF0
CCameraParameters::CCameraParameters()
{
    m_pBezierTrack = NULL;
    Reset();
}

// PC 0x005A1A40
CCameraParameters::~CCameraParameters()
{
    delete m_pBezierTrack;
}
