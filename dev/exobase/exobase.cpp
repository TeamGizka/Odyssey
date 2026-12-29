#include "exobase.h"
#include "exoresman.h"
#include "xbox_port/iniparser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class RenderSystem
{
public:
    static void Log(const char* szFormat, ...);
};

// Entries of the resource extension table; the last is the empty extension of an unknown type.
#define EXOBASE_RESOURCE_TYPE_COUNT 101

unsigned int CExoHash::m_nCRC32[256];

class CFileInfo
{
public:
    CExoString m_sName;
    unsigned short m_nYear;
    unsigned short m_nMonth;
    unsigned short m_nDay;
    unsigned short m_nHour;
    unsigned short m_nMinute;
    unsigned short m_nSecond;
};

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0065DB00
CExoBase::CExoBase(CTlkTable* pTlkTable)
{
    m_cExoRand.SetSeed(GetTickCount());
    m_pExoDebug = new CExoDebug;
    m_pExoTimers = new CExoTimers;
    m_pExoAliasList = new CExoAliasList;
    m_pTlkTable = pTlkTable;
    m_pExoIni = new CExoIni();
    m_pReserved = NULL;
    CreateResourceExtensionTable();
}

// PC 0x0065C870
void CExoBase::CreateResourceExtensionTable()
{
    m_nResTypes = EXOBASE_RESOURCE_TYPE_COUNT;
    m_pResourceTypes = new unsigned short[m_nResTypes];
    m_psResTypeNames = new CExoString[m_nResTypes];

    int nIndex = 0;
    m_pResourceTypes[nIndex] = RESTYPE_RES;
    m_psResTypeNames[nIndex++] = "res";
    m_pResourceTypes[nIndex] = RESTYPE_BMP;
    m_psResTypeNames[nIndex++] = "bmp";
    m_pResourceTypes[nIndex] = RESTYPE_MVE;
    m_psResTypeNames[nIndex++] = "mve";
    m_pResourceTypes[nIndex] = RESTYPE_TGA;
    m_psResTypeNames[nIndex++] = "tga";
    m_pResourceTypes[nIndex] = RESTYPE_WAV;
    m_psResTypeNames[nIndex++] = "wav";
    m_pResourceTypes[nIndex] = RESTYPE_WFX;
    m_psResTypeNames[nIndex++] = "wfx";
    m_pResourceTypes[nIndex] = RESTYPE_INI;
    m_psResTypeNames[nIndex++] = "ini";
    m_pResourceTypes[nIndex] = RESTYPE_MP3;
    m_psResTypeNames[nIndex++] = "mp3";
    m_pResourceTypes[nIndex] = RESTYPE_MPG;
    m_psResTypeNames[nIndex++] = "mpg";
    m_pResourceTypes[nIndex] = RESTYPE_TXT;
    m_psResTypeNames[nIndex++] = "txt";
    m_pResourceTypes[nIndex] = RESTYPE_PVD;
    m_psResTypeNames[nIndex++] = "pvd";
    m_pResourceTypes[nIndex] = RESTYPE_KEY;
    m_psResTypeNames[nIndex++] = "key";
    m_pResourceTypes[nIndex] = RESTYPE_BIF;
    m_psResTypeNames[nIndex++] = "bif";
    m_pResourceTypes[nIndex] = RESTYPE_ERF;
    m_psResTypeNames[nIndex++] = "erf";
    m_pResourceTypes[nIndex] = RESTYPE_IDS;
    m_psResTypeNames[nIndex++] = "ids";
    m_pResourceTypes[nIndex] = RESTYPE_PLH;
    m_psResTypeNames[nIndex++] = "plh";
    m_pResourceTypes[nIndex] = RESTYPE_TEX;
    m_psResTypeNames[nIndex++] = "tex";
    m_pResourceTypes[nIndex] = RESTYPE_MDL;
    m_psResTypeNames[nIndex++] = "mdl";
    m_pResourceTypes[nIndex] = RESTYPE_THG;
    m_psResTypeNames[nIndex++] = "thg";
    m_pResourceTypes[nIndex] = RESTYPE_FNT;
    m_psResTypeNames[nIndex++] = "fnt";
    m_pResourceTypes[nIndex] = RESTYPE_LUA;
    m_psResTypeNames[nIndex++] = "lua";
    m_pResourceTypes[nIndex] = RESTYPE_SLT;
    m_psResTypeNames[nIndex++] = "slt";
    m_pResourceTypes[nIndex] = RESTYPE_NSS;
    m_psResTypeNames[nIndex++] = "nss";
    m_pResourceTypes[nIndex] = RESTYPE_NCS;
    m_psResTypeNames[nIndex++] = "ncs";
    m_pResourceTypes[nIndex] = RESTYPE_MOD;
    m_psResTypeNames[nIndex++] = "mod";
    m_pResourceTypes[nIndex] = RESTYPE_ARE;
    m_psResTypeNames[nIndex++] = "are";
    m_pResourceTypes[nIndex] = RESTYPE_SET;
    m_psResTypeNames[nIndex++] = "set";
    m_pResourceTypes[nIndex] = RESTYPE_IFO;
    m_psResTypeNames[nIndex++] = "ifo";
    m_pResourceTypes[nIndex] = RESTYPE_WOK;
    m_psResTypeNames[nIndex++] = "wok";
    m_pResourceTypes[nIndex] = RESTYPE_2DA;
    m_psResTypeNames[nIndex++] = "2da";
    m_pResourceTypes[nIndex] = RESTYPE_TLK;
    m_psResTypeNames[nIndex++] = "tlk";
    m_pResourceTypes[nIndex] = RESTYPE_TXI;
    m_psResTypeNames[nIndex++] = "txi";
    m_pResourceTypes[nIndex] = RESTYPE_GIT;
    m_psResTypeNames[nIndex++] = "git";
    m_pResourceTypes[nIndex] = RESTYPE_ITM;
    m_psResTypeNames[nIndex++] = "itm";
    m_pResourceTypes[nIndex] = RESTYPE_CRE;
    m_psResTypeNames[nIndex++] = "cre";
    m_pResourceTypes[nIndex] = RESTYPE_DLG;
    m_psResTypeNames[nIndex++] = "dlg";
    m_pResourceTypes[nIndex] = RESTYPE_PAL;
    m_psResTypeNames[nIndex++] = "pal";
    m_pResourceTypes[nIndex] = RESTYPE_TRG;
    m_psResTypeNames[nIndex++] = "trg";
    m_pResourceTypes[nIndex] = RESTYPE_DDS;
    m_psResTypeNames[nIndex++] = "dds";
    m_pResourceTypes[nIndex] = RESTYPE_SND;
    m_psResTypeNames[nIndex++] = "snd";
    m_pResourceTypes[nIndex] = RESTYPE_LTR;
    m_psResTypeNames[nIndex++] = "ltr";
    m_pResourceTypes[nIndex] = RESTYPE_GFF;
    m_psResTypeNames[nIndex++] = "gff";
    m_pResourceTypes[nIndex] = RESTYPE_FAC;
    m_psResTypeNames[nIndex++] = "fac";
    m_pResourceTypes[nIndex] = RESTYPE_ENC;
    m_psResTypeNames[nIndex++] = "enc";
    m_pResourceTypes[nIndex] = RESTYPE_CON;
    m_psResTypeNames[nIndex++] = "con";
    m_pResourceTypes[nIndex] = RESTYPE_DOR;
    m_psResTypeNames[nIndex++] = "dor";
    m_pResourceTypes[nIndex] = RESTYPE_PLA;
    m_psResTypeNames[nIndex++] = "pla";
    m_pResourceTypes[nIndex] = RESTYPE_DFT;
    m_psResTypeNames[nIndex++] = "dft";
    m_pResourceTypes[nIndex] = RESTYPE_GIC;
    m_psResTypeNames[nIndex++] = "gic";
    m_pResourceTypes[nIndex] = RESTYPE_GUI;
    m_psResTypeNames[nIndex++] = "gui";
    m_pResourceTypes[nIndex] = RESTYPE_CSS;
    m_psResTypeNames[nIndex++] = "css";
    m_pResourceTypes[nIndex] = RESTYPE_CCS;
    m_psResTypeNames[nIndex++] = "ccs";
    m_pResourceTypes[nIndex] = RESTYPE_MER;
    m_psResTypeNames[nIndex++] = "mer";
    m_pResourceTypes[nIndex] = RESTYPE_DWK;
    m_psResTypeNames[nIndex++] = "dwk";
    m_pResourceTypes[nIndex] = RESTYPE_PWK;
    m_psResTypeNames[nIndex++] = "pwk";
    m_pResourceTypes[nIndex] = RESTYPE_GEN;
    m_psResTypeNames[nIndex++] = "gen";
    m_pResourceTypes[nIndex] = RESTYPE_JRL;
    m_psResTypeNames[nIndex++] = "jrl";
    m_pResourceTypes[nIndex] = RESTYPE_SAV;
    m_psResTypeNames[nIndex++] = "sav";
    m_pResourceTypes[nIndex] = RESTYPE_WAY;
    m_psResTypeNames[nIndex++] = "way";
    m_pResourceTypes[nIndex] = RESTYPE_4PC;
    m_psResTypeNames[nIndex++] = "4pc";
    m_pResourceTypes[nIndex] = RESTYPE_SSF;
    m_psResTypeNames[nIndex++] = "ssf";
    m_pResourceTypes[nIndex] = RESTYPE_HAK;
    m_psResTypeNames[nIndex++] = "hak";
    m_pResourceTypes[nIndex] = RESTYPE_NWM;
    m_psResTypeNames[nIndex++] = "nwm";
    m_pResourceTypes[nIndex] = RESTYPE_BIK;
    m_psResTypeNames[nIndex++] = "bik";
    m_pResourceTypes[nIndex] = RESTYPE_MINIGAME;
    m_psResTypeNames[nIndex++] = "min";
    m_pResourceTypes[nIndex] = RESTYPE_NDB;
    m_psResTypeNames[nIndex++] = "ndb";
    m_pResourceTypes[nIndex] = RESTYPE_XWB;
    m_psResTypeNames[nIndex++] = "xwb";
    m_pResourceTypes[nIndex] = RESTYPE_XSB;
    m_psResTypeNames[nIndex++] = "xsb";
    m_pResourceTypes[nIndex] = RESTYPE_BIN;
    m_psResTypeNames[nIndex++] = "bin";
    m_pResourceTypes[nIndex] = RESTYPE_LYT;
    m_psResTypeNames[nIndex++] = "lyt";
    m_pResourceTypes[nIndex] = RESTYPE_VIS;
    m_psResTypeNames[nIndex++] = "vis";
    m_pResourceTypes[nIndex] = RESTYPE_RIM;
    m_psResTypeNames[nIndex++] = "rim";
    m_pResourceTypes[nIndex] = RESTYPE_LIP;
    m_psResTypeNames[nIndex++] = "lip";
    m_pResourceTypes[nIndex] = RESTYPE_XMV;
    m_psResTypeNames[nIndex++] = "xmv";
    m_pResourceTypes[nIndex] = RESTYPE_WMA;
    m_psResTypeNames[nIndex++] = "wma";
    m_pResourceTypes[nIndex] = RESTYPE_CWD;
    m_psResTypeNames[nIndex++] = "cwd";
    m_pResourceTypes[nIndex] = RESTYPE_PRO;
    m_psResTypeNames[nIndex++] = "pro";
    m_pResourceTypes[nIndex] = RESTYPE_AOE;
    m_psResTypeNames[nIndex++] = "aoe";
    m_pResourceTypes[nIndex] = RESTYPE_MAT;
    m_psResTypeNames[nIndex++] = "mat";
    m_pResourceTypes[nIndex] = RESTYPE_MAB;
    m_psResTypeNames[nIndex++] = "mab";
    m_pResourceTypes[nIndex] = RESTYPE_QST;
    m_psResTypeNames[nIndex++] = "qst";
    m_pResourceTypes[nIndex] = RESTYPE_STO;
    m_psResTypeNames[nIndex++] = "sto";
    m_pResourceTypes[nIndex] = RESTYPE_APL;
    m_psResTypeNames[nIndex++] = "apl";
    m_pResourceTypes[nIndex] = RESTYPE_HEX;
    m_psResTypeNames[nIndex++] = "hex";
    m_pResourceTypes[nIndex] = RESTYPE_MDX;
    m_psResTypeNames[nIndex++] = "mdx";
    m_pResourceTypes[nIndex] = RESTYPE_TXB;
    m_psResTypeNames[nIndex++] = "txb";
    m_pResourceTypes[nIndex] = 3018;
    m_psResTypeNames[nIndex++] = "tpc";
    m_pResourceTypes[nIndex] = RESTYPE_CAM;
    m_psResTypeNames[nIndex++] = "cam";
    m_pResourceTypes[nIndex] = RESTYPE_SPT;
    m_psResTypeNames[nIndex++] = "spt";
    m_pResourceTypes[nIndex] = RESTYPE_STY;
    m_psResTypeNames[nIndex++] = "sty";
    m_pResourceTypes[nIndex] = RESTYPE_FSM;
    m_psResTypeNames[nIndex++] = "fsm";
    m_pResourceTypes[nIndex] = RESTYPE_ART;
    m_psResTypeNames[nIndex++] = "art";
    m_pResourceTypes[nIndex] = RESTYPE_AMP;
    m_psResTypeNames[nIndex++] = "amp";
    m_pResourceTypes[nIndex] = RESTYPE_CWA;
    m_psResTypeNames[nIndex++] = "cwa";
    m_pResourceTypes[nIndex] = RESTYPE_XLS;
    m_psResTypeNames[nIndex++] = "xls";
    m_pResourceTypes[nIndex] = RESTYPE_SPF;
    m_psResTypeNames[nIndex++] = "spf";
    m_pResourceTypes[nIndex] = RESTYPE_BIP;
    m_psResTypeNames[nIndex++] = "bip";
    m_pResourceTypes[nIndex] = RESTYPE_ABC;
    m_psResTypeNames[nIndex++] = "abc";
    m_pResourceTypes[nIndex] = RESTYPE_SBM;
    m_psResTypeNames[nIndex++] = "sbm";
    m_pResourceTypes[nIndex] = RESTYPE_TTC;
    m_psResTypeNames[nIndex++] = "ttc";
    m_pResourceTypes[nIndex] = 65535;
    m_psResTypeNames[nIndex] = "";
}

CExoBase::~CExoBase()
{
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
    delete[] m_pResourceTypes;
    delete[] m_psResTypeNames;
}

// PC 0x0065DC00
void CExoBase::GetDirectoryList(CExoArrayList<CExoString>* pList, const CExoString& sDir,
                                unsigned short nResType, BOOL bDirectories, BOOL bSorted)
{
    CExoString sPath;
    CExoString sFile;
    CExoString sExtension;
    WIN32_FIND_DATA sFindData;
    EXOWARNING(g_pExoBase != NULL, NULL);
    EXOWARNING(pList != NULL, NULL);

    sExtension = g_pExoBase->GetResourceExtension(nResType);
    if (sExtension == "" || bDirectories)
    {
        sExtension = "*";
    }

    sPath = g_pExoBase->m_pExoAliasList->ResolveFileName(sDir, RESTYPE_INVALID, FALSE);

    if (!sPath.IsEmpty() && sPath.Right(1) == "\\")
    {
        sPath.Format("%s*.%s", sPath.CStr(), sExtension.CStr());
    }
    else
    {
        sPath.Format("%s\\*.%s", sPath.CStr(), sExtension.CStr());
    }

    HANDLE hFind = FindFirstFile(sPath.CStr(), &sFindData);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        DWORD nError = 0;
        int i;
        do
        {
            sFile = sFindData.cFileName;
            sFile = sFile.LowerCase();

            if (bDirectories)
            {
                if ((sFindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                    strcmp(sFile.CStr(), ".") != 0 &&
                    strcmp(sFile.CStr(), "..") != 0)
                {
                    if (bSorted)
                    {
                        for (i = 0; i < pList->num; i++)
                        {
                            if ((*pList)[i] >= sFile)
                            {
                                break;
                            }
                        }
                        pList->Insert(sFile, i);
                    }
                    else
                    {
                        pList->Add(sFile);
                    }
                }
            }
            else if (!(sFindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
            {
                if (bSorted)
                {
                    for (i = 0; i < pList->num; i++)
                    {
                        if ((*pList)[i] >= sFile)
                        {
                            break;
                        }
                    }
                    pList->Insert(sFile, i);
                }
                else
                {
                    pList->Add(sFile);
                }
            }

            if (!FindNextFile(hFind, &sFindData))
            {
                nError = GetLastError();
            }
        } while (nError != ERROR_NO_MORE_FILES);

        FindClose(hFind);
    }
}

// PC 0x0065D460
const CExoString& CExoBase::GetResourceExtension(unsigned short nResType)
{
    for (int i = 0; i < m_nResTypes; ++i)
    {
        if (m_pResourceTypes[i] == nResType)
        {
            return m_psResTypeNames[i];
        }
    }
    return m_psResTypeNames[EXOBASE_RESOURCE_TYPE_COUNT - 1];
}

//
//
//
//
int CExoBase::GetAugmentedDirectoryList(CExoArrayList<CFileInfo>* pList, const CExoString& sDir,
                                        unsigned short nResType, BOOL bSorted)
{
    CFileInfo cInfo;
    CExoString sPath;
    CExoString sFile;
    CExoString sExtension;
    WIN32_FIND_DATA sFindData;
    FILETIME sLocalTime;
    SYSTEMTIME sSystemTime;
    int nCount = 0;
    EXOWARNING(g_pExoBase != NULL, NULL);
    EXOWARNING(pList != NULL, NULL);

    sExtension = g_pExoBase->GetResourceExtension(nResType);
    if (sExtension == "")
    {
        sExtension = "*";
    }

    sPath = g_pExoBase->m_pExoAliasList->ResolveFileName(sDir, RESTYPE_INVALID, FALSE);
    sPath.Format("%s\\*.%s", sPath.CStr(), sExtension.CStr());

    HANDLE hFind = FindFirstFile(sPath.CStr(), &sFindData);
    if (hFind == INVALID_HANDLE_VALUE)
    {
        return 0;
    }

    DWORD nError = 0;
    while (nError != ERROR_NO_MORE_FILES)
    {
        cInfo.m_sName = sFindData.cFileName;
        cInfo.m_sName = cInfo.m_sName.LowerCase();
        FileTimeToLocalFileTime(&sFindData.ftLastWriteTime, &sLocalTime);
        FileTimeToSystemTime(&sLocalTime, &sSystemTime);
        cInfo.m_nYear = sSystemTime.wYear;
        cInfo.m_nMonth = sSystemTime.wMonth;
        cInfo.m_nDay = sSystemTime.wDay;
        cInfo.m_nHour = sSystemTime.wHour;
        cInfo.m_nMinute = sSystemTime.wMinute;
        cInfo.m_nSecond = sSystemTime.wSecond;

        if (!(sFindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        {
            if (bSorted)
            {
                int i;
                for (i = 0; i < pList->num; i++)
                {
                    if ((*pList)[i].m_sName >= cInfo.m_sName)
                    {
                        break;
                    }
                }
                pList->Insert(cInfo, i);
            }
            else
            {
                pList->Add(cInfo);
            }
            nCount++;
        }

        if (!FindNextFile(hFind, &sFindData))
        {
            nError = GetLastError();
        }
    }

    FindClose(hFind);
    return nCount;
}

// PC 0x0065D4A0
unsigned short CExoBase::GetResTypeFromExtension(const CExoString& sExtension)
{
    for (int i = 0; i < m_nResTypes; ++i)
    {
        if (m_psResTypeNames[i].CompareNoCase(sExtension))
        {
            return m_pResourceTypes[i];
        }
    }
    return m_pResourceTypes[EXOBASE_RESOURCE_TYPE_COUNT - 1];
}

// PC 0x0065D4F0
static bool VerifyFolderExists(const CExoString& sFolder, bool bCreate, bool bAbsolute)
{
    char szPath[MAX_PATH];
    if (!bAbsolute)
    {
        GetCurrentDirectory(MAX_PATH, szPath);
    }
    else
    {
        strcpy(szPath, sFolder.CStr());
    }
    if (szPath[strlen(szPath) - 1] != '\\')
    {
        strcat(szPath, "\\");
    }
    if (!bAbsolute)
    {
        strcat(szPath, sFolder.CStr());
    }
    HANDLE hFolder = CreateFile(szPath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (hFolder != INVALID_HANDLE_VALUE)
    {
        CloseHandle(hFolder);
        return true;
    }
    if (bCreate && CreateDirectory(szPath, NULL))
    {
        RenderSystem::Log("-- ALIAS: Created folder '%s'\n", sFolder.CStr());
        return true;
    }
    char szMessage[128];
    sprintf(szMessage, "The %s subfolder is missing, please reinstall the game to correct this.", sFolder.CStr());
    MessageBox(NULL, szMessage, "Jade Empire Error", MB_ICONERROR);
    if (!bCreate)
    {
        exit(0);
    }
    return false;
}

extern char g_sLaunchDir[MAX_PATH];

void CExoBase::AddAlias(CIniParser& iniFile, const CExoString& sAlias)
{
    char szEntry[128];
    char szPath[128];
    char szSection[] = "Alias";

    if (!iniFile.ReadIniEntry(szEntry, NULL, szSection, sAlias.CStr(), FALSE, FALSE))
    {
        _snprintf(szEntry, 128, ".\\");
    }

    if (strnicmp(szEntry, "d:\\", 3) != 0)
    {
        g_pExoBase->m_pExoAliasList->Add(sAlias, szEntry);
    }
    else if (strlen(szEntry) == 3)
    {
        g_pExoBase->m_pExoAliasList->Add(sAlias, g_sLaunchDir);
    }
    else
    {
        sprintf(szPath, "%s%s", g_sLaunchDir, szEntry + 3);
        g_pExoBase->m_pExoAliasList->Add(sAlias, szPath);
    }
}

// PC 0x0065D690
void CExoBase::LoadAliases(CIniParser& iniFile)
{
    g_pExoBase->m_pExoAliasList->Add("HD0", "");
    VerifyFolderExists("override", false, false);
    g_pExoBase->m_pExoAliasList->Add("OVERRIDE4", "override");
    VerifyFolderExists("Logs", true, false);
    g_pExoBase->m_pExoAliasList->Add("LOGS", "Logs");
    VerifyFolderExists("Save", true, false);
    g_pExoBase->m_pExoAliasList->Add("SAVE", "Save");
    VerifyFolderExists("Scratch", true, false);
    g_pExoBase->m_pExoAliasList->Add("SCRATCH", "Scratch");
    VerifyFolderExists("Sound", false, false);
    g_pExoBase->m_pExoAliasList->Add("SOUND", "Sound");
    VerifyFolderExists("Persistent", true, false);
    g_pExoBase->m_pExoAliasList->Add("PERSISTENT", "Persistent");
}

// PC 0x0065DA80
void CExoHash::Initialize()
{
    for (unsigned int i = 0; i < 256; i++)
    {
        unsigned int nCRC = i;
        for (int j = 8; j != 0; j--)
        {
            if ((nCRC & 1) != 0)
            {
                nCRC = (nCRC >> 1) ^ 0xEDB88320;
            }
            else
            {
                nCRC = nCRC >> 1;
            }
        }
        m_nCRC32[i] = nCRC;
    }
}

// PC 0x0065DAC0
unsigned int CExoHash::Hash(const char* szData, unsigned long nLength)
{
    unsigned int nHash = 0;
    unsigned int i = 0;

    while (i < nLength && szData[i] != '\0')
    {
        unsigned int nCRC = m_nCRC32[(nHash ^ szData[i]) & 0xFF];
        i++;
        nHash = (nHash >> 8) ^ nCRC;
    }
    return nHash;
}
