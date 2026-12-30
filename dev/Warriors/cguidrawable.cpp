///////////////////////////////////////////////////////////////////////////////
//  cguidrawable.cpp
//
//  The borders, images, texts and scenes the interface controls draw.
///////////////////////////////////////////////////////////////////////////////

#include "cguicontrol.h"
#include "resgff.h"
#include "exotlktable.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurgui.h"
#include "../Aurora/aurtexman.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/aurcamera.h"
#include "cappbase.h"
#include "cguimanager.h"
#include "../Aurora/aurmodel.h"
#include "beziertrack.h"
#include "cameraparameters.h"
#include "cbehaviourcamera.h"
#include "croom.h"
#include "carea.h"
#include "../exobase/xbox_port/iniparser.h"

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

Vector CGuiDrawable::NO_COLOURING(-1.0f, -1.0f, -1.0f);

float CGuiDrawable::m_fAlphaPulseTimer = 0.75f;
float CGuiDrawable::m_fPulsingAlpha = 1.0f;
BOOL CGuiDrawable::m_bAlphaPulsingUp;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x005268D0
void CGuiDrawable::UpdatePulsing(float fElapsed)
{
    float fStartAlpha;
    float fEndAlpha;

    m_fAlphaPulseTimer -= fElapsed;
    if (m_fAlphaPulseTimer <= 0.0f)
    {
        m_fAlphaPulseTimer = 0.75f;
        m_bAlphaPulsingUp = !m_bAlphaPulsingUp;
    }
    if (m_bAlphaPulsingUp)
    {
        fStartAlpha = 1.0f;
        fEndAlpha = 0.4f;
    }
    else
    {
        fStartAlpha = 0.4f;
        fEndAlpha = 1.0f;
    }
    m_fPulsingAlpha = fEndAlpha + (fStartAlpha - fEndAlpha) *
                                      ((0.75f - m_fAlphaPulseTimer) * 1.3333334f);
}
// PC 0x00526950
void CGuiDrawable::Draw(float fElapsed)
{
    m_cEventScheduler.Update(this, fElapsed);
}
// PC 0x00526970
CGuiBorderParams::CGuiBorderParams(const CResRef& cCorner, const CResRef& cEdge,
                                   const CResRef& cFill, int nFillMode,
                                   int nBorderDim, float fAlpha,
                                   const Vector& vColor, int nInnerOffset)
{
    m_cCornerImage = cCorner;
    m_cEdgeImage = cEdge;
    m_cFillImage = cFill;
    m_nBorderDim = nBorderDim;
    m_nFillStyle = nFillMode;
    m_fHilightAlpha = fAlpha;
    m_bPulsing = FALSE;
    m_vColor = vColor;
    m_bLowAlpha = FALSE;
    m_bHighAlpha = FALSE;
    m_bRoundTilesX = TRUE;
    m_pBorder = NULL;
    m_bRoundTilesY = TRUE;
    m_fRotation = 0.0f;
    m_nInnerOffset = nInnerOffset;
    m_b6VertexPoly = FALSE;
}
// PC 0x005283D0
CGuiBorderParams::CGuiBorderParams(const CGuiBorderParams& cParams)
{
    m_cCornerImage = cParams.m_cCornerImage;
    m_cEdgeImage = cParams.m_cEdgeImage;
    m_cFillImage = cParams.m_cFillImage;
    m_nFillStyle = cParams.m_nFillStyle;
    m_fRotation = cParams.m_fRotation;
    m_nBorderDim = cParams.GetBorderDim();
    m_fHilightAlpha = cParams.m_fHilightAlpha;
    m_bPulsing = cParams.m_bPulsing;
    m_vColor = cParams.m_vColor;
    m_bLowAlpha = cParams.m_bLowAlpha;
    m_bHighAlpha = cParams.m_bHighAlpha;
    m_nInnerOffset = cParams.GetInnerOffset();
    m_pBorder = NULL;
    m_bRoundTilesX = cParams.m_bRoundTilesX;
    m_bRoundTilesY = cParams.m_bRoundTilesY;
    m_b6VertexPoly = cParams.m_b6VertexPoly;
}

// PC 0x00528500
CGuiBorderParams& CGuiBorderParams::operator=(const CGuiBorderParams& cParams)
{
    m_cCornerImage = cParams.m_cCornerImage;
    m_cEdgeImage = cParams.m_cEdgeImage;
    m_cFillImage = cParams.m_cFillImage;
    m_nFillStyle = cParams.m_nFillStyle;
    m_fRotation = cParams.m_fRotation;
    m_nBorderDim = cParams.GetBorderDim();
    m_fHilightAlpha = cParams.m_fHilightAlpha;
    m_bPulsing = cParams.m_bPulsing;
    m_vColor = cParams.m_vColor;
    m_bLowAlpha = cParams.m_bLowAlpha;
    m_bHighAlpha = cParams.m_bHighAlpha;
    m_nInnerOffset = cParams.GetInnerOffset();
    SetBorder(m_pBorder);
    m_bRoundTilesX = cParams.m_bRoundTilesX;
    m_bRoundTilesY = cParams.m_bRoundTilesY;
    m_b6VertexPoly = cParams.m_b6VertexPoly;
    return *this;
}
// PC 0x00526A30
void CGuiBorderParams::SetCornerImage(const CResRef& cImage, BOOL bForceReload)
{
    if (cImage != m_cCornerImage || bForceReload)
    {
        m_cCornerImage = cImage;
        if (m_pBorder != NULL)
        {
            if (m_pBorder->m_pCornerImage != NULL)
            {
                delete m_pBorder->m_pCornerImage;
                m_pBorder->m_pCornerImage = NULL;
            }
            if (m_cCornerImage.IsValid())
            {
                char szImage[17];

                m_cCornerImage.CopyToString(szImage);
                m_pBorder->m_pCornerImage = NewCAurGUIImage(szImage);
            }
        }
    }
}
// PC 0x00526AD0
void CGuiBorderParams::SetEdgeImage(const CResRef& cImage, BOOL bForceReload)
{
    if (cImage != m_cEdgeImage || bForceReload)
    {
        m_cEdgeImage = cImage;
        if (m_pBorder != NULL)
        {
            if (m_pBorder->m_pEdgeImage != NULL)
            {
                delete m_pBorder->m_pEdgeImage;
                m_pBorder->m_pEdgeImage = NULL;
            }
            if (m_cEdgeImage.IsValid())
            {
                char szImage[17];

                m_cEdgeImage.CopyToString(szImage);
                m_pBorder->m_pEdgeImage = NewCAurGUIImage(szImage);
            }
        }
    }
}
// PC 0x00526B70
void CGuiBorderParams::SetFillImage(const CResRef& cImage, BOOL bForceReload)
{
    if (cImage != m_cFillImage || bForceReload)
    {
        m_cFillImage = cImage;
        if (m_pBorder != NULL)
        {
            if (m_pBorder->m_pFillImage != NULL)
            {
                delete m_pBorder->m_pFillImage;
                m_pBorder->m_pFillImage = NULL;
            }
            if (m_cFillImage.IsValid())
            {
                char szImage[17];

                m_cFillImage.CopyToString(szImage);
                m_pBorder->m_pFillImage = NewCAurGUIImage(szImage);
            }
        }
    }
}

// PC 0x00526C10
int CGuiBorderParams::GetBorderDim() const
{
    int nBorderDim = 0;

    if (m_nBorderDim != 0)
    {
        nBorderDim = m_nBorderDim;
    }
    else if (m_pBorder != NULL && m_pBorder->m_pCornerImage != NULL &&
             m_pBorder->m_pEdgeImage != NULL)
    {
        nBorderDim = m_pBorder->m_pCornerImage->GetImageHeight();
    }
    return nBorderDim;
}

void CGuiBorderParams::SetBorder(CGuiBorder* pBorder)
{
    m_pBorder = pBorder;
    if (pBorder != NULL)
    {
        SetCornerImage(m_cCornerImage, TRUE);
        SetEdgeImage(m_cEdgeImage, TRUE);
        SetFillImage(m_cFillImage, TRUE);
    }
}

// PC 0x00526C50
void CGuiBorderParams::SetPulsingAlpha(BOOL bPulsing, BOOL bLowAlpha,
                                       BOOL bHighAlpha)
{
    m_bPulsing = bPulsing;
    m_bLowAlpha = bLowAlpha;
    m_bHighAlpha = bHighAlpha;
}
// PC 0x00528630
CGuiBorder::CGuiBorder()
    : m_cParams(CResRef(), CResRef(), CResRef(), GUI_BORDER_FILL_MODE_STRETCH,
                0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0)
{
    m_bRotateCentered = false;
    m_pCornerImage = NULL;
    m_pEdgeImage = NULL;
    m_pFillImage = NULL;
    m_bShrinkFill = FALSE;
    m_cParams.SetBorder(this);
}
// PC 0x00528750
void CGuiBorder::Initialize(const CGuiExtent& cExtent,
                            const CGuiBorderParams& cParams)
{
    m_cExtent = cExtent;
    m_cParams = cParams;
}

// PC 0x00526C80
CGuiBorder::~CGuiBorder()
{
    if (m_pCornerImage != NULL)
    {
        delete m_pCornerImage;
        m_pCornerImage = NULL;
    }
    if (m_pEdgeImage != NULL)
    {
        delete m_pEdgeImage;
        m_pEdgeImage = NULL;
    }
    if (m_pFillImage != NULL)
    {
        delete m_pFillImage;
        m_pFillImage = NULL;
    }
}

// PC 0x00528780
CGuiBorder& CGuiBorder::operator=(CGuiBorder& cBorder)
{
    m_cParams = cBorder.m_cParams;
    return *this;
}

// PC 0x00526D20
CGuiExtent CGuiBorder::GetInnerExtent()
{
    int nCornerHeight;
    int nCornerWidth;
    int nEdgeHeight;
    int nEdgeWidth;

    if (m_cParams.GetBorderDim() != 0)
    {
        nCornerHeight = nCornerWidth = nEdgeHeight = nEdgeWidth =
            m_cParams.GetBorderDim();
    }
    else if (m_pCornerImage != NULL && m_pEdgeImage != NULL &&
             m_cExtent.m_nHeight != 0 && m_cExtent.m_nWidth != 0)
    {
        nCornerHeight = m_pCornerImage->GetImageHeight();
        nCornerWidth = m_pCornerImage->GetImageWidth();
        nEdgeHeight = m_pEdgeImage->GetImageHeight();
        nEdgeWidth = m_pEdgeImage->GetImageWidth();
    }
    else
    {
        nCornerHeight = nCornerWidth = nEdgeHeight = nEdgeWidth = 0;
    }

    CGuiExtent cInner;
    int nWidth = m_cExtent.m_nWidth - 2 * nCornerWidth;
    int nColumns = nEdgeWidth != 0 ? nWidth / nEdgeWidth : 0;
    if (nWidth > 0 && (nColumns != 0 || nEdgeWidth / 2 <= nWidth))
    {
        cInner.m_nLeft = m_cExtent.m_nLeft + nCornerWidth;
        cInner.m_nWidth = m_cExtent.m_nWidth - 2 * nCornerWidth < 0 ? 0 :
            m_cExtent.m_nWidth - 2 * nCornerWidth;
    }
    else
    {
        cInner.m_nLeft = m_cExtent.m_nLeft + m_cExtent.m_nWidth / 2;
        cInner.m_nWidth = 0;
    }

    int nHeight = m_cExtent.m_nHeight - 2 * nCornerHeight;
    int nRows = nEdgeWidth != 0 ? nHeight / nEdgeWidth : 0;
    if (nHeight > 0 && (nRows != 0 || nEdgeWidth / 2 <= nHeight))
    {
        cInner.m_nTop = m_cExtent.m_nTop + nCornerHeight;
        cInner.m_nHeight = m_cExtent.m_nHeight - 2 * nCornerHeight < 0 ? 0 :
            m_cExtent.m_nHeight - 2 * nCornerHeight;
    }
    else
    {
        cInner.m_nTop = m_cExtent.m_nTop + m_cExtent.m_nHeight / 2;
        cInner.m_nHeight = 0;
    }

    int nInnerOffset = m_cParams.GetInnerOffset();
    cInner.m_nTop -= nInnerOffset;
    cInner.m_nLeft -= nInnerOffset;
    cInner.m_nWidth += 2 * nInnerOffset;
    cInner.m_nHeight += 2 * nInnerOffset;
    return cInner;
}

// PC 0x005287A0
void CGuiBorder::Load(CResGFF* pGFF, CResStruct& cStruct,
                      const CExoString& sName)
{
    CResStruct cBorder;
    EXOASSERT(pGFF);

    if (pGFF->GetStructFromStruct(&cBorder, &cStruct, sName.CStr()))
    {
        BOOL bSuccess;

        m_cParams.SetCornerImage(pGFF->ReadFieldCResRef(&cBorder, "CORNER",
                                                        bSuccess, ""));
        CGuiBorderParams& cParams = m_cParams;
        cParams.SetEdgeImage(pGFF->ReadFieldCResRef(&cBorder, "EDGE",
                                                    bSuccess, ""));
        cParams.SetFillImage(pGFF->ReadFieldCResRef(&cBorder, "FILL",
                                                    bSuccess, ""));
        cParams.m_nFillStyle = pGFF->ReadFieldINT(&cBorder, "FILLSTYLE",
                                                 bSuccess,
                                                 GUI_BORDER_FILL_MODE_STRETCH);
        cParams.m_nBorderDim = pGFF->ReadFieldINT(&cBorder, "DIMENSION",
                                                  bSuccess, 0);
        m_cParams.m_nInnerOffset = pGFF->ReadFieldINT(&cBorder, "INNEROFFSET",
                                                      bSuccess, 0);
        m_cParams.m_vColor = pGFF->ReadFieldVector(&cBorder, "COLOR", bSuccess,
                                                   Vector(1.0f, 1.0f, 1.0f));
        m_cParams.m_b6VertexPoly = pGFF->ReadFieldBYTE(&cBorder, "Obj_6VertexPoly",
                                                       bSuccess, 0);
        unsigned char nPulsing = pGFF->ReadFieldBYTE(&cBorder, "PULSING",
                                                     bSuccess, 0);
        cParams.SetPulsingAlpha(nPulsing > 0, nPulsing & 1,
                                (nPulsing >> 1) & 1);
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005289B0
void CGuiBorder::Draw(float fElapsed)
{
    m_cEventScheduler.Update(this, fElapsed);
    int nWidth = m_cExtent.m_nWidth;
    if (nWidth <= 0)
    {
        return;
    }
    int nHeight = m_cExtent.m_nHeight;
    if (nHeight <= 0)
    {
        return;
    }

    float fEdgeAlpha = m_cParams.m_fHilightAlpha;
    float fFillAlpha = m_cParams.m_fHilightAlpha;
    if (m_cParams.m_bPulsing)
    {
        if (m_cParams.m_bLowAlpha)
        {
            fEdgeAlpha = m_fPulsingAlpha;
        }
        if (m_cParams.m_bHighAlpha)
        {
            fFillAlpha = m_fPulsingAlpha;
        }
    }
    if (m_pFillImage != NULL)
    {
        int nX = m_cExtent.m_nLeft;
        int nY = m_cExtent.m_nTop;
        AurGUIDrawData cData;
        switch (m_cParams.m_nFillStyle)
        {
        case GUI_BORDER_FILL_MODE_TILE:
            bWrapThatGui = true;
            FillTile(nHeight, nWidth, nX, nY, fFillAlpha, m_cParams.m_vColor);
            break;
        case GUI_BORDER_FILL_MODE_CENTER:
            bWrapThatGui = false;
            FillCenter(nHeight, nWidth, nX, nY, fFillAlpha, m_cParams.m_vColor);
            break;
        case GUI_BORDER_FILL_MODE_STRETCH:
            bWrapThatGui = false;
            if (m_bShrinkFill)
            {
                cData.SetExtent(nX, nY, nWidth - 1, nHeight - 1);
            }
            else
            {
                cData.SetExtent(nX, nY, nWidth, nHeight);
            }
            cData.SetTransforms(0, m_cParams.m_fRotation, m_bRotateCentered);
            cData.SetColor(m_cParams.m_vColor, fFillAlpha);
            cData.m_bSplitHalves = m_cParams.m_b6VertexPoly != FALSE;
            m_pFillImage->Draw(cData);
            break;
        }
    }
    if (m_pCornerImage == NULL)
    {
        EXOWARNING(m_pEdgeImage == NULL, "CGuiBorder::Draw - if edge image exists, corner image should also exist.");
    }
    else
    {
        int nCornerWidth;
        int nCornerHeight;
        int nEdgeSize;
        int nEdgeWidth;
        int nEdgeHeight;
        int nLeftWidth;
        int nTopHeight;
        BOOL bColumns;
        int nColumns;
        BOOL bRows;
        int nRows;
        if (m_cParams.GetBorderDim() == 0)
        {
            nCornerWidth = m_pCornerImage->GetImageWidth();
            nCornerHeight = m_pCornerImage->GetImageHeight();
            if (nCornerWidth != nCornerHeight)
            {
                EXOWARNING(FALSE, "CGuiBorder::Draw - corner image height and width need to be the same");
            }
            if (m_pEdgeImage != NULL)
            {
                nEdgeSize = m_pEdgeImage->GetImageWidth();
                int nEdgeImageHeight = m_pEdgeImage->GetImageHeight();

                EXOWARNING(nCornerHeight == 0 || nCornerHeight == nEdgeImageHeight, "CGuiBorder::Draw - corner image height and edge image height should be the same");
            }
            else
            {
                nEdgeSize = nCornerWidth;
            }
        }
        else
        {
            nEdgeSize = m_cParams.GetBorderDim();
            nCornerWidth = nEdgeSize;
            nCornerHeight = nEdgeSize;
        }

        nEdgeWidth = m_cExtent.m_nWidth - 2 * nCornerWidth;
        nEdgeHeight = m_cExtent.m_nHeight - 2 * nCornerHeight;
        if (nEdgeWidth >= nEdgeSize)
        {
            bColumns = TRUE;
            nLeftWidth = nCornerWidth;
            float fEdgeWidth = (float)nEdgeWidth;
            nColumns = (int)(fEdgeWidth / nEdgeSize + 0.5f);
        }
        else
        {
            nCornerWidth = m_cExtent.m_nWidth / 2;
            nLeftWidth = m_cExtent.m_nWidth - nCornerWidth;
            bColumns = FALSE;
            nColumns = 1;
        }
        if (nEdgeHeight >= nEdgeSize)
        {
            bRows = TRUE;
            float fEdgeHeight = (float)nEdgeHeight;
            nRows = (int)(fEdgeHeight / nEdgeSize + 0.5f);
            nTopHeight = nCornerHeight;
        }
        else
        {
            nRows = 1;
            nCornerHeight = m_cExtent.m_nHeight / 2;
            bRows = FALSE;
            nTopHeight = m_cExtent.m_nHeight - nCornerHeight;
        }

        int nEdgeX = m_cExtent.m_nLeft + nLeftWidth;
        int nEdgeY = m_cExtent.m_nTop + nTopHeight;
        int nRight = m_cExtent.m_nWidth + m_cExtent.m_nLeft - nCornerWidth;
        int nBottom = m_cExtent.m_nHeight + m_cExtent.m_nTop - nCornerHeight;

        AurGUIDrawData cData;
        cData.SetColor(m_cParams.m_vColor, fEdgeAlpha);
        cData.m_bSplitHalves = m_cParams.m_b6VertexPoly != FALSE;
        cData.m_bBuffered = true;
        cData.m_fRotation = 0.0f;
        cData.m_bRotateCentered = false;
        cData.m_bSmooth = true;
        cData.SetExtent(m_cExtent.m_nLeft, m_cExtent.m_nTop, nLeftWidth, nTopHeight);
        cData.m_nMapping = CAurGUIImage::GUI_IMAGE_MAPPING_NORMAL;
        m_pCornerImage->Draw(cData);
        cData.SetExtent(nRight, m_cExtent.m_nTop, nCornerWidth, nTopHeight);
        cData.m_nMapping = CAurGUIImage::GUI_IMAGE_MAPPING_REVERSED;
        m_pCornerImage->Draw(cData);
        cData.SetExtent(nRight, nBottom, nCornerWidth, nCornerHeight);
        cData.m_nMapping = CAurGUIImage::GUI_IMAGE_MAPPING_REVERSED |
                           CAurGUIImage::GUI_IMAGE_MAPPING_MIRRORED;
        m_pCornerImage->Draw(cData);
        cData.SetExtent(m_cExtent.m_nLeft, nBottom, nLeftWidth, nCornerHeight);
        cData.m_nMapping = CAurGUIImage::GUI_IMAGE_MAPPING_MIRRORED;
        m_pCornerImage->Draw(cData);

        if (m_pEdgeImage != NULL)
        {
            cData.SetTransforms(0, 0.0f, false);
            if (bColumns)
            {
                cData.SetTiles((float)nColumns, 1.0f);
                cData.SetExtent(nEdgeX, m_cExtent.m_nTop, nEdgeWidth, nCornerHeight);
                cData.m_bSmooth = true;
                cData.SetExtent(nEdgeX - 1, m_cExtent.m_nTop, nEdgeWidth + 2, nCornerHeight);
                m_pEdgeImage->Draw(cData);
                cData.SetExtent(nEdgeX, nBottom, nEdgeWidth, nCornerHeight);
                cData.SetExtent(nEdgeX - 1, nBottom, nEdgeWidth + 2, nCornerHeight);
                cData.m_fRotation = 180.0f;
                m_pEdgeImage->Draw(cData);
            }
            if (bRows)
            {
                cData.SetTiles((float)nRows, 1.0f);
                cData.SetExtent(m_cExtent.m_nLeft, nEdgeY, nCornerWidth, nEdgeHeight);
                cData.m_fRotation = 90.0f;
                cData.m_bSmooth = true;
                cData.SetExtent(m_cExtent.m_nLeft, nEdgeY - 1, nCornerWidth, nEdgeHeight + 2);
                m_pEdgeImage->Draw(cData);
                cData.SetExtent(nRight, nEdgeY, nCornerWidth, nEdgeHeight);
                cData.m_bSmooth = true;
                cData.SetExtent(nRight, nEdgeY - 1, nCornerWidth, nEdgeHeight + 2);
                cData.m_fRotation = 270.0f;
                m_pEdgeImage->Draw(cData);
            }
        }
    }
    CAurGUIImage::FlushBuffer(CAurGUIImage::cm_fAlpha);
}
// PC 0x00526EC0
void CGuiBorder::FillTile(int nHeight, int nWidth, int nX, int nY,
                          float fAlpha, const Vector& vColor)
{
    int nImageWidth = m_pFillImage->GetImageWidth();
    int nImageHeight = m_pFillImage->GetImageHeight();

    if (nImageWidth > 0 && nImageHeight > 0)
    {
        float fTilesX;
        float fTilesY;

        if (m_cParams.m_bRoundTilesX)
        {
            int nTiles = (int)((float)nWidth / nImageWidth + 0.5f);
            if (nTiles == 0)
            {
                nTiles = 1;
            }
            fTilesX = (float)nTiles;
        }
        else
        {
            fTilesX = (float)nWidth;
            fTilesX /= nImageWidth;
        }
        if (m_cParams.m_bRoundTilesY)
        {
            int nTiles = (int)((float)nHeight / nImageHeight + 0.5f);
            if (nTiles == 0)
            {
                nTiles = 1;
            }
            fTilesY = (float)nTiles;
        }
        else
        {
            fTilesY = (float)nHeight;
            fTilesY /= nImageHeight;
        }

        bool bRotateCentered = m_bRotateCentered;
        AurGUIDrawData cData;
        cData.SetExtent(nX, nY, nWidth, nHeight);
        cData.SetTiles(fTilesX, fTilesY);
        cData.SetTransforms(0, m_cParams.m_fRotation, bRotateCentered);
        cData.SetColor(vColor, fAlpha);
        cData.m_bSplitHalves = m_cParams.m_b6VertexPoly != FALSE;
        cData.m_bBuffered = true;
        m_pFillImage->Draw(cData);
    }
}
// PC 0x00527030
void CGuiBorder::FillCenter(int nHeight, int nWidth, int nX, int nY,
                            float fAlpha, const Vector& vColor)
{
    int nImageWidth = m_pFillImage->GetImageWidth();
    int nImageHeight = m_pFillImage->GetImageHeight();

    float fRotation = m_cParams.m_fRotation;
    bool bRotateCentered = m_bRotateCentered;
    AurGUIDrawData cData;
    cData.SetTransforms(0, fRotation, bRotateCentered);
    cData.SetColor(vColor, fAlpha);
    cData.m_bSplitHalves = m_cParams.m_b6VertexPoly != FALSE;
    if (nImageWidth < nWidth)
    {
        if (nImageHeight < nHeight)
        {
            cData.SetExtent(nX + (nWidth - nImageWidth) / 2, nY + (nHeight - nImageHeight) / 2, nImageWidth, nImageHeight);
        }
        else
        {
            cData.SetExtent(nX + (nWidth - nImageWidth) / 2, nY, nImageWidth, nHeight);
        }
    }
    else
    {
        if (nImageHeight < nHeight)
        {
            cData.SetExtent(nX, nY + (nHeight - nImageHeight) / 2, nWidth, nImageHeight);
        }
        else
        {
            cData.SetExtent(nX, nY, nWidth, nHeight);
        }
    }
    m_pFillImage->Draw(cData);
}
// PC 0x00527130
CGuiImageParams::CGuiImageParams(const CResRef& cImage, BOOL bTiled,
                                 int nFlipStyle, float fRotation,
                                 int nAlignment, float fAlpha,
                                 const Vector& vColor)
{
    m_cImage = cImage;
    m_fRotation = fRotation;
    m_fAlpha = fAlpha;
    m_bPulsing = FALSE;
    m_bTiled = bTiled;
    m_nFlipStyle = nFlipStyle;
    m_nAlignment = nAlignment;
    m_vColor = vColor;
    m_pImage = NULL;
}
// Dead code: not in the PC executable
CGuiImageParams::CGuiImageParams(const CGuiImageParams& cParams)
{
    m_cImage = cParams.m_cImage;
    m_bTiled = cParams.m_bTiled;
    m_nFlipStyle = cParams.m_nFlipStyle;
    m_fRotation = cParams.m_fRotation;
    m_nAlignment = cParams.m_nAlignment;
    m_fAlpha = cParams.m_fAlpha;
    m_bPulsing = cParams.m_bPulsing;
    m_vColor = cParams.m_vColor;
    m_pImage = NULL;
}
// PC 0x00528F90
CGuiImageParams& CGuiImageParams::operator=(const CGuiImageParams& cParams)
{
    m_cImage = cParams.m_cImage;
    m_bTiled = cParams.m_bTiled;
    m_nFlipStyle = cParams.m_nFlipStyle;
    m_fRotation = cParams.m_fRotation;
    m_nAlignment = cParams.m_nAlignment;
    m_fAlpha = cParams.m_fAlpha;
    m_bPulsing = cParams.m_bPulsing;
    m_vColor = cParams.m_vColor;
    SetImageObject(m_pImage);
    return *this;
}
//
//
// PC 0x005271C0
void CGuiImageParams::SetImage(const CResRef& cImage, BOOL bForceReload)
{
    if (cImage != m_cImage || bForceReload)
    {
        m_cImage = cImage;
        if (m_pImage != NULL)
        {
            if (m_pImage->m_pImageObject != NULL)
            {
                delete m_pImage->m_pImageObject;
                m_pImage->m_pImageObject = NULL;
            }
            if (m_cImage.IsValid())
            {
                char szImage[17];

                m_cImage.CopyToString(szImage);
                m_pImage->m_pImageObject = NewCAurGUIImage(szImage);
                AurTextureMakeCurrent();
                if (m_pImage->m_pImageObject != NULL)
                {
                    m_pImage->SetExtent(m_pImage->m_cExtent);
                }
            }
        }
    }
}

void CGuiImageParams::SetAlignment(int nAlignment)
{
    m_nAlignment = nAlignment;
    if (m_pImage != NULL)
    {
        m_pImage->SetExtent(m_pImage->m_cExtent);
    }
}

void CGuiImageParams::SetDrawStyle(int nDrawStyle)
{
    m_bTiled = nDrawStyle;
    if (m_pImage != NULL)
    {
        m_pImage->SetExtent(m_pImage->m_cExtent);
    }
}

void CGuiImageParams::SetImageObject(CGuiImage* pImage)
{
    m_pImage = pImage;
    if (m_pImage != NULL)
    {
        SetImage(m_cImage, TRUE);
        SetAlignment(m_nAlignment);
        SetDrawStyle(m_bTiled);
    }
}
// PC 0x00527270
CGuiImage::CGuiImage()
    : m_cParams(CResRef(), 0, 0, 0.0f,
                CGuiImageParams::ALIGNMENT_DEFAULT, 1.0f,
                Vector(1.0f, 1.0f, 1.0f))
{
    m_pImageObject = NULL;
    m_cParams.SetImageObject(this);
}
// PC 0x00529070
void CGuiImage::Initialize(const CGuiExtent& cExtent,
                           const CGuiImageParams& cParams)
{
    m_cExtent = cExtent;
    m_cParams = cParams;
}
// PC 0x00527350
CGuiImage::~CGuiImage()
{
    if (m_pImageObject != NULL)
    {
        delete m_pImageObject;
        m_pImageObject = NULL;
    }
}
// PC 0x005273C0
CGuiExtent CGuiImage::GetImageExtent()
{
    CGuiExtent cExtent;

    if (m_pImageObject != NULL)
    {
        cExtent.m_nWidth = m_pImageObject->GetImageWidth();
        cExtent.m_nHeight = m_pImageObject->GetImageHeight();
    }

    return cExtent;
}
// PC 0x00527400
void CGuiImage::SetExtent(const CGuiExtent& cExtent)
{
    m_cExtent = cExtent;
    if (m_pImageObject != NULL)
    {
        switch (m_cParams.m_bTiled)
        {
        case 0:
            m_cImageExtent = cExtent;
            break;
        case 1:
            m_cImageExtent.m_nHeight = m_pImageObject->GetImageHeight();
            m_cImageExtent.m_nWidth = m_pImageObject->GetImageWidth();

            if (m_cImageExtent.m_nWidth >= m_cExtent.m_nWidth)
            {
                m_cImageExtent.m_nWidth = m_cExtent.m_nWidth;
                m_cImageExtent.m_nLeft = m_cExtent.m_nLeft;
            }
            else
            {
                switch (m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL)
                {
                case CGuiImageParams::ALIGNMENT_LEFT:
                    m_cImageExtent.m_nLeft = m_cExtent.m_nLeft;
                    break;
                case CGuiImageParams::ALIGNMENT_HCENTER:
                    m_cImageExtent.m_nLeft = m_cExtent.m_nLeft +
                        (m_cExtent.m_nWidth - m_cImageExtent.m_nWidth) / 2;
                    break;
                case CGuiImageParams::ALIGNMENT_RIGHT:
                    m_cImageExtent.m_nLeft = m_cExtent.GetRight() - m_cImageExtent.m_nWidth;
                    break;
                }
            }

            if (m_cImageExtent.m_nHeight >= m_cExtent.m_nHeight)
            {
                m_cImageExtent.m_nHeight = m_cExtent.m_nHeight;
                m_cImageExtent.m_nTop = m_cExtent.m_nTop;
            }
            else
            {
                switch (m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_VERTICAL)
                {
                case CGuiImageParams::ALIGNMENT_TOP:
                    m_cImageExtent.m_nTop = m_cExtent.m_nTop;
                    break;
                case CGuiImageParams::ALIGNMENT_VCENTER:
                    m_cImageExtent.m_nTop = m_cExtent.m_nTop +
                        (m_cExtent.m_nHeight - m_cImageExtent.m_nHeight) / 2;
                    break;
                case CGuiImageParams::ALIGNMENT_BOTTOM:
                    m_cImageExtent.m_nTop = m_cExtent.GetBottom() - m_cImageExtent.m_nHeight;
                    break;
                }
            }
            break;
        }
    }
}
// PC 0x005290A0
void CGuiImage::Load(CResGFF* pGFF, CResStruct& cStruct,
                     const CExoString& sName)
{
    CResStruct cImage;

    if (pGFF->GetStructFromStruct(&cImage, &cStruct, sName.CStr()))
    {
        BOOL bSuccess;
        m_cParams.SetImage(pGFF->ReadFieldCResRef(&cImage, "IMAGE", bSuccess,
                                                ""));
        m_cParams.SetDrawStyle(pGFF->ReadFieldINT(&cImage, "DRAWSTYLE",
                                                bSuccess, 0));
        m_cParams.SetFlipStyle(pGFF->ReadFieldINT(&cImage, "FLIPSTYLE",
                                                  bSuccess, 0));
        m_cParams.m_fRotation = pGFF->ReadFieldFLOAT(&cImage, "ROTATE", bSuccess,
                                                   0.0f);
        m_cParams.SetAlignment(pGFF->ReadFieldINT(&cImage, "ALIGNMENT", bSuccess,
                                                CGuiImageParams::ALIGNMENT_DEFAULT));
    }
}

// PC 0x00527530
void CGuiImage::Draw(float fElapsed)
{
    m_cEventScheduler.Update(this, fElapsed);
    if (m_pImageObject != NULL && m_cExtent.m_nWidth != 0 &&
        m_cExtent.m_nHeight != 0)
    {
        float fAlpha = m_cParams.m_fAlpha;
        if (m_cParams.m_bPulsing != FALSE)
        {
            fAlpha = m_fPulsingAlpha;
        }
        AurGUIDrawData cData;
        cData.SetExtent(m_cImageExtent.m_nLeft, m_cImageExtent.m_nTop,
                        m_cImageExtent.m_nWidth, m_cImageExtent.m_nHeight);
        cData.SetTransforms(m_cParams.m_nFlipStyle, m_cParams.m_fRotation, false);
        cData.SetColor(m_cParams.m_vColor, fAlpha);
        m_pImageObject->Draw(cData);
    }
}

// PC 0x005275F0
CGuiTextParams::CGuiTextParams()
{
    m_cFont = "fnt_console";
    m_vColor = Vector(1.0f, 1.0f, 1.0f);
    m_pText = NULL;
    m_nAlignment = GUI_TEXT_ALIGNMENT_DEFAULT;
    m_bPulsing = FALSE;
    m_nStrRef = STRREF_INVALID;
    m_fAlpha = 1.0f;
}

// PC 0x00529A20
CGuiTextParams::CGuiTextParams(const CGuiTextParams& cParams)
{
    m_pText = NULL;
    m_sText = cParams.m_sText;
    m_nStrRef = cParams.m_nStrRef;
    SetFont(cParams.m_cFont);
    m_vColor = cParams.m_vColor;
    m_nAlignment = cParams.m_nAlignment;
    m_fAlpha = cParams.m_fAlpha;
    m_bPulsing = cParams.m_bPulsing;
}

// Dead code: not in the PC executable
CGuiTextParams::CGuiTextParams(const CExoString& sText, const CResRef& cFont, const Vector& vColor, int nAlignment, float fAlpha)
{
    m_pText = NULL;
    m_sText = sText;
    m_nStrRef = STRREF_INVALID;
    SetFont(cFont);
    m_vColor = vColor;
    m_nAlignment = nAlignment;
    m_bPulsing = FALSE;
    m_fAlpha = fAlpha;
}

// Dead code: not in the PC executable
CGuiTextParams::CGuiTextParams(STRREF nStrRef, const CResRef& cFont, const Vector& vColor, int nAlignment, float fAlpha)
{
    m_pText = NULL;
    SetStrRef(nStrRef);
    SetFont(cFont);
    m_vColor = vColor;
    m_nAlignment = nAlignment;
    m_bPulsing = FALSE;
    m_fAlpha = fAlpha;
}

// PC 0x00529AD0
CGuiTextParams& CGuiTextParams::operator=(const CGuiTextParams& cParams)
{
    m_sText = cParams.m_sText;
    m_nStrRef = cParams.m_nStrRef;
    m_cFont = cParams.m_cFont;
    m_vColor = cParams.m_vColor;
    m_nAlignment = cParams.m_nAlignment;
    m_fAlpha = cParams.m_fAlpha;
    m_bPulsing = cParams.m_bPulsing;
    SetTextObject(m_pText);
    return *this;
}

// PC 0x005291D0
void CGuiTextParams::SetFont(const CResRef& cFont)
{
    if (cFont == "fnt_console")
    {
        m_cFont = "fnt_console";
    }
    else
    {
        m_cFont = cFont;
    }
    if (m_pText != NULL && m_pText->m_pString != NULL && m_cFont.IsValid())
    {
        char szFont[20];

        m_cFont.CopyToString(szFont);
        m_pText->m_pString->SetFontTexture(szFont);
        m_pText->WrapString();
    }
}

// PC 0x00529280
void CGuiTextParams::SetText(const CExoString& sText)
{
    m_sText = sText;
    m_nStrRef = STRREF_INVALID;
    if (m_pText != NULL && m_pText->m_pString != NULL)
    {
        m_pText->m_pString->SetString(m_sText.CStr());
        m_pText->WrapString();
    }
}

// Dead code: not in the PC executable
void CGuiTextParams::SetLocString(CExoLocString& lsText, int nStrRef)
{
    CExoString sText;
    sText = lsText.GetString(0);
    m_sText = sText;
    m_nStrRef = STRREF_INVALID;
    if (m_pText != NULL && m_pText->m_pString != NULL)
    {
        m_pText->m_pString->SetString(m_sText.CStr());
        m_pText->WrapString();
    }
}

// PC 0x005292F0
void CGuiTextParams::SetStrRef(STRREF nStrRef)
{
    m_nStrRef = nStrRef;
    if (m_nStrRef != STRREF_INVALID)
    {
        STR_RES strRes;

        CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
        pTlkTable->Fetch(m_nStrRef, strRes, 0, TRUE, TRUE);
        m_sText = strRes.m_sString;
        if (m_pText != NULL && m_pText->m_pString != NULL)
        {
            m_pText->m_pString->SetString(m_sText.CStr());
            m_pText->WrapString();
        }
    }
}

// PC 0x005293C0
void CGuiTextParams::SetAlignment(int nAlignment)
{
    m_nAlignment = nAlignment;
    if (m_pText != NULL && m_pText->m_pString != NULL)
    {
        m_pText->m_pString->SetAlignment(m_nAlignment);
        m_pText->WrapString();
    }
}
// PC 0x005276A0
void CGuiTextParams::SetColor(const Vector& vColor)
{
    m_vColor = vColor;
    if (m_pText != NULL && m_pText->m_pString != NULL)
    {
        m_pText->m_pString->SetColor(m_vColor);
    }
}

// PC 0x00529420
void CGuiTextParams::SetTextObject(CGuiText* pText)
{
    m_pText = pText;
    if (pText != NULL)
    {
        if (pText->m_pString == NULL)
        {
            char szFont[20];
            m_cFont.CopyToString(szFont);
            m_pText->m_pString = NewCAurGUIString(m_sText.CStr(),
                                                 szFont, m_vColor);
        }
        STRREF nStrRef = m_nStrRef;
        SetFont(m_cFont);
        SetText(m_sText);
        SetAlignment(m_nAlignment);
        SetColor(m_vColor);
        m_nStrRef = nStrRef;
    }
}

// PC 0x005294C0
CGuiText::CGuiText()
{
    m_pString = NULL;
    m_cParams.SetTextObject(this);
}
// PC 0x005276E0
CGuiText::~CGuiText()
{
    if (m_pString != NULL)
    {
        delete m_pString;
        m_pString = NULL;
    }
}
// PC 0x00529B50
CGuiText& CGuiText::operator=(CGuiText& cText)
{
    m_cParams = cText.m_cParams;
    return *this;
}
// PC 0x00529B70
void CGuiText::Initialize(const CGuiExtent& cExtent,
                          const CGuiTextParams& cParams)
{
    char szFont[20];

    if (m_pString != NULL)
    {
        delete m_pString;
    }
    cParams.m_cFont.CopyToString(szFont);
    m_pString = NewCAurGUIString((char*)cParams.m_sText.CStr(), szFont,
                                 cParams.m_vColor);
    m_cParams = cParams;
    m_cExtent = cExtent;
    if (m_pString != NULL)
    {
        m_pString->SetPositionBoundingRect(m_cExtent.m_nLeft, m_cExtent.m_nTop);
        m_pString->SetSizeBoundingRect(m_cExtent.m_nWidth, m_cExtent.m_nHeight);
        m_pString->SetAlignment(cParams.m_nAlignment);
        WrapString();
    }
}
// PC 0x00529560
void CGuiText::Load(CResGFF* pGFF, CResStruct& cStruct,
                    const CExoString& sName)
{
    CResStruct cText;

    if (pGFF->GetStructFromStruct(&cText, &cStruct, sName.CStr()))
    {
        BOOL bSuccess;
        m_cParams.SetFont(pGFF->ReadFieldCResRef(&cText, "FONT", bSuccess,
                                                 "fnt_console"));
        CGuiTextParams& cParams = m_cParams;
        cParams.SetColor(pGFF->ReadFieldVector(&cText, "COLOR", bSuccess,
                                               Vector(1.0f, 1.0f, 1.0f)));
        cParams.SetText(pGFF->ReadFieldCExoString(&cText, "TEXT", bSuccess, ""));
        cParams.SetStrRef(pGFF->ReadFieldDWORD(&cText, "STRREF", bSuccess, -1));
        cParams.SetAlignment(pGFF->ReadFieldINT(&cText, "ALIGNMENT", bSuccess,
                                                GUI_TEXT_ALIGNMENT_DEFAULT));
        BOOL bPulsing = pGFF->ReadFieldBYTE(&cText, "PULSING", bSuccess, 0);
        cParams.m_bPulsing = bPulsing;
        if (m_pString != NULL)
        {
            delete m_pString;
            m_pString = NULL;
        }
        char szFont[20];
        m_cParams.m_cFont.CopyToString(szFont);
        m_pString = NewCAurGUIString(cParams.m_sText.CStr(), szFont,
                                     m_cParams.m_vColor);
        cParams.SetTextObject(this);
    }
}
// PC 0x00527760
void CGuiText::Draw(float fElapsed)
{
    m_cEventScheduler.Update(this, fElapsed);
    if (m_pString != NULL)
    {
        float fAlpha = m_cParams.m_fAlpha;
        if (m_cParams.m_bPulsing != FALSE)
        {
            fAlpha = m_fPulsingAlpha;
        }
        if (fAlpha > 0.0f)
        {
            m_pString->Draw(fAlpha);
        }
    }
}
// PC 0x005297A0
void CGuiText::SetExtent(const CGuiExtent& cExtent)
{
    m_cExtent = cExtent;
    if (m_pString != NULL)
    {
        m_pString->SetPositionBoundingRect(cExtent.m_nLeft, cExtent.m_nTop);
        m_pString->SetSizeBoundingRect(cExtent.m_nWidth, cExtent.m_nHeight);
        WrapString();
    }
}

void CGuiText::WrapString()
{
    if (m_pString != NULL && m_cExtent.m_nHeight != 0 &&
        m_cExtent.m_nWidth != 0)
    {
        m_pString->WrapStrings(-1);
    }
}

// PC 0x005277C0
int CGuiText::GetIdealHeight(int nWidth)
{
    if (m_pString != NULL)
    {
        return m_pString->GetIdealPixelHeight(nWidth);
    }
    return 0;
}
// PC 0x005277E0
int CGuiText::GetIdealWidth(int nWidth)
{
    if (m_pString != NULL)
    {
        return m_pString->GetIdealPixelWidth(nWidth);
    }
    return 0;
}
// PC 0x00527800
int CGuiText::GetFontHeight()
{
    if (m_pString != NULL)
    {
        return m_pString->GetFontPixelHeight();
    }
    return 0;
}

int CGuiScene::m_nActiveLayoutRefCount[GUI_SCENE_MAX_ACTIVE_LAYOUTS];

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
CGuiIndicatorParams::CGuiIndicatorParams(const CResRef& cCorner, const CResRef& cEdge,
                                         const CResRef& cTerminator, int nStart,
                                         BOOL bStartTerminator, int nEnd,
                                         BOOL bEndTerminator, float fAlpha)
{
    m_cCornerImage = cCorner;
    m_cEdgeImage = cEdge;
    m_cTerminatorImage = cTerminator;
    m_nStart = nStart;
    m_bStartTerminator = bStartTerminator;
    m_nEnd = nEnd;
    m_bEndTerminator = bEndTerminator;
    m_fAlpha = fAlpha;
    m_pIndicator = NULL;
}

// Dead code: not in the PC executable
CGuiIndicatorParams::CGuiIndicatorParams(const CGuiIndicatorParams& cParams)
{
    m_cCornerImage = cParams.m_cCornerImage;
    m_cEdgeImage = cParams.m_cEdgeImage;
    m_cTerminatorImage = cParams.m_cTerminatorImage;
    m_nStart = cParams.m_nStart;
    m_bStartTerminator = cParams.m_bStartTerminator;
    m_nEnd = cParams.m_nEnd;
    m_bEndTerminator = cParams.m_bEndTerminator;
    m_fAlpha = cParams.m_fAlpha;
    m_pIndicator = NULL;
}

// Dead code: not in the PC executable
CGuiIndicatorParams& CGuiIndicatorParams::operator=(const CGuiIndicatorParams& cParams)
{
    m_cCornerImage = cParams.m_cCornerImage;
    m_cEdgeImage = cParams.m_cEdgeImage;
    m_cTerminatorImage = cParams.m_cTerminatorImage;
    m_nStart = cParams.m_nStart;
    m_bStartTerminator = cParams.m_bStartTerminator;
    m_nEnd = cParams.m_nEnd;
    m_bEndTerminator = cParams.m_bEndTerminator;
    m_fAlpha = cParams.m_fAlpha;
    SetIndicator(m_pIndicator);
    return *this;
}

// Dead code: not in the PC executable
void CGuiIndicatorParams::SetIndicator(CGuiIndicator* pIndicator)
{
    m_pIndicator = pIndicator;
    if (m_pIndicator != NULL)
    {
        SetCornerImage(m_cCornerImage, TRUE);
        SetEdgeImage(m_cEdgeImage, TRUE);
        SetTerminatorImage(m_cTerminatorImage, TRUE);
    }
}

// Dead code: not in the PC executable
void CGuiIndicatorParams::SetCornerImage(const CResRef& cImage, BOOL bForceReload)
{
    if (cImage != m_cCornerImage || bForceReload)
    {
        m_cCornerImage = cImage;
        if (m_pIndicator != NULL)
        {
            if (m_pIndicator->m_pCornerImage != NULL)
            {
                delete m_pIndicator->m_pCornerImage;
                m_pIndicator->m_pCornerImage = NULL;
            }
            if (m_cCornerImage.IsValid())
            {
                char szImage[17];

                m_cCornerImage.CopyToString(szImage);
                m_pIndicator->m_pCornerImage = NewCAurGUIImage(szImage);
            }
        }
    }
}

// Dead code: not in the PC executable
void CGuiIndicatorParams::SetEdgeImage(const CResRef& cImage, BOOL bForceReload)
{
    if (cImage != m_cEdgeImage || bForceReload)
    {
        m_cEdgeImage = cImage;
        if (m_pIndicator != NULL)
        {
            if (m_pIndicator->m_pEdgeImage != NULL)
            {
                delete m_pIndicator->m_pEdgeImage;
                m_pIndicator->m_pEdgeImage = NULL;
            }
            if (m_cEdgeImage.IsValid())
            {
                char szImage[17];

                m_cEdgeImage.CopyToString(szImage);
                m_pIndicator->m_pEdgeImage = NewCAurGUIImage(szImage);
            }
        }
    }
}

// Dead code: not in the PC executable
void CGuiIndicatorParams::SetTerminatorImage(const CResRef& cImage, BOOL bForceReload)
{
    if (cImage != m_cTerminatorImage || bForceReload)
    {
        m_cTerminatorImage = cImage;
        if (m_pIndicator != NULL)
        {
            if (m_pIndicator->m_pTerminatorImage != NULL)
            {
                delete m_pIndicator->m_pTerminatorImage;
                m_pIndicator->m_pTerminatorImage = NULL;
            }
            if (m_cTerminatorImage.IsValid())
            {
                char szImage[17];

                m_cTerminatorImage.CopyToString(szImage);
                m_pIndicator->m_pTerminatorImage = NewCAurGUIImage(szImage);
            }
        }
    }
}

// Dead code: not in the PC executable
CGuiIndicator::CGuiIndicator()
    : m_cParams(CResRef(), CResRef(), CResRef(), GUI_INDICATOR_TOP_LEFT, TRUE,
                GUI_INDICATOR_TOP_LEFT, TRUE, 1.0f)
{
    m_pCornerImage = NULL;
    m_pEdgeImage = NULL;
    m_pTerminatorImage = NULL;
    m_cParams.SetIndicator(this);
}

// Dead code: not in the PC executable
CGuiIndicator::~CGuiIndicator()
{
    if (m_pCornerImage != NULL)
    {
        delete m_pCornerImage;
        m_pCornerImage = NULL;
    }
    if (m_pEdgeImage != NULL)
    {
        delete m_pEdgeImage;
        m_pEdgeImage = NULL;
    }
    if (m_pTerminatorImage != NULL)
    {
        delete m_pTerminatorImage;
        m_pTerminatorImage = NULL;
    }
}

// Dead code: not in the PC executable
void CGuiIndicator::Initialize(const CGuiExtent& cExtent,
                               const CGuiIndicatorParams& cParams)
{
    m_cExtent = cExtent;
    m_cParams = cParams;
}

// Dead code: not in the PC executable
CGuiIndicator& CGuiIndicator::operator=(CGuiIndicator& cIndicator)
{
    m_cParams = cIndicator.m_cParams;
    return *this;
}

// Dead code: not in the PC executable
void CGuiIndicator::SetExtent(const CGuiExtent& cExtent)
{
    m_cExtent = cExtent;
}

// Dead code: not in the PC executable
void CGuiIndicator::Draw(float fElapsed)
{
    m_cEventScheduler.Update(this, fElapsed);
    if (m_cExtent.m_nWidth == 0 || m_cExtent.m_nHeight == 0 || m_pCornerImage == NULL || m_pEdgeImage == NULL)
    {
        return;
    }
    if (m_pEdgeImage->GetImageHeight() != m_pEdgeImage->GetImageWidth() ||
        m_pCornerImage->GetImageHeight() != m_pCornerImage->GetImageWidth() ||
        m_pCornerImage->GetImageWidth() != m_pEdgeImage->GetImageWidth())
    {
        EXOWARNING(FALSE, "CGuiIndicator::Draw - things need to be square");
        return;
    }
    if (m_pTerminatorImage != NULL &&
        (m_pTerminatorImage->GetImageHeight() != m_pTerminatorImage->GetImageWidth() ||
         m_pTerminatorImage->GetImageWidth() != m_pCornerImage->GetImageWidth()) &&
        (m_cParams.m_bStartTerminator || m_cParams.m_bEndTerminator))
    {

        EXOWARNING(FALSE, "CGuiIndicator::Draw - things need to be square");
        return;
    }

    int nStart = m_cParams.m_nStart;
    int nEnd = m_cParams.m_nEnd;
    if (nStart == nEnd)
    {
        // no direction to draw in

        EXOWARNING(FALSE, "CGuiIndicator::Draw - This is stupid and I'm not drawing it");
    }
    else if ((nStart ^ nEnd) & GUI_INDICATOR_BOTTOM)
    {
        if ((nStart ^ nEnd) & GUI_INDICATOR_RIGHT)
        {
            DrawJointedLine();
        }
        else
        {
            DrawStraightVertLine();
        }
    }
    else
    {
        DrawStraightHorzLine();
    }
    CAurGUIImage::FlushBuffer(CAurGUIImage::cm_fAlpha);
}

// Dead code: not in the PC executable
void CGuiIndicator::DrawStraightHorzLine()
{
    int nFree = m_cExtent.m_nWidth;
    int nLength = m_pEdgeImage->GetImageWidth();
    int nThickness = m_pEdgeImage->GetImageHeight();
    BOOL bLeft = FALSE;
    BOOL bRight = FALSE;
    if (m_cParams.m_nStart & GUI_INDICATOR_RIGHT)
    {
        if (m_pTerminatorImage != NULL)
        {
            bRight = m_cParams.m_bStartTerminator;
            bLeft = m_cParams.m_bEndTerminator;
        }
    }
    else if (m_pTerminatorImage != NULL)
    {
        bLeft = m_cParams.m_bStartTerminator;
        bRight = m_cParams.m_bEndTerminator;
    }
    float fAlpha = m_cParams.m_fAlpha;
    int nLine = m_cExtent.m_nTop;
    if ((m_cParams.m_nStart & GUI_INDICATOR_BOTTOM) && m_cExtent.m_nTop + m_cExtent.m_nHeight - nThickness >= nLine)
    {
        nLine = m_cExtent.m_nTop + m_cExtent.m_nHeight - nThickness;
    }
    if (nThickness > m_cExtent.m_nHeight)
    {
        nThickness = m_cExtent.m_nHeight;
    }

    nFree -= (bLeft ? nLength : 0) + (bRight ? nLength : 0);
    int nTiles = 0;
    if (nFree > 0)
    {
        nTiles = nFree / nLength;
        if (nTiles == 0 && nFree >= nLength / 2)
        {
            nTiles = 1;
        }
    }
    int nHalf = m_cExtent.m_nWidth / 2;
    AurGUIDrawData cData;
    cData.SetColor(CGuiDrawable::NO_COLOURING, fAlpha);
    if (nTiles != 0)
    {
        int nRest = nFree - nLength * nTiles;
        int nExtra = nRest / nTiles;
        nRest -= nTiles * nExtra;
        if (bLeft)
        {
            cData.SetExtent(m_cExtent.m_nLeft, nLine, nLength, nThickness);
            cData.SetTransforms(0, 270.0f, false);
            m_pTerminatorImage->Draw(cData);
        }
        if (bRight)
        {
            cData.SetExtent(m_cExtent.m_nWidth + m_cExtent.m_nLeft - nLength, nLine, nLength, nThickness);
            cData.SetTransforms(0, 90.0f, false);
            m_pTerminatorImage->Draw(cData);
        }
        int nPosition = m_cExtent.m_nLeft + (bLeft ? nLength : 0);
        cData.SetTransforms(0, 0.0f, false);
        cData.m_bBuffered = true;
        for (int nTile = 0; nTile < nTiles; nTile++)
        {
            int nTileLength = nLength + nExtra;
            if (nRest != 0)
            {
                nTileLength++;
                nRest--;
            }
            cData.SetExtent(nPosition, nLine, nTileLength, nThickness);
            m_pEdgeImage->Draw(cData);
            nPosition += nTileLength;
        }
    }
    else
    {
        if (bLeft)
        {
            cData.SetExtent(m_cExtent.m_nLeft, nLine, nHalf, nThickness);
            cData.SetTransforms(0, 270.0f, false);
            m_pTerminatorImage->Draw(cData);
        }
        if (bRight)
        {
            cData.SetExtent(nHalf, nLine, nHalf + (m_cExtent.m_nWidth & 1), nThickness);
            cData.SetTransforms(0, 0.0f, false);
            m_pTerminatorImage->Draw(cData);
        }
    }
}

// Dead code: not in the PC executable
void CGuiIndicator::DrawStraightVertLine()
{
    int nFree = m_cExtent.m_nHeight;
    int nThickness = m_pEdgeImage->GetImageWidth();
    int nLength = m_pEdgeImage->GetImageHeight();
    BOOL bTop = FALSE;
    BOOL bBottom = FALSE;
    if (m_cParams.m_nStart & GUI_INDICATOR_BOTTOM)
    {
        if (m_pTerminatorImage != NULL)
        {
            bBottom = m_cParams.m_bStartTerminator;
            bTop = m_cParams.m_bEndTerminator;
        }
    }
    else if (m_pTerminatorImage != NULL)
    {
        bTop = m_cParams.m_bStartTerminator;
        bBottom = m_cParams.m_bEndTerminator;
    }
    float fAlpha = m_cParams.m_fAlpha;
    int nLine = m_cExtent.m_nLeft;
    if ((m_cParams.m_nStart & GUI_INDICATOR_RIGHT) && m_cExtent.m_nLeft + m_cExtent.m_nWidth - nThickness >= nLine)
    {
        nLine = m_cExtent.m_nLeft + m_cExtent.m_nWidth - nThickness;
    }
    if (nThickness > m_cExtent.m_nWidth)
    {
        nThickness = m_cExtent.m_nWidth;
    }

    nFree -= (bTop ? nLength : 0) + (bBottom ? nLength : 0);
    int nTiles = 0;
    if (nFree > 0)
    {
        nTiles = nFree / nLength;
        if (nTiles == 0 && nFree >= nLength / 2)
        {
            nTiles = 1;
        }
    }
    int nHalf = m_cExtent.m_nHeight / 2;
    AurGUIDrawData cData;
    cData.SetColor(CGuiDrawable::NO_COLOURING, fAlpha);
    if (nTiles != 0)
    {
        int nRest = nFree - nLength * nTiles;
        int nExtra = nRest / nTiles;
        nRest -= nTiles * nExtra;
        if (bTop)
        {
            cData.SetExtent(nLine, m_cExtent.m_nTop, nThickness, nLength);
            cData.SetTransforms(0, 180.0f, false);
            m_pTerminatorImage->Draw(cData);
        }
        if (bBottom)
        {
            cData.SetExtent(nLine, m_cExtent.m_nHeight + m_cExtent.m_nTop - nLength, nThickness, nLength);
            cData.SetTransforms(0, 0.0f, false);
            m_pTerminatorImage->Draw(cData);
        }
        int nPosition = m_cExtent.m_nTop + (bTop ? nLength : 0);
        cData.m_bBuffered = true;
        cData.SetTransforms(0, 270.0f, false);
        for (int nTile = 0; nTile < nTiles; nTile++)
        {
            int nTileLength = nLength + nExtra;
            if (nRest != 0)
            {
                nTileLength++;
                nRest--;
            }
            cData.SetExtent(nLine, nPosition, nThickness, nTileLength);
            m_pEdgeImage->Draw(cData);
            nPosition += nTileLength;
        }
    }
    else
    {
        if (bTop)
        {
            cData.SetExtent(nLine, m_cExtent.m_nTop, nThickness, nHalf);
            cData.SetTransforms(0, 180.0f, false);
            m_pTerminatorImage->Draw(cData);
        }
        if (bBottom)
        {
            cData.SetExtent(nLine, nHalf, nThickness, nHalf + (m_cExtent.m_nHeight & 1));
            cData.SetTransforms(0, 0.0f, false);
            m_pTerminatorImage->Draw(cData);
        }
    }
}

// Dead code: not in the PC executable
void CGuiIndicator::DrawJointedLine()
{
    BOOL bStart = m_pTerminatorImage != NULL && m_cParams.m_bStartTerminator;
    BOOL bEnd = m_pTerminatorImage != NULL && m_cParams.m_bEndTerminator;
    float fAlpha = m_cParams.m_fAlpha;
    int nStart = m_cParams.m_nStart;
    int nEdgeWidth = m_pEdgeImage->GetImageWidth();
    int nEdgeHeight = m_pEdgeImage->GetImageHeight();
    int nWidth = m_cExtent.m_nWidth;
    int nHeight = m_cExtent.m_nHeight;

    // the line leaves the start sideways and comes to the end upright
    BOOL bColumns = FALSE;
    int nColumns = 0;
    int nExtraWidth = 0;
    int nRestWidth = nWidth - nEdgeWidth - (bStart ? nEdgeWidth : 0);
    if (nRestWidth > 0)
    {
        nColumns = nRestWidth / nEdgeWidth;
        if (nColumns == 0 && nRestWidth >= nEdgeWidth / 2)
        {
            nColumns = 1;
        }
        nRestWidth = nRestWidth - nEdgeWidth * nColumns;
        if (nColumns != 0)
        {
            nExtraWidth = nRestWidth / nColumns;
            bColumns = TRUE;
        }
    }
    BOOL bRows = FALSE;
    int nRows = 0;
    int nExtraHeight = 0;
    int nRestHeight = nHeight - nEdgeHeight - (bEnd ? nEdgeHeight : 0);
    if (nRestHeight > 0)
    {
        nRows = nRestHeight / nEdgeHeight;
        if (nRows == 0 && nRestHeight >= nEdgeHeight / 2)
        {
            nRows = 1;
        }
        nRestHeight = nRestHeight - nEdgeHeight * nRows;
        if (nRows != 0)
        {
            nExtraHeight = nRestHeight / nRows;
            bRows = TRUE;
        }
    }

    CGuiExtent cCorner;
    CGuiExtent cStart;
    CGuiExtent cEnd;
    int nColumnX = 0;
    int nRowY = 0;
    float fCornerRotation = 0.0f;
    float fColumnRotation = 0.0f;
    float fRowRotation = 0.0f;
    switch (nStart)
    {
    case GUI_INDICATOR_TOP_LEFT:
        cStart.m_nLeft = m_cExtent.m_nLeft;
        cCorner.m_nLeft = m_cExtent.m_nLeft;
        cCorner.m_nWidth = nWidth;
        if (bColumns)
        {
            cCorner.m_nLeft = m_cExtent.m_nLeft + nWidth - nEdgeWidth;
            cCorner.m_nWidth = nEdgeWidth;
            cStart.m_nWidth = nEdgeWidth;
        }
        else if (bStart)
        {
            cStart.m_nWidth = nWidth / 2;
            cCorner.m_nWidth = nWidth - nWidth / 2;
            cCorner.m_nLeft = m_cExtent.m_nLeft + cStart.m_nWidth;
        }
        cCorner.m_nTop = m_cExtent.m_nTop;
        cCorner.m_nHeight = nHeight;
        if (bRows)
        {
            cEnd.m_nTop = m_cExtent.m_nTop + nHeight - nEdgeHeight;
            cCorner.m_nHeight = nEdgeHeight;
            cEnd.m_nHeight = nEdgeHeight;
        }
        else if (bEnd)
        {
            cEnd.m_nHeight = nHeight / 2;
            cCorner.m_nHeight = nHeight - nHeight / 2;
            cEnd.m_nTop = m_cExtent.m_nTop + cCorner.m_nHeight;
        }
        cStart.m_nTop = m_cExtent.m_nTop;
        cStart.m_nHeight = cCorner.m_nHeight;
        cEnd.m_nLeft = cCorner.m_nLeft;
        cEnd.m_nWidth = cCorner.m_nWidth;
        nColumnX = cStart.m_nLeft + (bStart ? nEdgeWidth : 0);
        nRowY = m_cExtent.m_nTop + nEdgeHeight;
        fCornerRotation = 270.0f;
        fRowRotation = 270.0f;
        break;
    case GUI_INDICATOR_BOTTOM_LEFT:
        cStart.m_nLeft = m_cExtent.m_nLeft;
        cCorner.m_nWidth = nWidth;
        if (bColumns)
        {
            cCorner.m_nLeft = m_cExtent.m_nLeft + nWidth - nEdgeWidth;
            cCorner.m_nWidth = nEdgeWidth;
            cStart.m_nWidth = nEdgeWidth;
        }
        else if (bStart)
        {
            cStart.m_nWidth = nWidth / 2;
            cCorner.m_nWidth = nWidth - nWidth / 2;
            cCorner.m_nLeft = m_cExtent.m_nLeft + cStart.m_nWidth;
        }
        cEnd.m_nTop = m_cExtent.m_nTop;
        cCorner.m_nTop = m_cExtent.m_nTop;
        cCorner.m_nHeight = nHeight;
        if (bRows)
        {
            cCorner.m_nTop = m_cExtent.m_nTop + nHeight - nEdgeHeight;
            cCorner.m_nHeight = nEdgeHeight;
            cEnd.m_nHeight = nEdgeHeight;
        }
        else if (bEnd)
        {
            cEnd.m_nHeight = nHeight / 2;
            cCorner.m_nHeight = nHeight - nHeight / 2;
            cCorner.m_nTop = m_cExtent.m_nTop + cEnd.m_nHeight;
        }
        cStart.m_nTop = cCorner.m_nTop;
        cStart.m_nHeight = cCorner.m_nHeight;
        cEnd.m_nLeft = cCorner.m_nLeft;
        cEnd.m_nWidth = cCorner.m_nWidth;
        nColumnX = cStart.m_nLeft + (bStart ? nEdgeWidth : 0);
        nRowY = m_cExtent.m_nTop + (bEnd ? nEdgeHeight : 0);
        fCornerRotation = 180.0f;
        fColumnRotation = 180.0f;
        fRowRotation = 270.0f;
        break;
    case GUI_INDICATOR_TOP_RIGHT:
        cCorner.m_nLeft = m_cExtent.m_nLeft;
        cCorner.m_nWidth = nWidth;
        if (bColumns)
        {
            cStart.m_nLeft = m_cExtent.m_nLeft + nWidth - nEdgeWidth;
            cCorner.m_nWidth = nEdgeWidth;
            cStart.m_nWidth = nEdgeWidth;
        }
        else if (bStart)
        {
            cStart.m_nWidth = nWidth / 2;
            cCorner.m_nWidth = nWidth - nWidth / 2;
            cStart.m_nLeft = m_cExtent.m_nLeft + cCorner.m_nWidth;
        }
        cCorner.m_nTop = m_cExtent.m_nTop;
        cCorner.m_nHeight = nHeight;
        if (bRows)
        {
            cEnd.m_nTop = m_cExtent.m_nTop + nHeight - nEdgeHeight;
            cCorner.m_nHeight = nEdgeHeight;
            cStart.m_nHeight = nEdgeHeight;
        }
        else if (bEnd)
        {
            cCorner.m_nHeight = nHeight - nHeight / 2;
            cEnd.m_nTop = m_cExtent.m_nTop + cCorner.m_nHeight;
        }
        cStart.m_nTop = m_cExtent.m_nTop;
        cEnd.m_nLeft = cCorner.m_nLeft;
        cEnd.m_nWidth = cCorner.m_nWidth;
        cEnd.m_nHeight = cCorner.m_nHeight;
        nColumnX = cCorner.m_nLeft + nEdgeWidth;
        nRowY = m_cExtent.m_nTop + nEdgeHeight;
        fRowRotation = 90.0f;
        break;
    case GUI_INDICATOR_BOTTOM_RIGHT:
        cCorner.m_nLeft = m_cExtent.m_nLeft;
        cCorner.m_nWidth = nWidth;
        if (bColumns)
        {
            cEnd.m_nLeft = m_cExtent.m_nLeft + nWidth - nEdgeWidth;
            cCorner.m_nWidth = nEdgeWidth;
            cEnd.m_nWidth = nEdgeWidth;
        }
        else if (bEnd)
        {
            cEnd.m_nWidth = nWidth / 2;
            cCorner.m_nWidth = nWidth - nWidth / 2;
            cEnd.m_nLeft = m_cExtent.m_nLeft + cCorner.m_nWidth;
        }
        cStart.m_nTop = m_cExtent.m_nTop;
        cCorner.m_nTop = m_cExtent.m_nTop;
        cCorner.m_nHeight = nHeight;
        if (bRows)
        {
            cCorner.m_nTop = m_cExtent.m_nTop + nHeight - nEdgeHeight;
            cCorner.m_nHeight = nEdgeHeight;
            cStart.m_nHeight = nEdgeHeight;
        }
        else if (bStart)
        {
            cStart.m_nHeight = nHeight / 2;
            cCorner.m_nHeight = nHeight - nHeight / 2;
            cCorner.m_nTop = m_cExtent.m_nTop + cStart.m_nHeight;
        }
        cStart.m_nLeft = cCorner.m_nLeft;
        cStart.m_nWidth = cCorner.m_nWidth;
        cEnd.m_nTop = cCorner.m_nTop;
        cEnd.m_nHeight = cCorner.m_nHeight;
        nColumnX = cCorner.m_nLeft + nEdgeWidth;
        nRowY = m_cExtent.m_nTop + (bStart ? nEdgeHeight : 0);
        fCornerRotation = 90.0f;
        fColumnRotation = 180.0f;
        fRowRotation = 90.0f;
        break;
    }

    AurGUIDrawData cData;
    cData.SetTransforms(0, 0.0f, false);
    cData.SetColor(CGuiDrawable::NO_COLOURING, fAlpha);
    cData.m_bBuffered = true;
    cData.m_fRotation = fColumnRotation;
    nRestWidth -= nColumns * nExtraWidth;
    for (; nColumns > 0; nColumns--)
    {
        int nTileWidth = nEdgeWidth + nExtraWidth;
        if (nRestWidth != 0)
        {
            nTileWidth++;
            nRestWidth--;
        }
        cData.SetExtent(nColumnX, cCorner.m_nTop, nTileWidth, cCorner.m_nHeight);
        m_pEdgeImage->Draw(cData);
        nColumnX += nTileWidth;
    }
    cData.m_fRotation = fRowRotation;
    nRestHeight -= nRows * nExtraHeight;
    for (; nRows > 0; nRows--)
    {
        int nTileHeight = nEdgeHeight + nExtraHeight;
        if (nRestHeight != 0)
        {
            nTileHeight++;
            nRestHeight--;
        }
        cData.SetExtent(cCorner.m_nLeft, nRowY, cCorner.m_nWidth, nTileHeight);
        m_pEdgeImage->Draw(cData);
        nRowY += nTileHeight;
    }
    cData.SetExtent(cCorner.m_nLeft, cCorner.m_nTop, cCorner.m_nWidth, cCorner.m_nHeight);
    cData.m_fRotation = fCornerRotation;
    m_pCornerImage->Draw(cData);
    if (bStart)
    {
        cData.SetExtent(cStart.m_nLeft, cStart.m_nTop, cStart.m_nWidth, cStart.m_nHeight);
        cData.m_fRotation = fRowRotation;
        m_pTerminatorImage->Draw(cData);
    }
    if (bEnd)
    {
        cData.SetExtent(cEnd.m_nLeft, cEnd.m_nTop, cEnd.m_nWidth, cEnd.m_nHeight);
        cData.m_fRotation = fColumnRotation;
        m_pTerminatorImage->Draw(cData);
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00529C40
CGuiScene::CGuiScene()
{
    m_pScene = NewCAurScene("scene");
    m_pCamera = NewCAurCamera("camera");
    if (m_pScene == NULL || m_pCamera == NULL)
    {
        EXOWARNING(FALSE, "CGuiScene::CGuiScene - couldn't create scene or camera.  aborting gui scene construction.");
        return;
    }
    m_pScene->DisableVisibilityGraph();
    m_pScene->SetFog(FALSE);
    m_pCamera->SetClipDist(0.1f, 10000.0f);
    m_pCamera->AttachToScene(m_pScene, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    m_nRooms = 0;
    m_pRooms = NULL;
    m_pActiveRoom = NULL;
    m_vColor = NO_COLOURING;
}

// PC 0x00529810
CGuiScene::~CGuiScene()
{
    for (int nModel = 0; nModel < GetNumModels(); nModel++)
    {
        if (m_lModels[nModel] != NULL)
        {
            delete m_lModels[nModel];
        }
    }
    CExoArrayList<CAurObject*>& lModels = m_lModels;
    lModels.num = 0;
    if (m_pCamera != NULL)
    {
        delete m_pCamera;
        m_pCamera = NULL;
    }
    if (m_pScene != NULL)
    {
        delete m_pScene;
        m_pScene = NULL;
    }
    delete[] m_pRooms;
    m_pRooms = NULL;
    DereferenceLayout(m_sLayout);
}

int CGuiScene::m_nNumActiveLayouts;
CExoString CGuiScene::m_szActiveLayouts[GUI_SCENE_MAX_ACTIVE_LAYOUTS];

// PC 0x00529DB0
CAurObject* CGuiScene::AddModel(const CExoString& sModel, int nModel)
{
    CAurObject* pModel;

    pModel = NewCAurObject((char*)sModel.CStr(), "", NULL, NULL, NULL);
    return AddModel(pModel, nModel, TRUE) ? pModel : NULL;
}

BOOL CGuiScene::AddModel(CAurObject* pModel, int nModel, BOOL bAttach)
{
    if (pModel == NULL)
    {
        return FALSE;
    }

    if (nModel < 0 || nModel >= m_lModels.num)
    {
        m_lModels.Add(pModel);
    }
    else
    {
        m_lModels.Insert(pModel, nModel);
    }

    if (bAttach)
    {
        pModel->AttachToScene(m_pScene, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    }

    return TRUE;
}

// PC 0x00529970
int CGuiScene::RemoveModel(int nModel, BOOL bDestroy)
{
    if (nModel < 0 || nModel >= m_lModels.num)
    {
        return 0;
    }
    CAurObject* pModel = m_lModels[nModel];
    m_lModels.DelIndex(nModel);
    if (bDestroy && pModel != NULL)
    {
        delete pModel;
    }
    return 1;
}

// PC 0x00527820
void CGuiScene::Draw(float fElapsed)
{
    m_cEventScheduler.Update(this, fElapsed);
    g_pAppBase->m_cInterpManager.Update(fElapsed);
    if (m_pActiveRoom != NULL)
    {
        Vector vFocus = m_pCamera->GetPosition();
        vFocus.m_fZ = m_pActiveRoom->ComputeHeight(vFocus, FALSE, FALSE);
        if (m_pActiveRoom->GetAuroraRoom()->RoomGobCount() > 0)
        {
            CAurObject* pRoomModel = m_pActiveRoom->GetAuroraRoom()->GetRoomGob(0);
            if (pRoomModel != NULL)
            {
                CAurPart* pHook = pRoomModel->GetPart("playerhook");
                if (pHook != NULL)
                {
                    Quaternion qOrientation;
                    pHook->GetWorld(vFocus, qOrientation);
                }
            }
        }
        m_pScene->Animate(fElapsed, TRUE);
        m_pScene->SetSceneFocus(vFocus);
    }
    else
    {
        m_pScene->Animate(fElapsed, TRUE);
    }

    if (AurGUISetupViewport(m_cExtent.m_nLeft, m_cExtent.m_nTop, m_cExtent.m_nWidth, m_cExtent.m_nHeight,
                            m_vColor, TRUE, 1.0f))
    {
        if (AurGUISetupRenderViewport())
        {
            m_pCamera->RenderScene();
            AurGUICloseRenderViewport();
        }
        AurGUICloseViewport();
    }
}

// PC 0x00527980
int CGuiScene::IsLayoutLoaded(CExoString& sLayout)
{
    int nFound = -1;
    for (int nLayout = 0; nLayout < GUI_SCENE_MAX_ACTIVE_LAYOUTS; ++nLayout)
    {
        if (sLayout == m_szActiveLayouts[nLayout])
        {
            nFound = nLayout;
            break;
        }
    }
    return nFound;
}

int CGuiScene::GetFreeLayoutIndex()
{
    for (int nLayout = 0; nLayout < GUI_SCENE_MAX_ACTIVE_LAYOUTS; ++nLayout)
    {
        if (m_szActiveLayouts[nLayout].IsEmpty())
        {
            return nLayout;
        }
    }
    return -1;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005279C0
void CGuiScene::ReferenceLayout(CExoString& sLayout)
{
    int nLayout = IsLayoutLoaded(sLayout);
    if (nLayout < 0)
    {
        EXOASSERT(m_nNumActiveLayouts < GUI_SCENE_MAX_ACTIVE_LAYOUTS);
        int nFree = GetFreeLayoutIndex();
        CExoString sPath("HD0:\\Data\\");
        sPath = sPath + sLayout;
        CExoString sImage(sPath);
        sImage = sImage + "-a";
        if (!sLayout.ComparePrefixNoCase("aeg", 3) ||
            g_pAppBase->GetGuiManager()->IsGameSceneSaved())
        {
            g_pExoResMan->AddResourceImageFile(sImage, FALSE, FALSE, TRUE);
        }
        m_szActiveLayouts[nFree] = sLayout;
        ++m_nNumActiveLayouts;
        m_nActiveLayoutRefCount[nFree] = 1;
    }
    else
    {
        ++m_nActiveLayoutRefCount[nLayout];
    }
}

// PC 0x00527BD0
void CGuiScene::DereferenceLayout(CExoString& sLayout)
{
    int nLayout = IsLayoutLoaded(sLayout);
    if (nLayout >= 0 && --m_nActiveLayoutRefCount[nLayout] <= 0)
    {
        CExoString sPath("HD0:\\Data\\");
        sPath = sPath + sLayout;
        CExoString sImage(sPath);
        sImage = sImage + "-a";
        g_pExoResMan->RemoveResourceImageFile(sImage);
        --m_nNumActiveLayouts;
        m_szActiveLayouts[nLayout] = "";
        m_nActiveLayoutRefCount[nLayout] = 0;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00527D20
BOOL CGuiScene::LoadLayout(CExoString& sLayout)
{
    m_sLayout = sLayout;
    ReferenceLayout(m_sLayout);
    CLYT* pLayout = new CLYT;
    if (!pLayout->LoadLayout(m_sLayout))
    {
        EXOWARNING(FALSE, "CGuiScene::LoadLayout(): Could not load Layout.");
        delete pLayout;
        DereferenceLayout(sLayout);
        return FALSE;
    }

    CIniParser cParser;
    BOOL bArtSettingsLoaded = cParser.LoadResource(m_sLayout.CStr(), RESTYPE_ART) != NULL;
    if (bArtSettingsLoaded)
    {
        CArea::DotArtLoadScene(cParser);
    }
    m_nRooms = pLayout->GetRoomCount();
    m_pRooms = new CRoom[m_nRooms];
    for (int nRoom = 0; nRoom < m_nRooms; nRoom++)
    {
        m_pRooms[nRoom].SetResRef(pLayout->GetRoomName(nRoom));
        m_pRooms[nRoom].SetPosition(pLayout->GetRoomPosition(nRoom));
        m_pRooms[nRoom].LoadWalkMesh();
        m_pRooms[nRoom].TransformToWorld();
        m_pRooms[nRoom].SpawnRoom(pLayout->GetRoomName(nRoom), pLayout->GetRoomPosition(nRoom), m_pScene);
        ((Scene*)m_pScene)->LoadRoom(m_pRooms[nRoom].GetAuroraRoom());
        if (bArtSettingsLoaded)
        {
            CArea::DotArtLoadRoom(cParser, m_pRooms[nRoom]);
        }
    }
    pLayout->UnloadLayout();
    delete pLayout;
    return TRUE;
}

// PC 0x005299C0
CRoom* CGuiScene::ActivateCameraParms()
{
    for (int nRoom = 0; nRoom < m_nRooms; nRoom++)
    {
        if (ActivateCameraParms(&m_pRooms[nRoom]))
        {
            return &m_pRooms[nRoom];
        }
    }
    return NULL;
}

CAurScene* CGuiScene::RSRGetScene()
{
    return m_pScene;
}

// PC 0x00527F90
BOOL CGuiScene::ActivateCameraParms(CRoom* pRoom)
{
    CCameraParameters* pParameters = pRoom->m_pCameraParameters;
    CAurObject* pRoomModel = NULL;
    CAurPart* pLookAt = NULL;
    if (pRoom->GetAuroraRoom()->RoomGobCount() > 0)
    {
        for (int nGob = 0; nGob < pRoom->GetAuroraRoom()->RoomGobCount(); nGob++)
        {
            pRoomModel = pRoom->GetAuroraRoom()->GetRoomGob(nGob);
            if (pRoomModel != NULL)
            {
                pLookAt = pRoomModel->GetPart("lookat");
                if (pLookAt != NULL)
                {
                    break;
                }
            }
        }
    }
    if (pRoomModel != NULL && pParameters != NULL && pLookAt != NULL)
    {
        CBezierTrack* pTrack = pParameters->m_pBezierTrack;
        if (pTrack != NULL)
        {
            CCameraTrackFollower* pFollower = new CCameraTrackFollower(m_pCamera->AsCAurObject(), pRoomModel, pLookAt);
            m_pCamera->SetBehavior(pFollower, TRUE);
            pFollower->Activate(pParameters, NULL, NULL);
            pFollower->m_fTargetHeight = 0.0f;
            Vector vPosition(0.0f, 0.0f, 0.0f);
            pTrack->BezierGetPointOnCurve(0, 0.0f, &vPosition);
            m_pCamera->SetPosition(vPosition);
            pRoom->SetRoomSettings(this, NULL, FALSE, FALSE);
            pRoomModel->PlayAnimation("ACTION", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP | Gob::ANIMATION_FLAG_RESTART, 0.0f, -1.0f, NULL);
            m_pActiveRoom = pRoom;
            m_pCamera->SetViewAngle(pParameters->m_fViewAngle);
            return TRUE;
        }
    }
    return FALSE;
}

CAurCamera* CGuiScene::RSRGetCamera()
{
    return NULL;
}

CPlayerCreature* CGuiScene::RSRGetPlayerCreature()
{
    return NULL;
}

BOOL CGuiScene::RSRAllowFadingSettings()
{
    return FALSE;
}

// PC 0x00528180
Vector CGuiScene::GetModelAttachPoint(CRoom* pRoom)
{
    CAurObject* pRoomModel = NULL;
    if (pRoom->GetAuroraRoom()->RoomGobCount() > 0)
    {
        pRoomModel = pRoom->GetAuroraRoom()->GetRoomGob(0);
    }
    Vector vPosition(0.0f, 0.0f, 0.0f);
    if (pRoomModel != NULL)
    {
        CAurPart* pHook = pRoomModel->GetPart("playerhook");
        if (pHook != NULL)
        {
            Quaternion qOrientation;
            pHook->GetWorld(vPosition, qOrientation);
        }
    }
    return vPosition;
}

// PC 0x00528230
Quaternion CGuiScene::GetModelOrientation(CRoom* pRoom)
{
    CAurObject* pRoomModel = NULL;
    if (pRoom->GetAuroraRoom()->RoomGobCount() > 0)
    {
        pRoomModel = pRoom->GetAuroraRoom()->GetRoomGob(0);
    }
    Quaternion qOrientation;
    if (pRoomModel != NULL)
    {
        CAurPart* pHook = pRoomModel->GetPart("playerhook");
        if (pHook != NULL)
        {
            Vector vPosition(0.0f, 0.0f, 0.0f);
            pHook->GetWorld(vPosition, qOrientation);
        }
    }
    return qOrientation;
}
void CGuiScene::PointCameraAtObject(CAurObject* pObject, float fHeight, Vector* pCameraPosition)
{
    Vector vPosition;
    if (pObject != NULL)
    {
        vPosition = pObject->GetPosition();
    }
    else
    {
        vPosition = Vector(0.0f, 0.0f, 0.0f);
    }
    PointCameraAtPosition(vPosition, fHeight, pCameraPosition);
}

// PC 0x005282E0
void CGuiScene::PointCameraAtPosition(Vector vPosition, float fHeight,
                                      Vector* pCameraPosition)
{
    if (pCameraPosition != NULL)
    {
        m_pCamera->SetPosition(*pCameraPosition);
    }
    vPosition.m_fZ += fHeight;
    Vector vDirection = m_pCamera->GetPosition() - vPosition;
    vDirection.Normalize();
    float fYaw = Yaw(vDirection) + 180.0f;
    float fPitch = 90.0f - Pitch(vDirection);
    m_pCamera->SetOrientation(YawPitchRoll(fYaw, fPitch, 0.0f));
}
