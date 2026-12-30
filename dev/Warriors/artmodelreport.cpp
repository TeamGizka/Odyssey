//
//
//
//
//
//
//
//
//
//
//
//

#include <stdio.h>
#include "../Aurora/aurora.h"
#include "../Aurora/aurlist.h"
#include "../Aurora/aurparse.h"
#include "../Aurora/aurtexman.h"

#define ART_REPORT_NAME_LENGTH  64
#define ART_REPORT_LINE         "%63s %63s %f %f %f"

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

//
BOOL IsArtModelLine(char* sLine)
{
    char sModel[ART_REPORT_NAME_LENGTH];
    char sTexture[ART_REPORT_NAME_LENGTH];
    float fX;
    float fY;
    float fZ;
    return sscanf(sLine, ART_REPORT_LINE, sModel, sTexture, &fX, &fY, &fZ) == 5;
}

//
void AddArtModelName(List<char>& lReport, const char* sName)
{
    while (*sName != '\0')
    {
        lReport.Add(*sName);
        sName++;
    }
    for (const char* sEnd = "\n"; *sEnd != '\0'; sEnd++)
    {
        lReport.Add(*sEnd);
    }
}

//
int CheckArtModelLine(List<char>& lReport, char* sLine)
{
    char sModel[ART_REPORT_NAME_LENGTH];
    char sTexture[ART_REPORT_NAME_LENGTH];
    int nMissing = 0;
    float fX;
    float fY;
    float fZ;
    sscanf(skipspace(sLine), ART_REPORT_LINE, sModel, sTexture, &fX, &fY, &fZ);
    CAurObject* pObject = NewCAurObject(sModel, sModel, NULL, NULL, NULL);
    CAurTexture* pTexture = AurTextureGet(sTexture);
    AddArtModelName(lReport, pObject ? sModel : "NULL");
    AddArtModelName(lReport, pTexture ? sTexture : "NULL");
    if (!pObject)
    {
        nMissing++;
    }
    else
    {
        pObject->SetPosition(Vector(fX, fY, fZ));
    }
    if (!pTexture)
    {
        nMissing++;
    }
    delete pObject;
    return nMissing;
}

//
void WriteArtModelSummary(const char* sFileName, int nLines, int nMissing)
{
    FILE* pFile = fopen(sFileName, "wt");
    if (pFile != NULL)
    {
        fprintf(pFile, "%d lines, %d missing\n", nLines, nMissing);
        fclose(pFile);
    }
}

//
void WriteArtModelReport(char** psLines, int nLines, const char* sFileName, const char* sSummaryName)
{
    List<char> lReport;
    int nMissing = 0;
    for (int i = 0; i < nLines; i++)
    {
        if (IsArtModelLine(psLines[i]))
        {
            nMissing += CheckArtModelLine(lReport, psLines[i]);
        }
    }
    FILE* pFile = fopen(sFileName, "wt");
    if (pFile != NULL)
    {
        fwrite(lReport.m_pList, 1, lReport.m_nCount, pFile);
        fclose(pFile);
    }
    WriteArtModelSummary(sSummaryName, nLines, nMissing);
}
