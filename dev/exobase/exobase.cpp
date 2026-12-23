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

    m_pResourceTypes[0] = 0;
    m_psResTypeNames[0] = "res";
    m_pResourceTypes[1] = 1;
    m_psResTypeNames[1] = "bmp";
    m_pResourceTypes[2] = 2;
    m_psResTypeNames[2] = "mve";
    m_pResourceTypes[3] = 3;
    m_psResTypeNames[3] = "tga";
    m_pResourceTypes[4] = 4;
    m_psResTypeNames[4] = "wav";
    m_pResourceTypes[5] = 5;
    m_psResTypeNames[5] = "wfx";
    m_pResourceTypes[6] = 7;
    m_psResTypeNames[6] = "ini";
    m_pResourceTypes[7] = 8;
    m_psResTypeNames[7] = "mp3";
    m_pResourceTypes[8] = 9;
    m_psResTypeNames[8] = "mpg";
    m_pResourceTypes[9] = 10;
    m_psResTypeNames[9] = "txt";
    m_pResourceTypes[10] = 11;
    m_psResTypeNames[10] = "pvd";
    m_pResourceTypes[11] = 9999;
    m_psResTypeNames[11] = "key";
    m_pResourceTypes[12] = 9998;
    m_psResTypeNames[12] = "bif";
    m_pResourceTypes[13] = 9997;
    m_psResTypeNames[13] = "erf";
    m_pResourceTypes[14] = 9996;
    m_psResTypeNames[14] = "ids";
    m_pResourceTypes[15] = 2000;
    m_psResTypeNames[15] = "plh";
    m_pResourceTypes[16] = 2001;
    m_psResTypeNames[16] = "tex";
    m_pResourceTypes[17] = 2002;
    m_psResTypeNames[17] = "mdl";
    m_pResourceTypes[18] = 2003;
    m_psResTypeNames[18] = "thg";
    m_pResourceTypes[19] = 2005;
    m_psResTypeNames[19] = "fnt";
    m_pResourceTypes[20] = 2007;
    m_psResTypeNames[20] = "lua";
    m_pResourceTypes[21] = 2008;
    m_psResTypeNames[21] = "slt";
    m_pResourceTypes[22] = 2009;
    m_psResTypeNames[22] = "nss";
    m_pResourceTypes[23] = 2010;
    m_psResTypeNames[23] = "ncs";
    m_pResourceTypes[24] = 2011;
    m_psResTypeNames[24] = "mod";
    m_pResourceTypes[25] = 2012;
    m_psResTypeNames[25] = "are";
    m_pResourceTypes[26] = 2013;
    m_psResTypeNames[26] = "set";
    m_pResourceTypes[27] = 2014;
    m_psResTypeNames[27] = "ifo";
    m_pResourceTypes[28] = 2016;
    m_psResTypeNames[28] = "wok";
    m_pResourceTypes[29] = 2017;
    m_psResTypeNames[29] = "2da";
    m_pResourceTypes[30] = 2018;
    m_psResTypeNames[30] = "tlk";
    m_pResourceTypes[31] = 2022;
    m_psResTypeNames[31] = "txi";
    m_pResourceTypes[32] = 2023;
    m_psResTypeNames[32] = "git";
    m_pResourceTypes[33] = 2024;
    m_psResTypeNames[33] = "itm";
    m_pResourceTypes[34] = 2026;
    m_psResTypeNames[34] = "cre";
    m_pResourceTypes[35] = 2029;
    m_psResTypeNames[35] = "dlg";
    m_pResourceTypes[36] = 2030;
    m_psResTypeNames[36] = "pal";
    m_pResourceTypes[37] = 2031;
    m_psResTypeNames[37] = "trg";
    m_pResourceTypes[38] = 2033;
    m_psResTypeNames[38] = "dds";
    m_pResourceTypes[39] = 2034;
    m_psResTypeNames[39] = "snd";
    m_pResourceTypes[40] = 2036;
    m_psResTypeNames[40] = "ltr";
    m_pResourceTypes[41] = 2037;
    m_psResTypeNames[41] = "gff";
    m_pResourceTypes[42] = 2038;
    m_psResTypeNames[42] = "fac";
    m_pResourceTypes[43] = 2039;
    m_psResTypeNames[43] = "enc";
    m_pResourceTypes[44] = 2040;
    m_psResTypeNames[44] = "con";
    m_pResourceTypes[45] = 2041;
    m_psResTypeNames[45] = "dor";
    m_pResourceTypes[46] = 2043;
    m_psResTypeNames[46] = "pla";
    m_pResourceTypes[47] = 2045;
    m_psResTypeNames[47] = "dft";
    m_pResourceTypes[48] = 2046;
    m_psResTypeNames[48] = "gic";
    m_pResourceTypes[49] = 2047;
    m_psResTypeNames[49] = "gui";
    m_pResourceTypes[50] = 2048;
    m_psResTypeNames[50] = "css";
    m_pResourceTypes[51] = 2049;
    m_psResTypeNames[51] = "ccs";
    m_pResourceTypes[52] = 2050;
    m_psResTypeNames[52] = "mer";
    m_pResourceTypes[53] = 2052;
    m_psResTypeNames[53] = "dwk";
    m_pResourceTypes[54] = 2053;
    m_psResTypeNames[54] = "pwk";
    m_pResourceTypes[55] = 2054;
    m_psResTypeNames[55] = "gen";
    m_pResourceTypes[56] = 2056;
    m_psResTypeNames[56] = "jrl";
    m_pResourceTypes[57] = 2057;
    m_psResTypeNames[57] = "sav";
    m_pResourceTypes[58] = 2058;
    m_psResTypeNames[58] = "way";
    m_pResourceTypes[59] = 2059;
    m_psResTypeNames[59] = "4pc";
    m_pResourceTypes[60] = 2060;
    m_psResTypeNames[60] = "ssf";
    m_pResourceTypes[61] = 2061;
    m_psResTypeNames[61] = "hak";
    m_pResourceTypes[62] = 2062;
    m_psResTypeNames[62] = "nwm";
    m_pResourceTypes[63] = 2063;
    m_psResTypeNames[63] = "bik";
    m_pResourceTypes[64] = 2064;
    m_psResTypeNames[64] = "min";
    m_pResourceTypes[65] = 2065;
    m_psResTypeNames[65] = "ndb";
    m_pResourceTypes[66] = 2066;
    m_psResTypeNames[66] = "xwb";
    m_pResourceTypes[67] = 2067;
    m_psResTypeNames[67] = "xsb";
    m_pResourceTypes[68] = 2068;
    m_psResTypeNames[68] = "bin";
    m_pResourceTypes[69] = 3000;
    m_psResTypeNames[69] = "lyt";
    m_pResourceTypes[70] = 3001;
    m_psResTypeNames[70] = "vis";
    m_pResourceTypes[71] = 3002;
    m_psResTypeNames[71] = "rim";
    m_pResourceTypes[72] = 3004;
    m_psResTypeNames[72] = "lip";
    m_pResourceTypes[73] = 3005;
    m_psResTypeNames[73] = "xmv";
    m_pResourceTypes[74] = 3006;
    m_psResTypeNames[74] = "wma";
    m_pResourceTypes[75] = 3007;
    m_psResTypeNames[75] = "cwd";
    m_pResourceTypes[76] = 3008;
    m_psResTypeNames[76] = "pro";
    m_pResourceTypes[77] = 3009;
    m_psResTypeNames[77] = "aoe";
    m_pResourceTypes[78] = 3010;
    m_psResTypeNames[78] = "mat";
    m_pResourceTypes[79] = 3011;
    m_psResTypeNames[79] = "mab";
    m_pResourceTypes[80] = 3012;
    m_psResTypeNames[80] = "qst";
    m_pResourceTypes[81] = 3013;
    m_psResTypeNames[81] = "sto";
    m_pResourceTypes[82] = 3014;
    m_psResTypeNames[82] = "apl";
    m_pResourceTypes[83] = 3015;
    m_psResTypeNames[83] = "hex";
    m_pResourceTypes[84] = 3016;
    m_psResTypeNames[84] = "mdx";
    m_pResourceTypes[85] = 3017;
    m_psResTypeNames[85] = "txb";
    m_pResourceTypes[86] = 3018;
    m_psResTypeNames[86] = "tpc";
    m_pResourceTypes[87] = 3019;
    m_psResTypeNames[87] = "cam";
    m_pResourceTypes[88] = 3020;
    m_psResTypeNames[88] = "spt";
    m_pResourceTypes[89] = 3021;
    m_psResTypeNames[89] = "sty";
    m_pResourceTypes[90] = 3022;
    m_psResTypeNames[90] = "fsm";
    m_pResourceTypes[91] = 3023;
    m_psResTypeNames[91] = "art";
    m_pResourceTypes[92] = 3024;
    m_psResTypeNames[92] = "amp";
    m_pResourceTypes[93] = 3025;
    m_psResTypeNames[93] = "cwa";
    m_pResourceTypes[94] = 3026;
    m_psResTypeNames[94] = "xls";
    m_pResourceTypes[95] = 3027;
    m_psResTypeNames[95] = "spf";
    m_pResourceTypes[96] = 3028;
    m_psResTypeNames[96] = "bip";
    m_pResourceTypes[97] = 3029;
    m_psResTypeNames[97] = "abc";
    m_pResourceTypes[98] = 3030;
    m_psResTypeNames[98] = "sbm";
    m_pResourceTypes[99] = 3031;
    m_psResTypeNames[99] = "ttc";
    m_pResourceTypes[100] = 65535;
    m_psResTypeNames[100] = "";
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

//
// PC 0x0065DC00
void CExoBase::GetDirectoryList(CExoArrayList<CExoString>* pList, const CExoString& sDir,
                                unsigned short nResType, BOOL bDirectories, int bSorted)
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
