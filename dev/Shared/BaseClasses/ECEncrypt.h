#ifndef ECENCRYPT_H
#define ECENCRYPT_H

#include "ECString.h"

class ECEncrypt
{
public:
    void EncryptString(const ECBase::ECString& sString, unsigned char* pDigest);

    void MD5Init();
    void MD5Update(unsigned char* pInput, unsigned long nInputLength);
    void MD5Final();
    void Transform(unsigned long* pState, unsigned long* pInput);

    unsigned long m_anCount[2];
    unsigned long m_anState[4];
    unsigned char m_anInput[64];
    unsigned char m_anBuffer[64];
    unsigned char m_anDigest[16];
};

#endif // ECENCRYPT_H
