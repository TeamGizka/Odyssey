#ifndef __NWAREA_H__
#define __NWAREA_H__

#include "exoresman.h"
#include "math3d.h"

template <class T> class CExoArrayList;
class CGameObject;


#define AREA_DEFAULT_FOG_DISTANCE 10000.0f
#define AREA_DEFAULT_ALPHA_TEST 0.2f

#define AREA_INVALID_OBJECT_ID 0x7F000000

class CSWArea
{
public:


    enum AreaFlags
    {

        AREA_FLAG_INTERIOR = 1,
        AREA_FLAG_UNDERGROUND = 2,
        AREA_FLAG_HEAT_SHIMMER = 8
    };

    static const int MAX_INTER_TILE_SUCCESSORS;
    static const float TILE_SIZE;
    static const float MAX_TILE_EPSILON;
    static const float MIN_TILE_EPSILON;
    static const float EPSILON;
    static const float SPLINE_COSINE_LIMIT;

    enum WeatherType
    {
        WEATHER_CLEAR = 0,
        WEATHER_RAIN = 1,
        WEATHER_SNOW = 2,

        WEATHER_AUTOMATIC = 0xFF
    };



    enum WindType { WIND_NONE = 0, WIND_LIGHT = 1, WIND_HEAVY = 2 };

    CSWArea();
    virtual ~CSWArea();
    virtual BOOL GetIsIDInExcludeList(unsigned long oidObject,  // PC 0x0040A2D0 GOG 0x0040A2A0 Xbox 0x00244220
                                      CExoArrayList<CGameObject*>* pExcludeList)
    {
        return FALSE;
    }
    virtual BOOL SetFog(float fNear, float fFar, Vector vColor);
    virtual BOOL SetIsNight(BOOL bIsNight);
    virtual BOOL SetWind(unsigned char nWind);



    int AddStaticObject(unsigned long nId, const Vector& vOrientation,
                        const Vector& vPosition, int nVertices,
                        Vector* pVertices, int nTriangles, int* pTriangles);
    void GrowStaticObjectArray();
    void GrowStaticObjectVertices(int nAdditional);
    void GrowStaticObjectTriangles(int nAdditional);
    int InitializeStaticObjects();
    int IntersectLineSegments(float fX1, float fY1, float fX2, float fY2,
                              float fX3, float fY3, float fX4, float fY4,
                              float* pfX, float* pfY);
    void RemoveStaticObject(int nIndex);
    BOOL GetIsNight();
    int AddStaticBoundingBox(unsigned long nId, const Vector& vMin,
                             const Vector& vMax);
    int RemoveStaticBoundingBox(unsigned long nId);

    // PC 0x00692C90 GOG 0x00692A00 Xbox 0x00091880
    CResRef GetDefaultEnvMap() { return m_cDefaultEnvMap; }
    int GetWidth() { return m_nWidth; }
    int GetHeight() { return m_nHeight; }

    unsigned long m_nFlags;

    int m_nWidth;
    int m_nHeight;
    int m_nStaticObjects;
    int m_nStaticObjectsFilled;
    unsigned long* m_poidStaticObjectsObjectIds;



    int* m_pnStaticObjectsTriangleStart;
    int* m_pnStaticObjectsTriangleCount;
    int* m_pnStaticObjectsVertexStart;
    int* m_pnStaticObjectsVertexCount;
    int m_nStaticObjectTriangleArraySize;
    int m_nStaticObjectTriangles;
    int* m_pnStaticObjectTriangles;
    int m_nStaticObjectVertexArraySize;
    int m_nStaticObjectVertices;
    Vector* m_pvStaticObjectVertices;
    int m_nStaticBoundingBoxes;
    int m_nStaticBoundingBoxesFilled;
    Vector* m_pvStaticBoundingBoxes;
    unsigned long* m_poidStaticBBObjectIds;
    Vector m_vFogColor;
    float m_fFogNear;
    float m_fFogFar;
    unsigned long m_nMoonAmbientColor;
    unsigned long m_nMoonDiffuseColor;
    unsigned long m_nMoonFogColor;
    float m_fMoonFogNear;
    float m_fMoonFogFar;
    unsigned char m_bMoonFogOn;
    BOOL m_bMoonShadows;
    unsigned long m_nSunAmbientColor;
    unsigned long m_nSunDiffuseColor;
    unsigned long m_nSunFogColor;
    float m_fSunFogNear;
    float m_fSunFogFar;
    char m_bSunFogOn;
    BOOL m_bSunShadows;
    BOOL m_bDayNightCycle;
    BOOL m_bIsNight;


    unsigned char m_nChanceRain;
    unsigned char m_nChanceSnow;
    unsigned char m_nChanceLightning;
    unsigned char m_nWind;
    unsigned long m_nDynAmbientColor;
    BOOL m_bNoRest;
    unsigned char m_nShadowOpacity;
    int m_nCameraStyle;
    CResRef m_cDefaultEnvMap;

    unsigned long m_nGrassAmbient;
    unsigned long m_nGrassDiffuse;
    unsigned long m_nGrassEmissive;
    float m_fGrassDensity;
    float m_fGrassQuadSize;

    enum GrassProbability { GRASS_PROB_LL, GRASS_PROB_LR, GRASS_PROB_UL, GRASS_PROB_UR,
                            GRASS_PROB_COUNT };
    float m_fGrassProbability[GRASS_PROB_COUNT];
    CResRef m_cGrassTexName;
    float m_fAlphaTest;

public:

    int GetFlags()
    {
        return m_nFlags;
    }
    unsigned char GetShadowOpacity()
    {
        return m_nShadowOpacity;
    }
    void SetMoonFogColor(unsigned long nMoonFogColor)
    {
        m_nMoonFogColor = nMoonFogColor;
    }
    void SetSunFogColor(unsigned long nSunFogColor)
    {
        m_nSunFogColor = nSunFogColor;
    }
    unsigned long GetMoonFogColor()
    {
        return m_nMoonFogColor;
    }
    unsigned long GetSunFogColor()
    {
        return m_nSunFogColor;
    }
};

#endif
