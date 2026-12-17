#ifndef AURRENDERDX_H
#define AURRENDERDX_H

#include "../Math3D/math3d.h"
#include "aurlist.h"

namespace Aurora
{
enum AuroraPrimitiveTypes
{
    PRIMITIVE_POINTS = 0,
    PRIMITIVE_LINES = 1,
    PRIMITIVE_LINE_STRIP = 2,
    PRIMITIVE_TRIANGLES = 3,
    PRIMITIVE_TRIANGLE_STRIP = 4,
    PRIMITIVE_TRIANGLE_FAN = 5,
    PRIMITIVE_QUADS = 6,
    PRIMITIVE_QUAD_STRIP = 7,
    PRIMITIVE_POLYGON = 8,
    PRIMITIVE_LINE_LOOP = 9
};
}

class D3DRender
{
public:
    static void InitExtensions();
    static void GetStencilBits(int* pnBits);
    static void DrawFromVerts(int nMode, List<Vector>& lstVertices);
    static void SetColorv(const float* pfColor);
    static void SetBlendFunc(int nSource, int nDestination);

    static void EnableSpeedBlur();
    static void SetSaturationParams(const Vector& vColor, float fSaturation);
    static void GetSaturationParams(Vector* pColor, float* pfSaturation);
    static void SetSaturationParams(const Vector& vColor, float fSaturation,
                                    const Vector& vSecondColor, float fSecondSaturation);
    static void SetDepthOfField(float fNear, float fFar);
    static void SetDepthOfFieldFuzzyness(int nFuzzyness);
    static void SetPixelFlareThreshhold(float fRed, float fGreen, float fBlue, float fAlpha);
    static void GetPixelFlareThreshhold(float* pfRed, float* pfGreen, float* pfBlue, float* pfAlpha);
    static void SetGamma(float fGamma);
    static float GetGamma();

    static bool m_bSpeedBlurEnabled;
    static bool m_bSaturationEnabled;
    static bool m_bScanNoiseEnabled;
    static bool m_bDepthOfFieldEnabled;
};

#endif
