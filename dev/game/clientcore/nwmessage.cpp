#include <string.h>
#include "exobase.h"

#include "exoresman.h"
#include "resgff.h"
#include "nwmessage.h"
#include "gameobjectarray.h"

#define NWMESSAGE_BITSTREAM 0
#define CSWCCMESSAGEDATA_LIST_STRUCT_ID 0xBAAD
const int CSWMessage::DEFAULT_WRITE_BUFFER_SIZE = 128;
// PC 0x00404E60 GOG 0x00404E60 Xbox 0x00090A90
unsigned long CSWMessage::PeekAtWriteMessageSize()
{
    return this->m_nWriteBufferPtr;
}
// PC 0x005404B0 GOG 0x0052C0E0 Xbox 0x00091070
void CSWCCMessageData::SetInteger(int nIndex, int nValue)
{
    if (nIndex >= m_nParamInteger.num)
    {
        m_nParamInteger.SetSize(nIndex + 1);
    }

    m_nParamInteger.element[nIndex] = nValue;
}
// PC 0x00540520 GOG 0x0052C1B0 Xbox 0x000910E0
void CSWCCMessageData::SetObjectID(int nIndex, OBJECT_ID oidValue)
{
    if (nIndex >= m_oidParamObjectID.num)
    {
        m_oidParamObjectID.SetSize(nIndex + 1);
    }

    m_oidParamObjectID.element[nIndex] = oidValue;
}

// PC 0x0053EEF0 GOG 0x0052B6E0 Xbox 0x00090730
CSWMessage::CSWMessage()
{
    m_pnWriteBuffer = new unsigned char[DEFAULT_WRITE_BUFFER_SIZE];
    m_nWriteBufferPtr = 0;
    m_bInWriteMessage = FALSE;
    m_pnReadBuffer = NULL;
    m_nReadBufferSize = 0;
    m_nReadBufferPtr = 0;
    m_pnWriteFragmentsBuffer = NULL;
    m_nWriteBufferSize = DEFAULT_WRITE_BUFFER_SIZE;
}
// PC 0x0053EF30 GOG 0x0052B720 Xbox 0x00090770
CSWMessage::~CSWMessage()
{
    if (m_pnWriteBuffer != NULL)
    {
        delete[] m_pnWriteBuffer;
        m_pnWriteBuffer = NULL;
    }

    if (m_pnWriteFragmentsBuffer != NULL)
    {
        delete[] m_pnWriteFragmentsBuffer;
        m_pnWriteFragmentsBuffer = NULL;
    }
}
// PC 0x0053EF70 GOG 0x0052B760 Xbox 0x000907B0
void CSWMessage::ClearReadMessage()
{
    m_nReadBufferPtr = m_nReadBufferSize;
}
// PC 0x0053EF80 GOG 0x0052B770 Xbox 0x00090820
CResRef CSWMessage::ReadCResRef(int nLength)
{
    unsigned char szResRef[16];
    int nCount = nLength;

    if (nCount > RESREF_LENGTH)
    {
        nCount = RESREF_LENGTH;
    }

    if (m_nReadBufferPtr + nCount > m_nReadBufferSize)
    {
        m_nReadBufferPtr += nCount;
        return CResRef("");
    }

    memcpy(szResRef, m_pnReadBuffer + m_nReadBufferPtr, nCount);
    m_nReadBufferPtr += nCount;
    return CResRef(szResRef);
}
// PC 0x0053F000 GOG 0x0052B7F0 Xbox 0x000908B0
void* CSWMessage::ReadVOIDPtr(int nBytes)
{
    void* pValue;

    if (m_nReadBufferPtr + nBytes > m_nReadBufferSize)
    {
        pValue = NULL;
    }
    else
    {
        pValue = m_pnReadBuffer + m_nReadBufferPtr;
    }

    m_nReadBufferPtr += nBytes;

    return pValue;
}
// PC 0x0053F030 GOG 0x0052B820 Xbox 0x000908E0
BOOL CSWMessage::MessageReadOverflow(int nBytes)
{
    return m_nReadBufferPtr > m_nReadBufferSize;
}
// PC 0x0053F040 GOG 0x0052B830 Xbox 0x000908F0
BOOL CSWMessage::MessageReadUnderflow(int nBytes)
{
    return m_nReadBufferPtr < m_nReadBufferSize;
}
// PC 0x0053F050 GOG 0x0052B840 Xbox 0x00090900
BOOL CSWMessage::MessageMoreDataToRead()
{
    return m_nReadBufferPtr < m_nReadBufferSize;
}
// PC 0x0053F7E0 GOG 0x0052BFF0 Xbox 0x000912B0
CSWCCMessageData::CSWCCMessageData() :
    m_nParamInteger(0), m_fParamFloat(0), m_sParamString(0), m_oidParamObjectID(0)
{
    m_nType = 0;
}
// PC 0x0053F830 GOG 0x0052C040 Xbox 0x000912E0
CSWCCMessageData::~CSWCCMessageData()
{
}
// PC 0x00540590 GOG 0x0052C220 Xbox 0x00229530
void CSWCCMessageData::SetString(int nIndex, const CExoString& sValue)
{
    if (nIndex >= m_sParamString.num)
    {
        m_sParamString.SetSize(nIndex + 1);
    }

    m_sParamString.element[nIndex] = sValue;
}
// PC 0x0053F8D0 GOG 0x0052C150 Xbox 0x002293C0
void CSWCCMessageData::SetFloat(int nIndex, float fValue)
{
    if (nIndex >= m_fParamFloat.num)
    {
        m_fParamFloat.SetSize(nIndex + 1);
    }

    m_fParamFloat.element[nIndex] = fValue;
}
// PC 0x0053F930 GOG 0x0052C250 Xbox 0x00091330
int CSWCCMessageData::LoadData(CResGFF* pRes, CResStruct* pStruct)
{
    CResList lstList;
    CResStruct sElement;
    BOOL bSuccess;
    unsigned long i;

    m_nType = pRes->ReadFieldBYTE(pStruct, "Type", bSuccess);

    if (pRes->GetList(&lstList, pStruct, "IntList") == TRUE)
    {
        for (i = 0; i < pRes->GetListCount(&lstList); i++)
        {
            pRes->GetListElement(&sElement, &lstList, i);
            SetInteger(
                i, pRes->ReadFieldINT(&sElement, "IntegerValue", bSuccess));
        }
    }

    if (pRes->GetList(&lstList, pStruct, "FloatList") == TRUE)
    {
        for (i = 0; i < pRes->GetListCount(&lstList); i++)
        {
            pRes->GetListElement(&sElement, &lstList, i);
            SetFloat(i, pRes->ReadFieldFLOAT(&sElement, "FloatValue", bSuccess));
        }
    }

    if (pRes->GetList(&lstList, pStruct, "ObjectIDList") == TRUE)
    {
        for (i = 0; i < pRes->GetListCount(&lstList); i++)
        {
            pRes->GetListElement(&sElement, &lstList, i);
            SetObjectID(
                i, pRes->ReadFieldDWORD(&sElement, "ObjectValue", bSuccess));
        }
    }

    if (pRes->GetList(&lstList, pStruct, "StringList") == TRUE)
    {
        for (i = 0; i < pRes->GetListCount(&lstList); i++)
        {
            pRes->GetListElement(&sElement, &lstList, i);
            SetString(i, pRes->ReadFieldCExoString(&sElement, "StringValue",
                                                   bSuccess));
        }
    }

    return 1;
}

// Dead code: not in the PC executable
void CSWCCMessageData::ClearData()
{
    m_nParamInteger.num = 0;
    m_fParamFloat.num = 0;
    m_oidParamObjectID.num = 0;
    m_sParamString.num = 0;
    m_nType = 0;
}
// PC 0x0053FD00 GOG 0x0052C620 Xbox 0x00091680
void CSWCCMessageData::CopyTo(CSWCCMessageData* pData)
{
    int i;

    if (pData != NULL)
    {
        pData->m_nParamInteger.num = 0;
        pData->m_fParamFloat.num = 0;
        pData->m_oidParamObjectID.num = 0;
        pData->m_sParamString.num = 0;
        pData->m_nType = 0;

        for (i = 0; i < m_nParamInteger.num; i++)
        {
            pData->SetInteger(i, m_nParamInteger.element[i]);
        }

        for (i = 0; i < m_fParamFloat.num; i++)
        {
            pData->SetFloat(i, m_fParamFloat.element[i]);
        }

        for (i = 0; i < m_oidParamObjectID.num; i++)
        {
            pData->SetObjectID(i, m_oidParamObjectID.element[i]);
        }

        for (i = 0; i < m_sParamString.num; i++)
        {
            pData->SetString(i, m_sParamString.element[i]);
        }

        pData->m_nType = m_nType;
    }
}
// PC 0x0053FF40 GOG 0x0052C860 Xbox 0x00091150
Vector CSWMessage::ReadVector()
{
    Vector vValue;

    vValue.m_fX = ReadFLOAT(0.0f);
    vValue.m_fY = ReadFLOAT(0.0f);
    vValue.m_fZ = ReadFLOAT(0.0f);

    return vValue;
}
// PC 0x0053FFD0 GOG 0x0052C8F0 Xbox 0x000911E0
void CSWMessage::WriteVector(const Vector& vValue)
{
    WriteFLOAT(vValue.m_fX, 0.0f);
    WriteFLOAT(vValue.m_fY, 0.0f);
    WriteFLOAT(vValue.m_fZ, 0.0f);
}
// PC 0x0053F060 GOG 0x0052B850 Xbox 0x00090910
void CSWMessage::ExtendWriteBuffer(unsigned long nExtraBytes)
{
    unsigned long nNewSize = m_nWriteBufferSize + nExtraBytes + 128;
    unsigned char* pNewBuffer = new unsigned char[nNewSize];

    EXOXBOXASSERT(pNewBuffer);
    memcpy(pNewBuffer, m_pnWriteBuffer, m_nWriteBufferPtr);

    if (m_pnWriteBuffer != NULL)
    {
        delete[] m_pnWriteBuffer;
    }

    m_nWriteBufferSize = nNewSize;
    m_pnWriteBuffer = pNewBuffer;
}
// PC 0x0053F0C0 GOG 0x0052B970 Xbox 0x000909D0
void CSWMessage::WriteCResRef(CResRef cResRef, int nLength)
{
    if (m_nWriteBufferPtr + nLength > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(nLength);
    }

    memcpy(m_pnWriteBuffer + m_nWriteBufferPtr, cResRef.GetResRef(), nLength);
    m_nWriteBufferPtr += nLength;
    m_nTotalBytesWritten += nLength;
}
// PC 0x0053F120 GOG 0x0052B9D0 Xbox 0x00090A30
void CSWMessage::WriteVOIDPtr(void* pValue, int nBytes)
{
    if (m_nWriteBufferPtr + nBytes > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(nBytes);
    }

    memcpy(m_pnWriteBuffer + m_nWriteBufferPtr, pValue, nBytes);
    m_nWriteBufferPtr += nBytes;
    m_nTotalBytesWritten += nBytes;
}
// PC 0x0053F180 GOG 0x0052BA30 Xbox 0x00090AB0
BOOL CSWMessage::GetWriteMessage(unsigned char** ppBuffer, unsigned long* pnSize)
{
    BOOL bRet = TRUE;
    EXOXBOXASSERT(m_bInWriteMessage);
    m_bInWriteMessage = FALSE;
    *pnSize = m_nWriteBufferPtr;

    if (m_nWriteBufferPtr == 0)
        bRet = FALSE;
    if (bRet)
        *ppBuffer = m_pnWriteBuffer;
    else
        *ppBuffer = NULL;
    return bRet;
}
// PC 0x0053F1C0 GOG 0x0052BA70 Xbox 0x002291C0
int CSWCCMessageData::GetInteger(int nIndex)
{
    if (nIndex < m_nParamInteger.num)
    {
        return m_nParamInteger.element[nIndex];
    }

    return 0;
}
// PC 0x00540180 GOG 0x0052BA90 Xbox 0x00090B00
float CSWCCMessageData::GetFloat(int nIndex)
{
    if (nIndex < m_fParamFloat.num)
    {
        return m_fParamFloat.element[nIndex];
    }

    return 0.0f;
}
// PC 0x0053F1E0 GOG 0x0052BAB0 Xbox 0x00090B20
OBJECT_ID CSWCCMessageData::GetObjectID(int nIndex)
{
    if (nIndex < m_oidParamObjectID.num)
    {
        return m_oidParamObjectID.element[nIndex];
    }

    return OBJECT_INVALID;
}
// PC 0x0053F200 GOG 0x0052CAA0 Xbox 0x002291E0
CExoString CSWCCMessageData::GetString(int nIndex)
{
    if (nIndex < m_sParamString.num)
    {
        return m_sParamString.element[nIndex];
    }

    return "";
}
// PC 0x0053F240 GOG 0x0052BAD0 Xbox 0x00090B40
int CSWCCMessageData::SaveData(CResGFF* pRes, CResStruct* pStruct)
{
    CResList lstList;
    CResStruct sElement;
    int i;

    pRes->WriteFieldBYTE(pStruct, m_nType, "Type");

    pRes->AddList(&lstList, pStruct, "IntList");

    for (i = 0; i < m_nParamInteger.num; i++)
    {
        pRes->AddListElement(&sElement, &lstList, CSWCCMESSAGEDATA_LIST_STRUCT_ID);
        pRes->WriteFieldINT(&sElement, m_nParamInteger.element[i],
                            "IntegerValue");
    }

    pRes->AddList(&lstList, pStruct, "FloatList");

    for (i = 0; i < m_fParamFloat.num; i++)
    {
        pRes->AddListElement(&sElement, &lstList, 0xBAAD);
        pRes->WriteFieldFLOAT(&sElement, m_fParamFloat.element[i], "FloatValue");
    }

    pRes->AddList(&lstList, pStruct, "ObjectIDList");

    for (i = 0; i < m_oidParamObjectID.num; i++)
    {
        pRes->AddListElement(&sElement, &lstList, 0xBAAD);
        pRes->WriteFieldDWORD(&sElement, m_oidParamObjectID.element[i],
                              "ObjectValue");
    }

    pRes->AddList(&lstList, pStruct, "StringList");

    for (i = 0; i < m_sParamString.num; i++)
    {
        pRes->AddListElement(&sElement, &lstList, 0xBAAD);
        pRes->WriteFieldCExoString(&sElement, m_sParamString.element[i],
                                   "StringValue");
    }

    return 1;
}
// PC 0x0053F410 GOG 0x0052BCA0 Xbox 0x00090D30
void CSWMessage::SetReadMessage(unsigned char* pBuffer, unsigned long nSize,
                                unsigned long nRecipient, BOOL bHighPriority)
{
    m_pnReadBuffer = pBuffer;
    m_nReadBufferSize = nSize;
    m_nReadBufferPtr = 0;
    m_dwPlayerID = nRecipient;
    m_bHighPriority = bHighPriority;
    m_nReadFragmentsBufferSize = 0;
    m_nReadFragmentsBufferPtr = 0;

    if (nSize == 0)
    {
        m_nReadFragmentsBitPos = m_nLastByteBits;
    }

    if (NWMESSAGE_BITSTREAM)
    {
        m_nLastByteBits = (unsigned char)ReadBits(3);
    }
}
// PC 0x0053F450 GOG 0x0052BCE0 Xbox 0x00090D70
BOOL CSWMessage::ReadBOOL()
{
    if (NWMESSAGE_BITSTREAM)
    {
        return (int)ReadBits(1);
    }

    unsigned char bValue;

    if (m_nReadBufferPtr + 4 > m_nReadBufferSize)
    {
        m_nReadBufferPtr += 4;
        return FALSE;
    }

    bValue = m_pnReadBuffer[m_nReadBufferPtr];
    m_nReadBufferPtr += 4;
    return bValue;
}
// PC 0x0053F480 GOG 0x0052BD10 Xbox 0x000907C0
char CSWMessage::ReadCHAR(int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        return (char)ReadBits(nBits);
    }

    if (m_nReadBufferPtr + 1 > m_nReadBufferSize)
    {
        m_nReadBufferPtr += 1;
        return 0;
    }

    char cValue = *(char*)(m_pnReadBuffer + m_nReadBufferPtr);
    m_nReadBufferPtr += 1;
    return cValue;
}
// PC 0x0053F4B0 GOG 0x0052BD40 Xbox 0x00090DA0
short CSWMessage::ReadSHORT(int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        return (short)ReadBits(nBits);
    }

    if (m_nReadBufferPtr + 2 > m_nReadBufferSize)
    {
        m_nReadBufferPtr += 2;
        return 0;
    }

    short nValue = *(short*)(m_pnReadBuffer + m_nReadBufferPtr);
    m_nReadBufferPtr += 2;
    return nValue;
}
// PC 0x0053F4E0 GOG 0x0052BD70 Xbox 0x000907F0
int CSWMessage::ReadINT(int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        return (int)ReadBits(nBits);
    }

    if (m_nReadBufferPtr + 4 > m_nReadBufferSize)
    {
        m_nReadBufferPtr += 4;
        return 0;
    }
    int nValue = *(int*)(m_pnReadBuffer + m_nReadBufferPtr);
    m_nReadBufferPtr += 4;
    return nValue;
}

// Dead code: not in the PC executable
__int64 CSWMessage::ReadINT64(int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        return (__int64)ReadBits(nBits);
    }

    if (m_nReadBufferPtr + 8 > m_nReadBufferSize)
    {
        m_nReadBufferPtr += 8;
        return 0;
    }
    __int64 nValue = *(__int64*)(m_pnReadBuffer + m_nReadBufferPtr);
    m_nReadBufferPtr += 8;
    return nValue;
}
// PC 0x0053F480 GOG 0x0052BD10 Xbox 0x000907C0
unsigned char CSWMessage::ReadBYTE(int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        return (unsigned char)ReadBits(nBits);
    }

    unsigned char cValue;

    if (m_nReadBufferPtr + 1 > m_nReadBufferSize)
    {
        cValue = 0;
    }
    else
    {
        cValue = m_pnReadBuffer[m_nReadBufferPtr];
    }

    m_nReadBufferPtr += 1;

    return cValue;
}
// PC 0x0053F4B0 GOG 0x0052BD40 Xbox 0x00090DA0
unsigned short CSWMessage::ReadWORD(int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        return (unsigned short)ReadBits(nBits);
    }

    if (m_nReadBufferPtr + 2 > m_nReadBufferSize)
    {
        m_nReadBufferPtr += 2;
        return 0;
    }

    unsigned short nValue = *(unsigned short*)(m_pnReadBuffer + m_nReadBufferPtr);

    m_nReadBufferPtr += 2;

    return nValue;
}

// Dead code: not in the PC executable
unsigned __int64 CSWMessage::ReadDWORD64(int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        return ReadBits(nBits);
    }

    unsigned __int64 nValue;

    if (m_nReadBufferPtr + 8 > m_nReadBufferSize)
    {
        nValue = 0;
    }
    else
    {
        nValue = *(unsigned __int64*)(m_pnReadBuffer + m_nReadBufferPtr);
    }

    m_nReadBufferPtr += 8;

    return nValue;
}
// PC 0x0053F4E0 GOG 0x0052BD70 Xbox 0x000907F0
unsigned long CSWMessage::ReadDWORD(int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        return (unsigned long)ReadBits(nBits);
    }

    unsigned long nValue;

    if (m_nReadBufferPtr + 4 > m_nReadBufferSize)
    {
        nValue = 0;
    }
    else
    {
        nValue = *(unsigned long*)(m_pnReadBuffer + m_nReadBufferPtr);
    }

    m_nReadBufferPtr += 4;

    return nValue;
}
// PC 0x0053F510 GOG 0x0052BDA0 Xbox 0x00090DD0
float CSWMessage::ReadFLOAT(float fDefault, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        return (float)(__int64)ReadBits(nBits);
    }

    float fValue;

    if (m_nReadBufferPtr + 4 > m_nReadBufferSize)
    {
        fValue = 0.0f;
    }
    else
    {
        fValue = *(float*)(m_pnReadBuffer + m_nReadBufferPtr);
    }

    m_nReadBufferPtr += 4;

    return fValue;
}

// Dead code: not in the PC executable
float CSWMessage::ReadFLOAT(float fLowerRange, float fUpperRange, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        return (float)(__int64)ReadBits(nBits);
    }

    float fValue;

    if (m_nReadBufferPtr + 4 > m_nReadBufferSize)
    {
        fValue = 0.0f;
    }
    else
    {
        fValue = *(float*)(m_pnReadBuffer + m_nReadBufferPtr);
    }

    m_nReadBufferPtr += 4;

    return fValue;
}

// Dead code: not in the PC executable
double CSWMessage::ReadDOUBLE(double fDefault, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        return (double)(__int64)ReadBits(nBits);
    }

    double fValue;

    if (m_nReadBufferPtr + 8 > m_nReadBufferSize)
    {
        fValue = 0.0;
    }
    else
    {
        fValue = *(double*)(m_pnReadBuffer + m_nReadBufferPtr);
    }

    m_nReadBufferPtr += 8;

    return fValue;
}

// Dead code: not in the PC executable
double CSWMessage::ReadDOUBLE(double fLowerRange, double fUpperRange, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        return (double)(__int64)ReadBits(nBits);
    }

    double fValue;

    if (m_nReadBufferPtr + 8 > m_nReadBufferSize)
    {
        fValue = 0.0;
    }
    else
    {
        fValue = *(double*)(m_pnReadBuffer + m_nReadBufferPtr);
    }

    m_nReadBufferPtr += 8;

    return fValue;
}
// PC 0x0053F540 GOG 0x0052BDD0 Xbox 0x00090E00
CExoString CSWMessage::ReadCExoString(int nBits)
{
    int nLength = ReadINT(nBits);

    if (m_nReadBufferPtr + nLength > m_nReadBufferSize)
    {
        m_nReadBufferPtr += nLength;
        return CExoString("");
    }

    CExoString sValue((char*)(m_pnReadBuffer + m_nReadBufferPtr), nLength);

    m_nReadBufferPtr += nLength;
    return sValue;
}
// PC 0x0053F600 GOG 0x0052BE90 Xbox 0x00090E80
void CSWMessage::CreateWriteMessage(unsigned long nMsgLen,
                                    unsigned long nRecipient, BOOL bHighPriority)
{
    m_bHighPriority = bHighPriority;
    m_dwPlayerID = nRecipient;
    EXOXBOXASSERT(m_bInWriteMessage != TRUE);
    nMsgLen += 3;
    m_bInWriteMessage = TRUE;
    m_nWriteBufferPtr = 3;

    if (m_nWriteBufferSize < nMsgLen)
    {
        ExtendWriteBuffer(nMsgLen - m_nWriteBufferSize);
    }

    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits(0, 3);
    }
}
// PC 0x0053F640 GOG 0x0052B8B0 Xbox 0x00090990
void CSWMessage::WriteCHAR(char cValue, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits(cValue, nBits);
        return;
    }

    if (m_nWriteBufferPtr + 1 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(1);
    }

    m_pnWriteBuffer[m_nWriteBufferPtr] = cValue;
    m_nWriteBufferPtr += 1;
    m_nTotalBytesWritten += 1;
}
// PC 0x0053F640 GOG 0x0052B8B0 Xbox 0x00090990
void CSWMessage::WriteBYTE(unsigned char cValue, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits(cValue, nBits);
        return;
    }

    if (m_nWriteBufferPtr + 1 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(1);
    }

    m_pnWriteBuffer[m_nWriteBufferPtr] = cValue;
    m_nWriteBufferPtr += 1;
    m_nTotalBytesWritten += 1;
}
// PC 0x0053F680 GOG 0x0052B8F0 Xbox 0x00090F10
void CSWMessage::WriteSHORT(short nValue, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits(nValue, nBits);
        return;
    }

    if (m_nWriteBufferPtr + 2 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(2);
    }

    *(short*)(m_pnWriteBuffer + m_nWriteBufferPtr) = nValue;
    m_nWriteBufferPtr += 2;
    m_nTotalBytesWritten += 2;
}
// PC 0x0053F680 GOG 0x0052B8F0 Xbox 0x00090F10
void CSWMessage::WriteWORD(unsigned short nValue, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits(nValue, nBits);
        return;
    }

    if (m_nWriteBufferPtr + 2 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(2);
    }

    *(unsigned short*)(m_pnWriteBuffer + m_nWriteBufferPtr) = nValue;
    m_nWriteBufferPtr += 2;
    m_nTotalBytesWritten += 2;
}

// Dead code: not in the PC executable
void CSWMessage::WriteDWORD64(unsigned __int64 nValue, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits(nValue, nBits);
        return;
    }

    if (m_nWriteBufferPtr + 8 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(8);
    }

    *(unsigned __int64*)(m_pnWriteBuffer + m_nWriteBufferPtr) = nValue;
    m_nWriteBufferPtr += 8;
    m_nTotalBytesWritten += 8;
}
// PC 0x0053F6C0 GOG 0x0052B930 Xbox 0x00090F50
void CSWMessage::WriteDWORD(unsigned long nValue, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits(nValue, nBits);
        return;
    }

    if (m_nWriteBufferPtr + 4 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(4);
    }

    *(unsigned long*)(m_pnWriteBuffer + m_nWriteBufferPtr) = nValue;
    m_nWriteBufferPtr += 4;
    m_nTotalBytesWritten += 4;
}
// PC 0x0053F6C0 GOG 0x0052B930 Xbox 0x00090F50
void CSWMessage::WriteINT(int nValue, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits(nValue, nBits);
        return;
    }

    if (m_nWriteBufferPtr + 4 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(4);
    }

    *(int*)(m_pnWriteBuffer + m_nWriteBufferPtr) = nValue;
    m_nWriteBufferPtr += 4;
    m_nTotalBytesWritten += 4;
}

// Dead code: not in the PC executable
void CSWMessage::WriteINT64(__int64 nValue, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits(nValue, nBits);
        return;
    }

    if (m_nWriteBufferPtr + 8 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(8);
    }

    *(__int64*)(m_pnWriteBuffer + m_nWriteBufferPtr) = nValue;
    m_nWriteBufferPtr += 8;
    m_nTotalBytesWritten += 8;
}
// PC 0x006EC0C0 GOG 0x0052BED0 Xbox 0x00090ED0
void CSWMessage::WriteBOOL(BOOL bValue)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits(bValue, 1);
        return;
    }

    if (m_nWriteBufferPtr + 4 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(4);
    }

    *(int*)(m_pnWriteBuffer + m_nWriteBufferPtr) = bValue;
    m_nWriteBufferPtr += 4;
    m_nTotalBytesWritten += 4;
}
// PC 0x0053F700 GOG 0x0052BF10 Xbox 0x00090F90
void CSWMessage::WriteFLOAT(float fValue, float fDefault, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits((unsigned __int64)fValue, nBits);
        return;
    }

    if (m_nWriteBufferPtr + 4 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(4);
    }

    *(float*)(m_pnWriteBuffer + m_nWriteBufferPtr) = fValue;
    m_nWriteBufferPtr += 4;
    m_nTotalBytesWritten += 4;
}

// Dead code: not in the PC executable
void CSWMessage::WriteFLOAT(float fValue, float fLowerRange,
                            float fUpperRange, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits((unsigned __int64)fValue, nBits);
        return;
    }

    if (m_nWriteBufferPtr + 4 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(4);
    }

    *(float*)(m_pnWriteBuffer + m_nWriteBufferPtr) = fValue;
    m_nWriteBufferPtr += 4;
    m_nTotalBytesWritten += 4;
}

// Dead code: not in the PC executable
void CSWMessage::WriteDOUBLE(double fValue, double fDefault, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits((unsigned __int64)fValue, nBits);
        return;
    }

    if (m_nWriteBufferPtr + 8 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(8);
    }

    *(double*)(m_pnWriteBuffer + m_nWriteBufferPtr) = fValue;
    m_nWriteBufferPtr += 8;
    m_nTotalBytesWritten += 8;
}

// Dead code: not in the PC executable
void CSWMessage::WriteDOUBLE(double fValue, double fLowerRange,
                             double fUpperRange, int nBits)
{
    if (NWMESSAGE_BITSTREAM)
    {
        WriteBits((unsigned __int64)fValue, nBits);
        return;
    }

    if (m_nWriteBufferPtr + 8 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(8);
    }

    *(double*)(m_pnWriteBuffer + m_nWriteBufferPtr) = fValue;
    m_nWriteBufferPtr += 8;
    m_nTotalBytesWritten += 8;
}
// PC 0x0053F740 GOG 0x0052BF50 Xbox 0x00090FD0
void CSWMessage::WriteCExoString(const CExoString& sValue, int nBits)
{
    unsigned long nLength = sValue.GetLength();

    WriteINT(nLength);

    if (m_nWriteBufferPtr + nLength > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(nLength);
    }

    memcpy(m_pnWriteBuffer + m_nWriteBufferPtr, sValue.CStr(), nLength);
    m_nWriteBufferPtr += nLength;
    m_nTotalBytesWritten += nLength;
}

// Dead code: not in the PC executable
unsigned char CSWMessage::ReadBit(unsigned char nBit)
{
    unsigned char* pFragments = m_pnReadFragmentsBuffer;

    return (pFragments[m_nReadFragmentsBufferPtr] & (1 << (7 - nBit))) >> (7 - nBit);
}

// Dead code: not in the PC executable
__int64 CSWMessage::ReadBits(int nBits)
{
    unsigned char* pFragments = m_pnReadFragmentsBuffer;
    unsigned __int64 nValue = 0;
    unsigned char cBit;

    for (int i = 0; i < nBits; i++)
    {
        cBit = (unsigned char)((pFragments[m_nReadFragmentsBufferPtr] &
                                (1 << (7 - m_nReadFragmentsBitPos))) >>
                               (7 - m_nReadFragmentsBitPos));
        nValue = (nValue << 1) | (cBit & 1);

        m_nReadFragmentsBitPos++;

        if (m_nReadFragmentsBitPos == 8)
        {
            m_nReadFragmentsBufferPtr++;
            m_nReadFragmentsBitPos = 0;
        }
    }

    return nValue;
}

// Dead code: not in the PC executable
void CSWMessage::WriteBit(unsigned char bValue)
{
    unsigned char* pFragment = m_pnWriteFragmentsBuffer + m_nWriteFragmentsBufferPtr;
    unsigned char nBitPos = *(unsigned char*)&m_nWriteFragmentsBitPos;

    *pFragment &= ~(1 << (7 - nBitPos));
    *pFragment |= bValue << (7 - nBitPos);
}

// Dead code: not in the PC executable
void CSWMessage::WriteBits(unsigned __int64 nValue, int nBits)
{
    unsigned char& nBitPos = *(unsigned char*)&m_nWriteFragmentsBitPos;
    unsigned char* pFragment;

    while (nBits > 0)
    {
        nBits--;

        pFragment = m_pnWriteFragmentsBuffer + m_nWriteFragmentsBufferPtr;
        *pFragment &= ~(1 << (7 - nBitPos));
        *pFragment |= ((unsigned char)(nValue >> nBits) & 1) << (7 - nBitPos);

        nBitPos++;

        if (nBitPos == 8)
        {
            m_nWriteFragmentsBufferPtr++;
            nBitPos = 0;
        }
    }
}

// Dead code: not in the PC executable
unsigned __int64 CSWMessage::ReadUnsigned(int nBits)
{
    unsigned __int64 nValue = 0;
    unsigned long nFragmentIndex;

    if (nBits == 64)
    {
        if (m_nReadBufferPtr + 8 > m_nReadBufferSize)
        {
            m_nReadBufferPtr += 8;
            return 0;
        }

        nValue = *(unsigned __int64*)(m_pnReadBuffer + m_nReadBufferPtr);
        m_nReadBufferPtr += 8;
        return nValue;
    }

    while (nBits >= 32)
    {
        if (m_nReadBufferPtr + 4 > m_nReadBufferSize)
        {
            m_nReadBufferPtr += 4;
            return 0;
        }

        nValue = (nValue << 32) |
                 *(unsigned long*)(m_pnReadBuffer + m_nReadBufferPtr);
        m_nReadBufferPtr += 4;
        nBits -= 32;
    }

    while (nBits >= 16)
    {
        if (m_nReadBufferPtr + 2 > m_nReadBufferSize)
        {
            m_nReadBufferPtr += 2;
            return 0;
        }

        nValue = (nValue << 16) |
                 *(unsigned short*)(m_pnReadBuffer + m_nReadBufferPtr);
        m_nReadBufferPtr += 2;
        nBits -= 16;
    }

    while (nBits >= 8)
    {
        if (m_nReadBufferPtr + 1 > m_nReadBufferSize)
        {
            m_nReadBufferPtr += 1;
            return 0;
        }

        nValue = (nValue << 8) | m_pnReadBuffer[m_nReadBufferPtr];
        m_nReadBufferPtr += 1;
        nBits -= 8;
    }

    if (nBits > 0)
    {
        nFragmentIndex = m_nReadFragmentsBufferPtr +
                         (unsigned char)((m_nReadFragmentsBitPos - 1 + nBits) >> 3);

        if (nFragmentIndex > m_nReadFragmentsBufferSize)
        {
            m_nReadFragmentsBufferPtr = nFragmentIndex;
            return 0;
        }

        nValue = (nValue << nBits) | ReadBits(nBits);
    }

    return nValue;
}

// Dead code: not in the PC executable
__int64 CSWMessage::ReadSigned(int nBits)
{
    unsigned char bNegative;
    __int64 nValue;

    if (m_nReadFragmentsBufferPtr > m_nReadFragmentsBufferSize)
    {
        return 0;
    }

    bNegative = (unsigned char)ReadBits(1);
    nValue = (__int64)ReadUnsigned(nBits - 1);

    if (bNegative)
    {
        nValue = -nValue;

        if (nValue == 0)
        {
            nValue = 0x8000000000000000;
        }
    }

    return nValue;
}

// Dead code: not in the PC executable
void CSWMessage::WriteUnsigned(unsigned __int64 nValue, int nBits)
{
    unsigned short nBytes = (unsigned short)(nBits >> 3);

    if (m_nWriteBufferPtr + nBytes > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(nBytes);
    }

    if (nBits == 64)
    {
        if (m_nWriteBufferPtr + 8 > m_nWriteBufferSize)
        {
            ExtendWriteBuffer(8);
        }

        *(unsigned __int64*)(m_pnWriteBuffer + m_nWriteBufferPtr) = nValue;
        m_nWriteBufferPtr += 8;
        m_nTotalBytesWritten += 8;
        return;
    }

    while (nBits >= 32)
    {
        nBits -= 32;
        WriteDWORD((unsigned long)(nValue >> nBits));
    }

    while (nBits >= 16)
    {
        nBits -= 16;
        WriteWORD((unsigned short)(nValue >> nBits));
    }

    while (nBits >= 8)
    {
        nBits -= 8;
        WriteBYTE((unsigned char)(nValue >> nBits), 8);
    }

    if (nBits > 0)
    {
        WriteBits(nValue & (0xFF >> (8 - nBits)), nBits);
    }
}

// Dead code: not in the PC executable
void CSWMessage::ExtendWriteFragmentsBuffer(unsigned long nExtraBytes)
{
}

// Dead code: not in the PC executable
void CSWMessage::WriteSigned(__int64 nValue, int nBits)
{
    if (nValue < 0)
    {
        WriteBits(1, 1);
        WriteUnsigned(-nValue, nBits - 1);
    }
    else
    {
        WriteBits(0, 1);
        WriteUnsigned(nValue, nBits - 1);
    }
}
