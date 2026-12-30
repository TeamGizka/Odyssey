#ifndef AURMATERIAL_H
#define AURMATERIAL_H

#include <stdio.h>
#include "../Math3D/math3d.h"
#include "aurlist.h"

class CAurTexture;

class CNodeMaterial;
class CBaseMaterial;

#define OUTPUT_NEW_MATERIALS -1
#define OUTPUT_ALL_MATERIALS -2
#define OUTPUT_CUSTOM_MATERIALS -3
#define AUR_MATERIAL_ID_NONE 0xFFFFFFFF
#define RENDER_FLAT                          1
#define RENDER_ENVIRONMENTMAPPED             7
#define RENDER_LIGHTMAPPED                   8
#define RENDER_OVERLAY_LIGHTMAPPED           9
#define RENDER_IRRADIANCE_SPHEREMAPPED       10
#define RENDER_IRRADIANCE_SPHEREMAPPED_LIGHT 11
#define RENDER_GLAZE                         12
#define RENDER_GLAZE_LIGHTMAPPED             13
#define RENDER_FABRIC                        14
#define RENDER_FABRIC_LIGHTMAPPED            15
#define RENDER_FRESNEL_LIGHTMAPPED           16
#define RENDER_FLAT_RIMLIGHT                 17
#define RENDER_FLAT_RIMLIGHT_TINT_MASK       18
#define RENDER_BUMPED_IRRADIANCE             19

class CAurMaterialLibrary
{
public:
    CAurMaterialLibrary();
    ~CAurMaterialLibrary() { MaterialLibraryInstance = 0; }
    static CAurMaterialLibrary* CreateCAurMaterialLibrary();
    static CAurMaterialLibrary* MaterialLibraryInstance;
    CNodeMaterial* LoadLocalASCIIMaterial(char* sName);
    CBaseMaterial* LoadLocalMaterial(char* sName);
    CNodeMaterial* AddNewMaterialToBinarize(CNodeMaterial* pMaterial);
    CNodeMaterial* GetLocalMaterial(unsigned int nID);
    List<CNodeMaterial*>* GetLocalMaterialList();
    void Delete(CNodeMaterial* pMaterial);
    int FindMaterial(CNodeMaterial* pMaterial, bool& bFound);
    int FindMaterialByID(CNodeMaterial* pMaterial, bool& bFound, bool& bInMaterials);
    CNodeMaterial* Exists(CNodeMaterial* pMaterial);
    void AddASCIIList();
    void ClearTempASCIIMaterials();
    void RemoveASCIIList();
    void AddSorted(CNodeMaterial* pMaterial);
    void AddSortedByID(CNodeMaterial* pMaterial);
    CNodeMaterial* Add(CNodeMaterial* pMaterial);
    CNodeMaterial* AddByID(CNodeMaterial* pMaterial, unsigned int nID);
    void AddTempASCIIMaterial(CNodeMaterial* pMaterial);
    void Clear();
    bool GetHighestUsedMaterialID(unsigned int& nID);
    void InternalParseField(char* sField);
    void LoadGlobalRepository(const char* sFileName);
    void OutputBinaryMaterials(const char* sDirectory, int nMaterial);
    void OutputGlobalRepositoryFile(const char* sFileName);
    void ResortCustomList();
    bool TextDump(const char* sFileName, int nList);

    bool m_bBinarize;
    int (*m_pfnCompare)(const void*, const void*);
    List<CNodeMaterial*> m_lstMaterials;
    List<CNodeMaterial*> m_lstMaterialsByID;
    List<CNodeMaterial*> m_lstCustomMaterials;
    List<CNodeMaterial*> m_lstBinarizeMaterials;
    List<List<CNodeMaterial*>*> m_lstASCIILists;
    bool m_bLoadingGlobalRepository;
    int m_nBinarizedMaterials;
};

int DefaultCompareNodeMaterial(const CNodeMaterial* pFirst, const CNodeMaterial* pSecond);

extern CAurMaterialLibrary* g_pMaterialLibrary;

CAurMaterialLibrary* NewCAurMaterialLibrary();

enum
{
    MATERIAL_BLENDING_NORMAL = 0,
    MATERIAL_BLENDING_ADDITIVE = 1,
    MATERIAL_BLENDING_PUNCHTHROUGH = 2
};

class CBaseMaterial
{
public:
    CBaseMaterial();
    ~CBaseMaterial();

    void ClearTextures();
    void SetGUIBlendingMode();
    void UnSetGUIBlendingMode();
    void Write(char* sBuffer);
    void Write(FILE* pFile);
    void SetDownSampling(int nMax, int nTexture);
    void InitializeTextures(const char* sTexture0, const char* sTexture1,
                            const char* sTexture2, const char* sTexture3);
    void Copy(CBaseMaterial* pOther);
    int GetTextureTID();
    void ReplaceTexture0(char* sName);
    void SetTexture(int nTexture, const char* sName);
    void SetBumpMap(char* sName);
    void SetEnvMap(char* sName);
    int BindTexture0();
    void SetBlendingMode();
    void UnSetBlendingMode();
    bool HasBumpMap();
    bool HasEnvMap();

    void SetCubeMultiplier(float fMultiplier);
    void SetFalloff(float fFalloff);
    void SetBumpCoordMultiplier(float fMultiplier);

    void ParseField(char* sField);
    int BindBumpMap();
    int BindEnvMap();
    int BindTexture1();
    int BindTexture2();
    int BindTexture3();
    void PurgeBadTexture(CAurTexture** ppTexture);
    void SetAmbient(Vector vAmbient);
    void SetDiffuse(Vector vDiffuse);
    void SetDoublesided(int bDoublesided);
    bool SetOpacity1(int nOpacity1);
    bool SetOpacity2(int nOpacity2);
    bool SetRenderPathID(int nRenderPathID);

    int m_nRenderPathID;
    int m_nOpacity1;
    int m_nOpacity2;
    float m_fCubeMultiplier;
    float m_fBumpCoordMultiplier;
    float m_fTerrainCoordMultiplier;
    float m_fFalloff;
    float m_fWaterAlpha;
    bool m_bBumpMapIsSpecular;
    bool m_bDoublesided;
    Vector m_vDecalMultiplier;
    Vector m_vAmbient;
    CAurTexture* m_pTexture0;
    CAurTexture* m_pTexture1;
    CAurTexture* m_pTexture2;
    CAurTexture* m_pTexture3;
    CAurTexture* m_pBumpMap;
    CAurTexture* m_pEnvMap;
    int m_nSourceBlend;
    int m_nDestBlend;
    int m_nRefCount;
};


class CNodeMaterial : public CBaseMaterial
{
public:
    CNodeMaterial();
    ~CNodeMaterial() {}
    void ParseField(char* sField);
    void Write(char* sBuffer);
    void Write(FILE* pFile);
    void ExportToBinary(FILE* pFile);
    void InitializeTextures();

    char m_asTextures[6][32];
    unsigned int m_nMaterialID;
};

#endif
