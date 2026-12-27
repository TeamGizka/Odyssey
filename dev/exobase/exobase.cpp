#include "exobase.h"
#include "resgff.h"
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

// PC 0x0065C870
void CExoBase::CreateResourceExtensionTable()
{
    m_nResTypes = EXOBASE_RESOURCE_TYPE_COUNT;
    m_pResourceTypes = new unsigned short[m_nResTypes];
    m_psResTypeNames = new CExoString[m_nResTypes];

    int nIndex = 0;
    m_pResourceTypes[nIndex] = 0;
    m_psResTypeNames[nIndex++] = "res";
    m_pResourceTypes[nIndex] = 1;
    m_psResTypeNames[nIndex++] = "bmp";
    m_pResourceTypes[nIndex] = 2;
    m_psResTypeNames[nIndex++] = "mve";
    m_pResourceTypes[nIndex] = 3;
    m_psResTypeNames[nIndex++] = "tga";
    m_pResourceTypes[nIndex] = 4;
    m_psResTypeNames[nIndex++] = "wav";
    m_pResourceTypes[nIndex] = 5;
    m_psResTypeNames[nIndex++] = "wfx";
    m_pResourceTypes[nIndex] = 7;
    m_psResTypeNames[nIndex++] = "ini";
    m_pResourceTypes[nIndex] = 8;
    m_psResTypeNames[nIndex++] = "mp3";
    m_pResourceTypes[nIndex] = 9;
    m_psResTypeNames[nIndex++] = "mpg";
    m_pResourceTypes[nIndex] = 10;
    m_psResTypeNames[nIndex++] = "txt";
    m_pResourceTypes[nIndex] = 11;
    m_psResTypeNames[nIndex++] = "pvd";
    m_pResourceTypes[nIndex] = 9999;
    m_psResTypeNames[nIndex++] = "key";
    m_pResourceTypes[nIndex] = 9998;
    m_psResTypeNames[nIndex++] = "bif";
    m_pResourceTypes[nIndex] = 9997;
    m_psResTypeNames[nIndex++] = "erf";
    m_pResourceTypes[nIndex] = 9996;
    m_psResTypeNames[nIndex++] = "ids";
    m_pResourceTypes[nIndex] = 2000;
    m_psResTypeNames[nIndex++] = "plh";
    m_pResourceTypes[nIndex] = 2001;
    m_psResTypeNames[nIndex++] = "tex";
    m_pResourceTypes[nIndex] = 2002;
    m_psResTypeNames[nIndex++] = "mdl";
    m_pResourceTypes[nIndex] = 2003;
    m_psResTypeNames[nIndex++] = "thg";
    m_pResourceTypes[nIndex] = 2005;
    m_psResTypeNames[nIndex++] = "fnt";
    m_pResourceTypes[nIndex] = 2007;
    m_psResTypeNames[nIndex++] = "lua";
    m_pResourceTypes[nIndex] = 2008;
    m_psResTypeNames[nIndex++] = "slt";
    m_pResourceTypes[nIndex] = 2009;
    m_psResTypeNames[nIndex++] = "nss";
    m_pResourceTypes[nIndex] = 2010;
    m_psResTypeNames[nIndex++] = "ncs";
    m_pResourceTypes[nIndex] = 2011;
    m_psResTypeNames[nIndex++] = "mod";
    m_pResourceTypes[nIndex] = 2012;
    m_psResTypeNames[nIndex++] = "are";
    m_pResourceTypes[nIndex] = 2013;
    m_psResTypeNames[nIndex++] = "set";
    m_pResourceTypes[nIndex] = 2014;
    m_psResTypeNames[nIndex++] = "ifo";
    m_pResourceTypes[nIndex] = 2016;
    m_psResTypeNames[nIndex++] = "wok";
    m_pResourceTypes[nIndex] = 2017;
    m_psResTypeNames[nIndex++] = "2da";
    m_pResourceTypes[nIndex] = 2018;
    m_psResTypeNames[nIndex++] = "tlk";
    m_pResourceTypes[nIndex] = 2022;
    m_psResTypeNames[nIndex++] = "txi";
    m_pResourceTypes[nIndex] = 2023;
    m_psResTypeNames[nIndex++] = "git";
    m_pResourceTypes[nIndex] = 2024;
    m_psResTypeNames[nIndex++] = "itm";
    m_pResourceTypes[nIndex] = 2026;
    m_psResTypeNames[nIndex++] = "cre";
    m_pResourceTypes[nIndex] = 2029;
    m_psResTypeNames[nIndex++] = "dlg";
    m_pResourceTypes[nIndex] = 2030;
    m_psResTypeNames[nIndex++] = "pal";
    m_pResourceTypes[nIndex] = 2031;
    m_psResTypeNames[nIndex++] = "trg";
    m_pResourceTypes[nIndex] = 2033;
    m_psResTypeNames[nIndex++] = "dds";
    m_pResourceTypes[nIndex] = 2034;
    m_psResTypeNames[nIndex++] = "snd";
    m_pResourceTypes[nIndex] = 2036;
    m_psResTypeNames[nIndex++] = "ltr";
    m_pResourceTypes[nIndex] = 2037;
    m_psResTypeNames[nIndex++] = "gff";
    m_pResourceTypes[nIndex] = 2038;
    m_psResTypeNames[nIndex++] = "fac";
    m_pResourceTypes[nIndex] = 2039;
    m_psResTypeNames[nIndex++] = "enc";
    m_pResourceTypes[nIndex] = 2040;
    m_psResTypeNames[nIndex++] = "con";
    m_pResourceTypes[nIndex] = 2041;
    m_psResTypeNames[nIndex++] = "dor";
    m_pResourceTypes[nIndex] = 2043;
    m_psResTypeNames[nIndex++] = "pla";
    m_pResourceTypes[nIndex] = 2045;
    m_psResTypeNames[nIndex++] = "dft";
    m_pResourceTypes[nIndex] = 2046;
    m_psResTypeNames[nIndex++] = "gic";
    m_pResourceTypes[nIndex] = 2047;
    m_psResTypeNames[nIndex++] = "gui";
    m_pResourceTypes[nIndex] = 2048;
    m_psResTypeNames[nIndex++] = "css";
    m_pResourceTypes[nIndex] = 2049;
    m_psResTypeNames[nIndex++] = "ccs";
    m_pResourceTypes[nIndex] = 2050;
    m_psResTypeNames[nIndex++] = "mer";
    m_pResourceTypes[nIndex] = 2052;
    m_psResTypeNames[nIndex++] = "dwk";
    m_pResourceTypes[nIndex] = 2053;
    m_psResTypeNames[nIndex++] = "pwk";
    m_pResourceTypes[nIndex] = 2054;
    m_psResTypeNames[nIndex++] = "gen";
    m_pResourceTypes[nIndex] = 2056;
    m_psResTypeNames[nIndex++] = "jrl";
    m_pResourceTypes[nIndex] = 2057;
    m_psResTypeNames[nIndex++] = "sav";
    m_pResourceTypes[nIndex] = 2058;
    m_psResTypeNames[nIndex++] = "way";
    m_pResourceTypes[nIndex] = 2059;
    m_psResTypeNames[nIndex++] = "4pc";
    m_pResourceTypes[nIndex] = 2060;
    m_psResTypeNames[nIndex++] = "ssf";
    m_pResourceTypes[nIndex] = 2061;
    m_psResTypeNames[nIndex++] = "hak";
    m_pResourceTypes[nIndex] = 2062;
    m_psResTypeNames[nIndex++] = "nwm";
    m_pResourceTypes[nIndex] = 2063;
    m_psResTypeNames[nIndex++] = "bik";
    m_pResourceTypes[nIndex] = 2064;
    m_psResTypeNames[nIndex++] = "min";
    m_pResourceTypes[nIndex] = 2065;
    m_psResTypeNames[nIndex++] = "ndb";
    m_pResourceTypes[nIndex] = 2066;
    m_psResTypeNames[nIndex++] = "xwb";
    m_pResourceTypes[nIndex] = 2067;
    m_psResTypeNames[nIndex++] = "xsb";
    m_pResourceTypes[nIndex] = 2068;
    m_psResTypeNames[nIndex++] = "bin";
    m_pResourceTypes[nIndex] = 3000;
    m_psResTypeNames[nIndex++] = "lyt";
    m_pResourceTypes[nIndex] = 3001;
    m_psResTypeNames[nIndex++] = "vis";
    m_pResourceTypes[nIndex] = 3002;
    m_psResTypeNames[nIndex++] = "rim";
    m_pResourceTypes[nIndex] = 3004;
    m_psResTypeNames[nIndex++] = "lip";
    m_pResourceTypes[nIndex] = 3005;
    m_psResTypeNames[nIndex++] = "xmv";
    m_pResourceTypes[nIndex] = 3006;
    m_psResTypeNames[nIndex++] = "wma";
    m_pResourceTypes[nIndex] = 3007;
    m_psResTypeNames[nIndex++] = "cwd";
    m_pResourceTypes[nIndex] = 3008;
    m_psResTypeNames[nIndex++] = "pro";
    m_pResourceTypes[nIndex] = 3009;
    m_psResTypeNames[nIndex++] = "aoe";
    m_pResourceTypes[nIndex] = 3010;
    m_psResTypeNames[nIndex++] = "mat";
    m_pResourceTypes[nIndex] = 3011;
    m_psResTypeNames[nIndex++] = "mab";
    m_pResourceTypes[nIndex] = 3012;
    m_psResTypeNames[nIndex++] = "qst";
    m_pResourceTypes[nIndex] = 3013;
    m_psResTypeNames[nIndex++] = "sto";
    m_pResourceTypes[nIndex] = 3014;
    m_psResTypeNames[nIndex++] = "apl";
    m_pResourceTypes[nIndex] = 3015;
    m_psResTypeNames[nIndex++] = "hex";
    m_pResourceTypes[nIndex] = 3016;
    m_psResTypeNames[nIndex++] = "mdx";
    m_pResourceTypes[nIndex] = 3017;
    m_psResTypeNames[nIndex++] = "txb";
    m_pResourceTypes[nIndex] = 3018;
    m_psResTypeNames[nIndex++] = "tpc";
    m_pResourceTypes[nIndex] = 3019;
    m_psResTypeNames[nIndex++] = "cam";
    m_pResourceTypes[nIndex] = 3020;
    m_psResTypeNames[nIndex++] = "spt";
    m_pResourceTypes[nIndex] = 3021;
    m_psResTypeNames[nIndex++] = "sty";
    m_pResourceTypes[nIndex] = 3022;
    m_psResTypeNames[nIndex++] = "fsm";
    m_pResourceTypes[nIndex] = 3023;
    m_psResTypeNames[nIndex++] = "art";
    m_pResourceTypes[nIndex] = 3024;
    m_psResTypeNames[nIndex++] = "amp";
    m_pResourceTypes[nIndex] = 3025;
    m_psResTypeNames[nIndex++] = "cwa";
    m_pResourceTypes[nIndex] = 3026;
    m_psResTypeNames[nIndex++] = "xls";
    m_pResourceTypes[nIndex] = 3027;
    m_psResTypeNames[nIndex++] = "spf";
    m_pResourceTypes[nIndex] = 3028;
    m_psResTypeNames[nIndex++] = "bip";
    m_pResourceTypes[nIndex] = 3029;
    m_psResTypeNames[nIndex++] = "abc";
    m_pResourceTypes[nIndex] = 3030;
    m_psResTypeNames[nIndex++] = "sbm";
    m_pResourceTypes[nIndex] = 3031;
    m_psResTypeNames[nIndex++] = "ttc";
    m_pResourceTypes[nIndex] = 65535;
    m_psResTypeNames[nIndex] = "";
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
unsigned int CExoHash::Hash(const char* szData, unsigned int nLength)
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

// PC 0x0065DB00
CExoBase::CExoBase(CTlkTable* pTlkTable)
    : m_nRandomSeed(1)
{
    m_nRandomSeed = GetTickCount();
    m_pExoDebug = new CExoDebug;
    m_pExoTimers = new CExoTimers;
    m_pExoAliasList = new CExoAliasList;
    m_pTlkTable = pTlkTable;
    m_pExoIni = new CExoIni();
    m_pReserved = NULL;
    CreateResourceExtensionTable();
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

    sPath = g_pExoBase->m_pExoAliasList->ResolveFileName(sDir, 0xFFFF, FALSE);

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
