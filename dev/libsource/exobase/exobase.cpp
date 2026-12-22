#include "exobase.h"
#include "swgui.h"
// PC 0x00631E30 GOG 0x00631D20 Xbox 0x00149410
CExoBase::CExoBase()
{
    m_pExoDebug = new CExoDebug;
    m_pExoTimers = new CExoTimers;
    m_pExoAliasList = new CExoAliasList;
    m_pExoIni = new CExoIni;
    m_pExoRand = new CExoRand;
    m_pInternal = new CExoBaseInternal;
    EXOXBOXASSERT(m_pInternal);
}

#ifdef _XBOX
int CExoBase::GetDirectoryList(CExoArrayList<CExoString>* pList,  // Xbox 0x001494D0
                               const CExoString& sPath,
                               unsigned short nResType, BOOL bDirectories, int nSortMode)
{
    return m_pInternal->GetDirectoryList(pList, sPath, nResType, bDirectories, nSortMode);
}
#else
void CExoBase::GetDirectoryList(CExoArrayList<CExoString>* pList,  // PC 0x00631F70 GOG 0x00631E60
                                const CExoString& sPath,
                                unsigned short nResType, BOOL bDirectories, int nSortMode)
{
    m_pInternal->GetDirectoryList(pList, sPath, nResType, bDirectories, nSortMode);
}
#endif
// PC 0x00631F80 GOG 0x00631E70
int CExoBase::GetDirectorySize(const CExoString& sPath)
{
    return m_pInternal->GetDirectorySize(sPath);
}

// Dead code: not in the PC executable
int CExoBase::GetAugmentedDirectoryList(CExoArrayList<CFileInfo>* pList,
                                        const CExoString& sDir,
                                        unsigned short nResType, BOOL bSorted)
{
    return m_pInternal->GetAugmentedDirectoryList(pList, sDir, nResType,
                                                  bSorted);
}
// PC 0x00631F90 GOG 0x00631E80 Xbox 0x001494E0
const CExoString& CExoBase::GetResourceExtension(unsigned short resourceType)
{
    return m_pInternal->GetResourceExtension(resourceType);
}
// PC 0x00631FA0 GOG 0x00631E90 Xbox 0x001494F0
unsigned short CExoBase::GetResTypeFromExtension(const CExoString& extension)
{
    return m_pInternal->GetResTypeFromExtension(extension);
}
// PC 0x00631FB0 GOG 0x00631EA0 Xbox 0x00149500
void CExoBase::LoadAliases(const CExoString& sFile)
{
    m_pInternal->LoadAliases(sFile);
}

// Dead code: not in the PC executable
void CExoBase::ShutDown()
{
    m_pInternal->ShutDown();
}

#ifndef _XBOX
// Dead code: not in the PC executable
void CExoBase::SpawnExternalApplication(const CExoString& sApplication,
                                        const CExoString& sCommandLine,
                                        BOOL bQuit)
{
    m_pInternal->SpawnExternalApplication(sApplication, sCommandLine, bQuit);
}
#endif
// PC 0x00631FC0 GOG 0x00631EB0 Xbox 0x00149510
int CExoBase::WcsToMbs(char* sDest, const wchar_t* sSource,
                       unsigned long nLength)
{
    return m_pInternal->WcsToMbs(sDest, sSource, nLength);
}

#ifndef _XBOX
// Dead code: not in the PC executable
BOOL CExoBase::CheckForCD()
{
    return m_pInternal->CheckForCD();
}
#endif
// PC 0x00631FD0 GOG 0x00631EC0 Xbox 0x00149520
CExoBase::~CExoBase()
{
    if (m_pInternal != NULL)
    {
        delete m_pInternal;
        m_pInternal = NULL;
    }
    if (m_pExoIni != NULL)
    {
        delete m_pExoIni;
        m_pExoIni = NULL;
    }
    if (m_pExoAliasList != NULL)
    {
        delete m_pExoAliasList;
        m_pExoAliasList = NULL;
    }
    if (m_pExoTimers != NULL)
    {
        delete m_pExoTimers;
        m_pExoTimers = NULL;
    }
    if (m_pExoDebug != NULL)
    {
        delete m_pExoDebug;
        m_pExoDebug = NULL;
    }
    if (m_pExoRand != NULL)
    {
        delete m_pExoRand;
        m_pExoRand = NULL;
    }
}
