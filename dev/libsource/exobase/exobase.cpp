#include "exobase.h"
#include "swgui.h"
// PC 0x005E6500  Xbox 0x00134750
CExoBase::CExoBase()
{
    m_pcExoDebug = new CExoDebug;
    m_pcExoTimers = new CExoTimers;
    m_pcExoAliasList = new CExoAliasList;
    m_pcExoIni = new CExoIni;
    m_pExoRand = new CExoRand;
    m_pcExoBaseInternal = new CExoBaseInternal;
    EXOXBOXASSERT(m_pcExoBaseInternal);
}

#ifdef _XBOX
BOOL CExoBase::GetDirectoryList(CExoArrayList<CExoString>* pList,  // Xbox 0x00134890
                                const CExoString& sPath,
                                unsigned short nResType, BOOL bDirectories, int nSortMode)
{
    return m_pcExoBaseInternal->GetDirectoryList(pList, sPath, nResType, bDirectories, nSortMode);
}
#else
void CExoBase::GetDirectoryList(CExoArrayList<CExoString>* pList,  // PC 0x005E6640
                                const CExoString& sPath,
                                unsigned short nResType, BOOL bDirectories, int nSortMode)
{
    m_pcExoBaseInternal->GetDirectoryList(pList, sPath, nResType, bDirectories, nSortMode);
}
#endif
// PC 0x005E6650
int CExoBase::GetDirectorySize(const CExoString& sPath)
{
    return m_pcExoBaseInternal->GetDirectorySize(sPath);
}
// Dead code: not in the PC executable
int CExoBase::GetAugmentedDirectoryList(CExoArrayList<CFileInfo>* pList,
                                        const CExoString& sDir,
                                        RESTYPE nResType, BOOL bSorted)
{
    return m_pcExoBaseInternal->GetAugmentedDirectoryList(pList, sDir, nResType,
                                                          bSorted);
}
// PC 0x005E6660  Xbox 0x001348A0
const CExoString& CExoBase::GetResourceExtension(RESTYPE resourceType)
{
    return m_pcExoBaseInternal->GetResourceExtension(resourceType);
}
// PC 0x005E6670  Xbox 0x001348B0
unsigned short CExoBase::GetResTypeFromExtension(const CExoString& extension)
{
    return m_pcExoBaseInternal->GetResTypeFromExtension(extension);
}
// PC 0x005E6680  Xbox 0x001348C0
void CExoBase::LoadAliases(const CExoString& sFile)
{
    m_pcExoBaseInternal->LoadAliases(sFile);
}
// Dead code: not in the PC executable
void CExoBase::ShutDown()
{
    m_pcExoBaseInternal->ShutDown();
}

#ifndef _XBOX
// Dead code: not in the PC executable
void CExoBase::SpawnExternalApplication(const CExoString& sApplication,
                                        const CExoString& sCommandLine,
                                        BOOL bQuit)
{
    m_pcExoBaseInternal->SpawnExternalApplication(sApplication, sCommandLine, bQuit);
}
#endif
// PC 0x005E6690  Xbox 0x001348D0
int CExoBase::WcsToMbs(char* sDest, const wchar_t* sSource,
                       unsigned long nLength)
{
    return m_pcExoBaseInternal->WcsToMbs(sDest, sSource, nLength);
}
#ifndef _XBOX
// Dead code: not in the PC executable
BOOL CExoBase::CheckForCD()
{
    return m_pcExoBaseInternal->CheckForCD();
}
#endif
// PC 0x005E66A0  Xbox 0x001348E0
CExoBase::~CExoBase()
{
    if (m_pcExoBaseInternal != NULL)
    {
        delete m_pcExoBaseInternal;
        m_pcExoBaseInternal = NULL;
    }
    if (m_pcExoIni != NULL)
    {
        delete m_pcExoIni;
        m_pcExoIni = NULL;
    }
    if (m_pcExoAliasList != NULL)
    {
        delete m_pcExoAliasList;
        m_pcExoAliasList = NULL;
    }
    if (m_pcExoTimers != NULL)
    {
        delete m_pcExoTimers;
        m_pcExoTimers = NULL;
    }
    if (m_pcExoDebug != NULL)
    {
        delete m_pcExoDebug;
        m_pcExoDebug = NULL;
    }
    if (m_pExoRand != NULL)
    {
        delete m_pExoRand;
        m_pExoRand = NULL;
    }
}
