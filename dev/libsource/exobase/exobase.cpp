#include "exobase.h"
#include "swgui.h"
// PC 0x00631E30 GOG 0x00631D20 Xbox 0x00149410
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
int CExoBase::GetDirectoryList(CExoArrayList<CExoString>* pList,  // Xbox 0x001494D0
                               const CExoString& sPath,
                               unsigned short nResType, BOOL bDirectories, int nSortMode)
{
    return m_pcExoBaseInternal->GetDirectoryList(pList, sPath, nResType, bDirectories, nSortMode);
}
#else
void CExoBase::GetDirectoryList(CExoArrayList<CExoString>* pList,  // PC 0x00631F70 GOG 0x00631E60
                                const CExoString& sPath,
                                unsigned short nResType, BOOL bDirectories, int nSortMode)
{
    m_pcExoBaseInternal->GetDirectoryList(pList, sPath, nResType, bDirectories, nSortMode);
}
#endif
// PC 0x00631F80 GOG 0x00631E70
int CExoBase::GetDirectorySize(const CExoString& sPath)
{
    return m_pcExoBaseInternal->GetDirectorySize(sPath);
}

// Dead code: not in the PC executable
int CExoBase::GetAugmentedDirectoryList(CExoArrayList<CFileInfo>* pList,
                                        const CExoString& sDir,
                                        unsigned short nResType, BOOL bSorted)
{
    return m_pcExoBaseInternal->GetAugmentedDirectoryList(pList, sDir, nResType,
                                                          bSorted);
}
// PC 0x00631F90 GOG 0x00631E80 Xbox 0x001494E0
const CExoString& CExoBase::GetResourceExtension(unsigned short resourceType)
{
    return m_pcExoBaseInternal->GetResourceExtension(resourceType);
}
// PC 0x00631FA0 GOG 0x00631E90 Xbox 0x001494F0
unsigned short CExoBase::GetResTypeFromExtension(const CExoString& extension)
{
    return m_pcExoBaseInternal->GetResTypeFromExtension(extension);
}
// PC 0x00631FB0 GOG 0x00631EA0 Xbox 0x00149500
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
// PC 0x00631FC0 GOG 0x00631EB0 Xbox 0x00149510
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
// PC 0x00631FD0 GOG 0x00631EC0 Xbox 0x00149520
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
