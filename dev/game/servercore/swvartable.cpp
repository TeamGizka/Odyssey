#include "exobase.h"
#include "resgff.h"
#include "nwsvartable.h"
// PC 0x0059AFE0  Xbox 0x001AB880
CSWVarTable::CSWVarTable()
{
    for (int i = 0; i < 3; i++)
        m_nLocalBoolean[i] = 0;
    for (int j = 0; j < 8; j++)
        m_aLocalNumber[j] = 0;
}
// PC 0x0059B000  Xbox 0x001AB8A0
int CSWVarTable::GetLocalBoolean(int nIndex)
{
    if (nIndex < 0 || nIndex >= 96)
    {
        return 0;
    }
    return m_nLocalBoolean[nIndex / 32] & (1 << (nIndex % 32));
}
// PC 0x0059B040  Xbox 0x001AB8E0
void CSWVarTable::SetLocalBoolean(int nIndex, BOOL bValue)
{
    if (nIndex < 0 || nIndex >= 96)
    {
        return;
    }

    if (bValue != FALSE)
    {
        m_nLocalBoolean[nIndex / 32] |= 1 << (nIndex % 32);
    }
    else
    {
        m_nLocalBoolean[nIndex / 32] &= ~(1 << (nIndex % 32));
    }
}
// PC 0x0059B0B0  Xbox 0x001AB950
unsigned char CSWVarTable::GetLocalNumber(int nIndex)
{
    if (nIndex < 0 || nIndex >= 8)
    {
        return 0;
    }
    return m_aLocalNumber[nIndex];
}
// PC 0x0059B0D0  Xbox 0x001AB970
void CSWVarTable::SetLocalNumber(int nIndex, unsigned char nValue)
{
    if (nIndex >= 0 && nIndex < 8)
    {
        m_aLocalNumber[nIndex] = nValue;
    }
}
// PC 0x0059B0F0  Xbox 0x001AB990
void CSWVarTable::LoadVarTable(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct sVarTable;
    CResList lstVariables;
    CResStruct sVariable;
    BOOL bSuccess;
    int nCount;
    int i;

    if (pRes->GetStructFromStruct(&sVarTable, pStruct, "SWVarTable"))
    {
        if (pRes->GetList(&lstVariables, &sVarTable, "BitArray"))
        {
            pRes->GetListCount(&lstVariables);
            if (pRes->GetListCount(&lstVariables) < 3)
            {
                nCount = pRes->GetListCount(&lstVariables);
            }
            else
            {
                nCount = 3;
            }

            for (i = 0; i < nCount; i++)
            {
                if (pRes->GetListElement(&sVariable, &lstVariables, i))
                {
                    m_nLocalBoolean[i] = pRes->ReadFieldDWORD(
                        &sVariable, "Variable", bSuccess, 0);
                }
            }
        }

        if (pRes->GetList(&lstVariables, &sVarTable, "ByteArray"))
        {
            pRes->GetListCount(&lstVariables);
            if (pRes->GetListCount(&lstVariables) < 8)
            {
                nCount = pRes->GetListCount(&lstVariables);
            }
            else
            {
                nCount = 8;
            }

            for (i = 0; i < nCount; i++)
            {
                if (pRes->GetListElement(&sVariable, &lstVariables, i))
                {
                    m_aLocalNumber[i] = pRes->ReadFieldBYTE(
                        &sVariable, "Variable", bSuccess, 0);
                }
            }
        }
    }
}
// PC 0x0059B250  Xbox 0x001ABAF0
void CSWVarTable::SaveVarTable(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct sVarTable;
    CResList lstVariables;
    CResStruct sVariable;
    int i;

    pRes->AddStructToStruct(&sVarTable, pStruct, "SWVarTable", 0);
    pRes->AddList(&lstVariables, &sVarTable, "BitArray");
    for (i = 0; i < 3; i++)
    {
        pRes->AddListElement(&sVariable, &lstVariables, 0);
        pRes->WriteFieldDWORD(&sVariable, m_nLocalBoolean[i], "Variable");
    }

    pRes->AddList(&lstVariables, &sVarTable, "ByteArray");
    for (i = 0; i < 8; i++)
    {
        pRes->AddListElement(&sVariable, &lstVariables, 0);
        pRes->WriteFieldBYTE(&sVariable, m_aLocalNumber[i], "Variable");
    }
}
