#include "nwmessage.h"
#include "exotlktable.h"

inline void ByteSwap(unsigned long* pValue)
{
}

class CSWCMessageObjectID
{
public:
    CSWCMessageObjectID(unsigned char* pData)
    {
        m_pData = pData;
    }
    ~CSWCMessageObjectID()
    {
    }

    OBJECT_ID GetObjectID() const
    {
        return *(OBJECT_ID*)m_pData;
    }

private:
    unsigned char* m_pData;
};
// PC 0x006EC090 GOG 0x006EBD50 Xbox 0x000BED30
OBJECT_ID CSWCMessage::ReadOBJECTIDClient()
{
    OBJECT_ID oidObject = (m_nReadBufferPtr + sizeof(unsigned long) > m_nReadBufferSize)
        ? 0
        : CSWCMessageObjectID(m_pnReadBuffer + m_nReadBufferPtr).GetObjectID();
    ByteSwap(&oidObject);
    m_nReadBufferPtr += sizeof(unsigned long);
    return oidObject;
}
// PC 0x006EC0C0 GOG 0x0052BED0 Xbox 0x00090ED0
void CSWCMessage::WriteOBJECTIDClient(OBJECT_ID oidObject)
{
    if (m_nWriteBufferPtr + sizeof(oidObject) > m_nWriteBufferSize)
        ExtendWriteBuffer(sizeof(oidObject));
    *(unsigned long*)(m_pnWriteBuffer + m_nWriteBufferPtr) = oidObject;
    m_nWriteBufferPtr += sizeof(oidObject);
    m_nTotalBytesWritten += sizeof(oidObject);
}
// PC 0x006EC100 GOG 0x006EBD80 Xbox 0x000BED60
CExoString CSWCMessage::ReadCExoLocStringClient(CResRef& cResRef,
                                             float* pfLength)
{
    CExoString sResult;

    cResRef = "";
    if (pfLength != NULL)
    {
        *pfLength = 0.0f;
    }

    BOOL bStringReference = ReadBOOL();

    if (bStringReference)
    {
        STR_RES strRes;
        unsigned char nGender = ReadBYTE(8);
        unsigned long nStrRef = ReadDWORD();

        if (!g_pTlkTable->Fetch(nStrRef, strRes, nGender))
        {
            return CExoString("");
        }

        cResRef = strRes.m_resSound;
        if (pfLength != NULL)
        {
            *pfLength = strRes.m_fSoundLength;
        }
        return strRes.m_sString;
    }

    return ReadCExoString();
}

// Dead code: not in the PC executable
CExoString CSWCMessage::ReadCExoLocStringClient()
{
    CResRef cResRef;
    return ReadCExoLocStringClient(cResRef, NULL);
}
