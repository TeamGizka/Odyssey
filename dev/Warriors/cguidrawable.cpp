///////////////////////////////////////////////////////////////////////////////
//  cguidrawable.cpp
//
//  The borders, images, texts and scenes the interface controls draw.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "resgff.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurgui.h"
#include "../Aurora/aurtexman.h"

Vector CGuiDrawable::NO_COLOURING(-1.0f, -1.0f, -1.0f);

float CGuiDrawable::m_fAlphaPulseTimer = 0.75f;
float CGuiDrawable::m_fPulsingAlpha = 1.0f;
int CGuiDrawable::m_bAlphaPulsingUp;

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
    m_nFillMode = nFillMode;
    m_bPulsing = 0;
    m_fHilightAlpha = fAlpha;
    m_vColor = vColor;
    m_bLowAlpha = 0;
    m_bHighAlpha = 0;
    m_bRoundTilesX = 1;
    m_bRoundTilesY = 1;
    m_pBorder = NULL;
    m_fRotation = 0.0f;
    m_nInnerOffset = nInnerOffset;
    m_b6VertexPoly = 0;
}
// PC 0x005283D0
CGuiBorderParams::CGuiBorderParams(const CGuiBorderParams& cParams)
{
    m_cCornerImage = cParams.m_cCornerImage;
    m_cEdgeImage = cParams.m_cEdgeImage;
    m_cFillImage = cParams.m_cFillImage;
    m_nFillMode = cParams.m_nFillMode;
    m_fRotation = cParams.m_fRotation;
    m_nBorderDim = cParams.GetBorderDim();
    m_fHilightAlpha = cParams.m_fHilightAlpha;
    m_bPulsing = cParams.m_bPulsing;
    m_vColor = cParams.m_vColor;
    m_bLowAlpha = cParams.m_bLowAlpha;
    m_bHighAlpha = cParams.m_bHighAlpha;
    m_nInnerOffset = cParams.m_nInnerOffset;
    m_pBorder = NULL;
    m_bRoundTilesX = cParams.m_bRoundTilesX;
    m_bRoundTilesY = cParams.m_bRoundTilesY;
    m_b6VertexPoly = cParams.m_b6VertexPoly;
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
// PC 0x00528500
CGuiBorderParams& CGuiBorderParams::operator=(const CGuiBorderParams& cParams)
{
    m_cCornerImage = cParams.m_cCornerImage;
    m_cEdgeImage = cParams.m_cEdgeImage;
    m_cFillImage = cParams.m_cFillImage;
    m_nFillMode = cParams.m_nFillMode;
    m_fRotation = cParams.m_fRotation;
    m_nBorderDim = cParams.GetBorderDim();
    m_fHilightAlpha = cParams.m_fHilightAlpha;
    m_bPulsing = cParams.m_bPulsing;
    m_vColor = cParams.m_vColor;
    m_bLowAlpha = cParams.m_bLowAlpha;
    m_bHighAlpha = cParams.m_bHighAlpha;
    m_nInnerOffset = cParams.m_nInnerOffset;
    SetBorder(m_pBorder);
    m_bRoundTilesX = cParams.m_bRoundTilesX;
    m_bRoundTilesY = cParams.m_bRoundTilesY;
    m_b6VertexPoly = cParams.m_b6VertexPoly;
    return *this;
}
// PC 0x00526A30
void CGuiBorderParams::SetCornerImage(const CResRef& cImage, int bForceReload)
{
    if (cImage != m_cCornerImage || bForceReload != 0)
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
void CGuiBorderParams::SetEdgeImage(const CResRef& cImage, int bForceReload)
{
    if (cImage != m_cEdgeImage || bForceReload != 0)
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
void CGuiBorderParams::SetFillImage(const CResRef& cImage, int bForceReload)
{
    if (cImage != m_cFillImage || bForceReload != 0)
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
// PC 0x00526C50
void CGuiBorderParams::SetPulsingAlpha(int bPulsing, int bLowAlpha,
                                       int bHighAlpha)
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
// PC 0x00528780
CGuiBorder& CGuiBorder::operator=(CGuiBorder& cBorder)
{
    m_cParams = cBorder.m_cParams;
    return *this;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x005287A0
void CGuiBorder::Load(CResGFF* pGFF, CResStruct& cStruct,
                      const CExoString& sName)
{
    CResStruct cBorder;
    EXOASSERT(pGFF);

    if (pGFF->GetStructFromStruct(&cBorder, &cStruct, (char*)sName.CStr()))
    {
        int bSuccess;

        m_cParams.SetCornerImage(pGFF->ReadFieldCResRef(&cBorder, "CORNER",
                                                        bSuccess, ""));
        CGuiBorderParams& cParams = m_cParams;
        cParams.SetEdgeImage(pGFF->ReadFieldCResRef(&cBorder, "EDGE",
                                                    bSuccess, ""));
        cParams.SetFillImage(pGFF->ReadFieldCResRef(&cBorder, "FILL",
                                                    bSuccess, ""));
        cParams.m_nFillMode = pGFF->ReadFieldINT(&cBorder, "FILLSTYLE",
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
    float fFillAlpha = fEdgeAlpha;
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
        switch (m_cParams.m_nFillMode)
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
            cData.m_bSplitHalves = m_cParams.m_b6VertexPoly != 0;
            m_pFillImage->Draw(cData);
            break;
        }
    }

    EXOWARNING(m_pCornerImage != NULL || m_pEdgeImage == NULL, "CGuiBorder::Draw - if edge image exists, corner image should also exist.");
    if (m_pCornerImage != NULL)
    {
        int nCornerWidth;
        int nCornerHeight;
        int nEdgeSize;
        int nEdgeWidth;
        int nEdgeHeight;
        int nLeftWidth;
        int nTopHeight;
        int bColumns;
        int nColumns;
        int bRows;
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
        if (nEdgeWidth < nEdgeSize)
        {
            nCornerWidth = m_cExtent.m_nWidth / 2;
            nLeftWidth = m_cExtent.m_nWidth - nCornerWidth;
            bColumns = FALSE;
            nColumns = 1;
        }
        else
        {
            bColumns = TRUE;
            nLeftWidth = nCornerWidth;
            nColumns = (int)((float)nEdgeWidth / nEdgeSize + 0.5f);
        }
        if (nEdgeHeight < nEdgeSize)
        {
            nRows = 1;
            nCornerHeight = m_cExtent.m_nHeight / 2;
            bRows = FALSE;
            nTopHeight = m_cExtent.m_nHeight - nCornerHeight;
        }
        else
        {
            bRows = TRUE;
            nRows = (int)((float)nEdgeHeight / nEdgeSize + 0.5f);
            nTopHeight = nCornerHeight;
        }

        int nEdgeX = m_cExtent.m_nLeft + nLeftWidth;
        int nBottom = m_cExtent.m_nHeight + m_cExtent.m_nTop - nCornerHeight;
        int nEdgeY = m_cExtent.m_nTop + nTopHeight;
        int nRight = m_cExtent.m_nWidth + m_cExtent.m_nLeft - nCornerWidth;

        AurGUIDrawData cData;
        cData.SetColor(m_cParams.m_vColor, fEdgeAlpha);
        cData.m_bSplitHalves = m_cParams.m_b6VertexPoly != 0;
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
    CAurGUIImage::FlushBuffer(CAurGUIImage::m_fBufferAlpha);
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
            fTilesX = (float)nWidth / nImageWidth;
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
            fTilesY = (float)nHeight / nImageHeight;
        }

        AurGUIDrawData cData;
        cData.SetExtent(nX, nY, nWidth, nHeight);
        cData.SetTiles(fTilesX, fTilesY);
        cData.SetTransforms(0, m_cParams.m_fRotation, m_bRotateCentered);
        cData.SetColor(vColor, fAlpha);
        cData.m_bSplitHalves = m_cParams.m_b6VertexPoly != 0;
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

    AurGUIDrawData cData;
    cData.SetTransforms(0, m_cParams.m_fRotation, m_bRotateCentered);
    cData.SetColor(vColor, fAlpha);
    cData.m_bSplitHalves = m_cParams.m_b6VertexPoly != 0;
    if (nImageWidth < nWidth)
    {
        cData.SetExtent(nX + (nWidth - nImageWidth) / 2,
                        nImageHeight < nHeight ? nY + (nHeight - nImageHeight) / 2 : nY,
                        nImageWidth,
                        nImageHeight < nHeight ? nImageHeight : nHeight);
    }
    else
    {
        cData.SetExtent(nX,
                        nImageHeight < nHeight ? nY + (nHeight - nImageHeight) / 2 : nY,
                        nWidth,
                        nImageHeight < nHeight ? nImageHeight : nHeight);
    }
    m_pFillImage->Draw(cData);
}
// PC 0x00527130
CGuiImageParams::CGuiImageParams(const CResRef& cImage, int bTiled,
                                 int nDrawStyle, float fRotation,
                                 int nAlignment, float fAlpha,
                                 const Vector& vColor)
{
    m_cImage = cImage;
    m_fRotation = fRotation;
    m_fAlpha = fAlpha;
    m_bPulsing = 0;
    m_bTiled = bTiled;
    m_nDrawStyle = nDrawStyle;
    m_nAlignment = nAlignment;
    m_vColor = vColor;
    m_pImage = NULL;
}
// PC 0x00528F90
CGuiImageParams& CGuiImageParams::operator=(const CGuiImageParams& cParams)
{
    m_cImage = cParams.m_cImage;
    m_bTiled = cParams.m_bTiled;
    m_nDrawStyle = cParams.m_nDrawStyle;
    float fRotation = cParams.m_fRotation;
    m_fRotation = fRotation;
    m_nAlignment = cParams.m_nAlignment;
    float fAlpha = cParams.m_fAlpha;
    m_fAlpha = fAlpha;
    m_bPulsing = cParams.m_bPulsing;
    m_vColor = cParams.m_vColor;
    SetImageObject(m_pImage);
    return *this;
}
// PC 0x005271C0
void CGuiImageParams::SetImage(const CResRef& cImage, int bForceReload)
{
    if (cImage != m_cImage || bForceReload != 0)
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

    if (pGFF->GetStructFromStruct(&cImage, &cStruct, (char*)sName.CStr()))
    {
        int bSuccess;
        m_cParams.SetImage(pGFF->ReadFieldCResRef(&cImage, "IMAGE", bSuccess,
                                                  ""));
        CGuiImageParams& cParams = m_cParams;
        cParams.SetDrawStyle(pGFF->ReadFieldINT(&cImage, "DRAWSTYLE",
                                                bSuccess, 0));
        cParams.m_nDrawStyle = pGFF->ReadFieldINT(&cImage, "FLIPSTYLE",
                                                  bSuccess, 0);
        cParams.m_fRotation = pGFF->ReadFieldFLOAT(&cImage, "ROTATE", bSuccess,
                                                   0.0f);
        cParams.SetAlignment(pGFF->ReadFieldINT(&cImage, "ALIGNMENT", bSuccess,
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
        if (m_cParams.m_bPulsing != 0)
        {
            fAlpha = m_fPulsingAlpha;
        }
        AurGUIDrawData cData;
        cData.SetExtent(m_cImageExtent.m_nLeft, m_cImageExtent.m_nTop,
                        m_cImageExtent.m_nWidth, m_cImageExtent.m_nHeight);
        cData.SetTransforms(m_cParams.m_nDrawStyle, m_cParams.m_fRotation, false);
        cData.SetColor(m_cParams.m_vColor, fAlpha);
        m_pImageObject->Draw(cData);
    }
}
