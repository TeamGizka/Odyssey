#ifndef CBWCBASE_H
#define CBWCBASE_H

class CBWCBase
{
public:
    virtual int SetKey(unsigned char* pKey, unsigned int nKeyLength, unsigned char& nError) = 0;
    virtual int SetState(void* pState, unsigned int nStateSize) = 0;
    virtual int GetStateSize(unsigned int& nStateSize) = 0;
    virtual int GetState(void* pState) = 0;
    virtual int Encrypt(unsigned char* pData, unsigned int nLength, unsigned char* pOutput, unsigned int& nOutputLength, unsigned char& nError) = 0;
    virtual int Encrypt(unsigned char* pData, unsigned int nLength, unsigned int& nOutputLength, unsigned char& nError) = 0;
    virtual int Decrypt(unsigned char* pData, unsigned int nLength, unsigned char* pOutput, unsigned int& nOutputLength, unsigned char& nError) = 0;
    virtual int Decrypt(unsigned char* pData, unsigned int nLength, unsigned int& nOutputLength, unsigned char& nError) = 0;
    virtual int GetEncryptedSize(unsigned int nLength, unsigned int& nEncryptedSize) = 0;
    virtual int GetDecryptedSize(unsigned int nLength, unsigned int& nDecryptedSize) = 0;
};

#endif // CBWCBASE_H
