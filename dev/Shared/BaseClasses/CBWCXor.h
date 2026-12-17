#ifndef CBWCXOR_H
#define CBWCXOR_H

#include "CBWCBase.h"

class CBWCXor : public CBWCBase
{
public:
    CBWCXor();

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

    unsigned char m_aKey[256];
    unsigned int  m_nKeyLength;
};

#endif // CBWCXOR_H
