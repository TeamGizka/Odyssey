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
    m_nResourceTypeCount = EXOBASE_RESOURCE_TYPE_COUNT;
    m_pResourceTypes = new unsigned short[m_nResourceTypeCount];
    m_pResourceExtensions = new CExoString[m_nResourceTypeCount];

    m_pResourceTypes[0] = 0;
    m_pResourceExtensions[0] = "res";
    m_pResourceTypes[1] = 1;
    m_pResourceExtensions[1] = "bmp";
    m_pResourceTypes[2] = 2;
    m_pResourceExtensions[2] = "mve";
    m_pResourceTypes[3] = 3;
    m_pResourceExtensions[3] = "tga";
    m_pResourceTypes[4] = 4;
    m_pResourceExtensions[4] = "wav";
    m_pResourceTypes[5] = 5;
    m_pResourceExtensions[5] = "wfx";
    m_pResourceTypes[6] = 7;
    m_pResourceExtensions[6] = "ini";
    m_pResourceTypes[7] = 8;
    m_pResourceExtensions[7] = "mp3";
    m_pResourceTypes[8] = 9;
    m_pResourceExtensions[8] = "mpg";
    m_pResourceTypes[9] = 10;
    m_pResourceExtensions[9] = "txt";
    m_pResourceTypes[10] = 11;
    m_pResourceExtensions[10] = "pvd";
    m_pResourceTypes[11] = 9999;
    m_pResourceExtensions[11] = "key";
    m_pResourceTypes[12] = 9998;
    m_pResourceExtensions[12] = "bif";
    m_pResourceTypes[13] = 9997;
    m_pResourceExtensions[13] = "erf";
    m_pResourceTypes[14] = 9996;
    m_pResourceExtensions[14] = "ids";
    m_pResourceTypes[15] = 2000;
    m_pResourceExtensions[15] = "plh";
    m_pResourceTypes[16] = 2001;
    m_pResourceExtensions[16] = "tex";
    m_pResourceTypes[17] = 2002;
    m_pResourceExtensions[17] = "mdl";
    m_pResourceTypes[18] = 2003;
    m_pResourceExtensions[18] = "thg";
    m_pResourceTypes[19] = 2005;
    m_pResourceExtensions[19] = "fnt";
    m_pResourceTypes[20] = 2007;
    m_pResourceExtensions[20] = "lua";
    m_pResourceTypes[21] = 2008;
    m_pResourceExtensions[21] = "slt";
    m_pResourceTypes[22] = 2009;
    m_pResourceExtensions[22] = "nss";
    m_pResourceTypes[23] = 2010;
    m_pResourceExtensions[23] = "ncs";
    m_pResourceTypes[24] = 2011;
    m_pResourceExtensions[24] = "mod";
    m_pResourceTypes[25] = 2012;
    m_pResourceExtensions[25] = "are";
    m_pResourceTypes[26] = 2013;
    m_pResourceExtensions[26] = "set";
    m_pResourceTypes[27] = 2014;
    m_pResourceExtensions[27] = "ifo";
    m_pResourceTypes[28] = 2016;
    m_pResourceExtensions[28] = "wok";
    m_pResourceTypes[29] = 2017;
    m_pResourceExtensions[29] = "2da";
    m_pResourceTypes[30] = 2018;
    m_pResourceExtensions[30] = "tlk";
    m_pResourceTypes[31] = 2022;
    m_pResourceExtensions[31] = "txi";
    m_pResourceTypes[32] = 2023;
    m_pResourceExtensions[32] = "git";
    m_pResourceTypes[33] = 2024;
    m_pResourceExtensions[33] = "itm";
    m_pResourceTypes[34] = 2026;
    m_pResourceExtensions[34] = "cre";
    m_pResourceTypes[35] = 2029;
    m_pResourceExtensions[35] = "dlg";
    m_pResourceTypes[36] = 2030;
    m_pResourceExtensions[36] = "pal";
    m_pResourceTypes[37] = 2031;
    m_pResourceExtensions[37] = "trg";
    m_pResourceTypes[38] = 2033;
    m_pResourceExtensions[38] = "dds";
    m_pResourceTypes[39] = 2034;
    m_pResourceExtensions[39] = "snd";
    m_pResourceTypes[40] = 2036;
    m_pResourceExtensions[40] = "ltr";
    m_pResourceTypes[41] = 2037;
    m_pResourceExtensions[41] = "gff";
    m_pResourceTypes[42] = 2038;
    m_pResourceExtensions[42] = "fac";
    m_pResourceTypes[43] = 2039;
    m_pResourceExtensions[43] = "enc";
    m_pResourceTypes[44] = 2040;
    m_pResourceExtensions[44] = "con";
    m_pResourceTypes[45] = 2041;
    m_pResourceExtensions[45] = "dor";
    m_pResourceTypes[46] = 2043;
    m_pResourceExtensions[46] = "pla";
    m_pResourceTypes[47] = 2045;
    m_pResourceExtensions[47] = "dft";
    m_pResourceTypes[48] = 2046;
    m_pResourceExtensions[48] = "gic";
    m_pResourceTypes[49] = 2047;
    m_pResourceExtensions[49] = "gui";
    m_pResourceTypes[50] = 2048;
    m_pResourceExtensions[50] = "css";
    m_pResourceTypes[51] = 2049;
    m_pResourceExtensions[51] = "ccs";
    m_pResourceTypes[52] = 2050;
    m_pResourceExtensions[52] = "mer";
    m_pResourceTypes[53] = 2052;
    m_pResourceExtensions[53] = "dwk";
    m_pResourceTypes[54] = 2053;
    m_pResourceExtensions[54] = "pwk";
    m_pResourceTypes[55] = 2054;
    m_pResourceExtensions[55] = "gen";
    m_pResourceTypes[56] = 2056;
    m_pResourceExtensions[56] = "jrl";
    m_pResourceTypes[57] = 2057;
    m_pResourceExtensions[57] = "sav";
    m_pResourceTypes[58] = 2058;
    m_pResourceExtensions[58] = "way";
    m_pResourceTypes[59] = 2059;
    m_pResourceExtensions[59] = "4pc";
    m_pResourceTypes[60] = 2060;
    m_pResourceExtensions[60] = "ssf";
    m_pResourceTypes[61] = 2061;
    m_pResourceExtensions[61] = "hak";
    m_pResourceTypes[62] = 2062;
    m_pResourceExtensions[62] = "nwm";
    m_pResourceTypes[63] = 2063;
    m_pResourceExtensions[63] = "bik";
    m_pResourceTypes[64] = 2064;
    m_pResourceExtensions[64] = "min";
    m_pResourceTypes[65] = 2065;
    m_pResourceExtensions[65] = "ndb";
    m_pResourceTypes[66] = 2066;
    m_pResourceExtensions[66] = "xwb";
    m_pResourceTypes[67] = 2067;
    m_pResourceExtensions[67] = "xsb";
    m_pResourceTypes[68] = 2068;
    m_pResourceExtensions[68] = "bin";
    m_pResourceTypes[69] = 3000;
    m_pResourceExtensions[69] = "lyt";
    m_pResourceTypes[70] = 3001;
    m_pResourceExtensions[70] = "vis";
    m_pResourceTypes[71] = 3002;
    m_pResourceExtensions[71] = "rim";
    m_pResourceTypes[72] = 3004;
    m_pResourceExtensions[72] = "lip";
    m_pResourceTypes[73] = 3005;
    m_pResourceExtensions[73] = "xmv";
    m_pResourceTypes[74] = 3006;
    m_pResourceExtensions[74] = "wma";
    m_pResourceTypes[75] = 3007;
    m_pResourceExtensions[75] = "cwd";
    m_pResourceTypes[76] = 3008;
    m_pResourceExtensions[76] = "pro";
    m_pResourceTypes[77] = 3009;
    m_pResourceExtensions[77] = "aoe";
    m_pResourceTypes[78] = 3010;
    m_pResourceExtensions[78] = "mat";
    m_pResourceTypes[79] = 3011;
    m_pResourceExtensions[79] = "mab";
    m_pResourceTypes[80] = 3012;
    m_pResourceExtensions[80] = "qst";
    m_pResourceTypes[81] = 3013;
    m_pResourceExtensions[81] = "sto";
    m_pResourceTypes[82] = 3014;
    m_pResourceExtensions[82] = "apl";
    m_pResourceTypes[83] = 3015;
    m_pResourceExtensions[83] = "hex";
    m_pResourceTypes[84] = 3016;
    m_pResourceExtensions[84] = "mdx";
    m_pResourceTypes[85] = 3017;
    m_pResourceExtensions[85] = "txb";
    m_pResourceTypes[86] = 3018;
    m_pResourceExtensions[86] = "tpc";
    m_pResourceTypes[87] = 3019;
    m_pResourceExtensions[87] = "cam";
    m_pResourceTypes[88] = 3020;
    m_pResourceExtensions[88] = "spt";
    m_pResourceTypes[89] = 3021;
    m_pResourceExtensions[89] = "sty";
    m_pResourceTypes[90] = 3022;
    m_pResourceExtensions[90] = "fsm";
    m_pResourceTypes[91] = 3023;
    m_pResourceExtensions[91] = "art";
    m_pResourceTypes[92] = 3024;
    m_pResourceExtensions[92] = "amp";
    m_pResourceTypes[93] = 3025;
    m_pResourceExtensions[93] = "cwa";
    m_pResourceTypes[94] = 3026;
    m_pResourceExtensions[94] = "xls";
    m_pResourceTypes[95] = 3027;
    m_pResourceExtensions[95] = "spf";
    m_pResourceTypes[96] = 3028;
    m_pResourceExtensions[96] = "bip";
    m_pResourceTypes[97] = 3029;
    m_pResourceExtensions[97] = "abc";
    m_pResourceTypes[98] = 3030;
    m_pResourceExtensions[98] = "sbm";
    m_pResourceTypes[99] = 3031;
    m_pResourceExtensions[99] = "ttc";
    m_pResourceTypes[100] = 65535;
    m_pResourceExtensions[100] = "";
}

// PC 0x0065D460
const CExoString& CExoBase::GetResourceExtension(unsigned short nResType)
{
    for (int i = 0; i < m_nResourceTypeCount; ++i)
    {
        if (m_pResourceTypes[i] == nResType)
        {
            return m_pResourceExtensions[i];
        }
    }
    return m_pResourceExtensions[EXOBASE_RESOURCE_TYPE_COUNT - 1];
}

// PC 0x0065D4A0
unsigned short CExoBase::GetResTypeFromExtension(const CExoString& sExtension)
{
    for (int i = 0; i < m_nResourceTypeCount; ++i)
    {
        if (m_pResourceExtensions[i].CompareNoCase(sExtension))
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
    if (hFolder == INVALID_HANDLE_VALUE)
    {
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
    CloseHandle(hFolder);
    return true;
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
    unsigned int nCRC = 0;
    for (unsigned int i = 0; i < nLength; i++)
    {
        if (szData[i] == '\0')
        {
            break;
        }
        nCRC = m_nCRC32[(nCRC ^ szData[i]) & 0xFF] ^ (nCRC >> 8);
    }
    return nCRC;
}

// PC 0x0065DB00
CExoBase::CExoBase(CTlkTable* pTlkTable)
    : m_nStartTickCount(1)
{
    m_nStartTickCount = GetTickCount();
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
                                unsigned short nResType, int bDirectories, int bSorted)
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
