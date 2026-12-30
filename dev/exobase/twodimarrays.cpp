#include "exobase.h"
#include "twodimarrays.h"
#include <new>
extern BOOL gUsingDVD;
// PC 0x0065E050
CTwoDimArrays::CTwoDimArrays()
{
    m_p2DAs = NULL;
    m_bUseExcel = !gUsingDVD;
}

// PC 0x0065E070
CTwoDimArrays::~CTwoDimArrays()
{
    int nCount = m_lTables.num;
    for (int i = 0; i < nCount; i++)
    {
        delete m_lTables[i];
        m_lTables[i] = NULL;
    }
    m_lTables.SetSize(0);
    delete m_p2DAs;
    m_p2DAs = NULL;
}

// PC 0x0065E150
BOOL CTwoDimArrays::Load2DArrays()
{
    BOOL bResult = FALSE;
    m_p2DAs = new C2DA("2DAs", FALSE);
    if (m_p2DAs != NULL)
    {
        bResult = m_p2DAs->Load2DArray();
    }
    if (bResult)
    {
        int nRows = m_p2DAs->GetNumRows();
        for (int i = 0; i < nRows; i++)
        {
            BOOL bLoaded = FALSE;
            BOOL bLoadFile = TRUE;
            CExoString sName;
            C2DA* p2DA = new C2DA();
            if (p2DA != NULL)
            {
                int nUseExcel = 0;
                m_p2DAs->GetINTEntry(i, "UseExcel", &nUseExcel);
                if (GetUseExcel() && nUseExcel > 0)
                {
                    CExoString sWorkbook;
                    CExoString sWorksheet;
                    m_p2DAs->GetCExoStringEntry(i, "Workbook", &sWorkbook);
                    m_p2DAs->GetCExoStringEntry(i, "Worksheet", &sWorksheet);
                    bLoaded = p2DA->Load2DArray(sWorkbook, sWorksheet);
                    sName = sWorkbook;
                    bLoadFile = !bLoaded;
                }
                if (bLoadFile)
                {
                    CExoString sFile;
                    m_p2DAs->GetCExoStringEntry(i, "File", &sFile);
                    if (!sFile.IsEmpty())
                    {
                        p2DA->SetResRef(sFile, FALSE);
                        bLoaded = p2DA->Load2DArray();
                        sName = sFile;
                    }
                    else
                    {
                        bLoaded = FALSE;
                    }
                }
                if (!bLoaded)
                {
                    delete p2DA;
                    p2DA = NULL;
                }
            }
            if (p2DA != NULL)
            {
                m_lTables.Add(p2DA);
            }
            else
            {
                m_lTables.Add(NULL);
            }
            bResult &= bLoaded;
        }
    }
    return bResult;
}

// PC 0x0065E530
BOOL CTwoDimArrays::Unload2DArrays()
{
    int nCount = m_lTables.num;
    for (int i = 0; i < nCount; i++)
    {
        C2DA* p2DA = m_lTables[i];
        if (p2DA != NULL)
        {
            p2DA->Unload2DArray();
            delete p2DA;
        }
    }
    m_lTables.num = 0;
    m_lTables.SetSize(0);
    m_p2DAs->Unload2DArray();
    delete m_p2DAs;
    m_p2DAs = NULL;
    return TRUE;
}

// PC 0x0065E030
C2DA* CTwoDimArrays::Get2DA(int nIndex)
{
    C2DA* p2DA = NULL;
    if (nIndex >= 0 && nIndex < m_lTables.num)
    {
        p2DA = m_lTables[nIndex];
    }
    return p2DA;
}
