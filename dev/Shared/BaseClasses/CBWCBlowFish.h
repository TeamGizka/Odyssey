#ifndef CBWCBLOWFISH_H
#define CBWCBLOWFISH_H

#include "CBWCBase.h"

class CBWCBlowFish : public CBWCBase
{
public:
    CBWCBlowFish();

    virtual int SetKey(unsigned char* pKey, unsigned int nKeyLength, unsigned char& nError);
    virtual int SetState(void* pState, unsigned int nStateSize);
    virtual int GetStateSize(unsigned int& nStateSize);
    virtual int GetState(void* pState);
    virtual int Encrypt(unsigned char* pData, unsigned int nLength, unsigned char* pOutput, unsigned int& nOutputLength, unsigned char& nError);
    virtual int Encrypt(unsigned char* pData, unsigned int nLength, unsigned int& nOutputLength, unsigned char& nError);
    virtual int Decrypt(unsigned char* pData, unsigned int nLength, unsigned char* pOutput, unsigned int& nOutputLength, unsigned char& nError);
    virtual int Decrypt(unsigned char* pData, unsigned int nLength, unsigned int& nOutputLength, unsigned char& nError);
    virtual int GetEncryptedSize(unsigned int nLength, unsigned int& nEncryptedSize);
    virtual int GetDecryptedSize(unsigned int nLength, unsigned int& nDecryptedSize);

    unsigned int m_aState[1046];
};

#endif // CBWCBLOWFISH_H
