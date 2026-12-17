#ifndef EXONETEXTBUFFER_H
#define EXONETEXTBUFFER_H

#include "Synchronization/CriticalSection.h"
#include "../include/exonet.h"

class CExoNetFrameBuffer
{
public:
    enum
    {
        INVALID_FRAME = 0xFF,
        SUB_BUFFERS = 64
    };

    CExoNetFrameBuffer();
    ~CExoNetFrameBuffer() throw();

    unsigned char GetUnusedFrame();
    unsigned char GetUsedFrame();
    unsigned long GetRefCount(unsigned char nFrame);
    unsigned long ChangeRefCount(unsigned char nFrame, int nChange);
    unsigned char* GetFramePointer(unsigned char nFrame);
    BOOL GetFrameData(unsigned char nFrame, unsigned char** pData, unsigned long* pSize, unsigned long* pConnectionId,
                      unsigned char* pNextFrame);
    BOOL SetFrameData(unsigned char nFrame, unsigned char* pData, unsigned long nSize, unsigned long nConnectionId,
                      unsigned long nProtocol);

    unsigned char m_nFirstUnusedFrame;
    unsigned char m_nUsedFrames;
    unsigned long m_aConnectionId[SUB_BUFFERS];
    unsigned long m_aRefCount[SUB_BUFFERS];
    unsigned long m_aFrameSize[SUB_BUFFERS];
    unsigned char* m_pFrameData;
};

class CExoNetExtendableBuffer
{
public:
    enum
    {
        INVALID_FRAME = 0xFFFF,
        FRAME_BUFFERS = 256
    };

    CExoNetExtendableBuffer();
    ~CExoNetExtendableBuffer();

    BOOL LockExtBufferInstance();
    BOOL UnlockExtBufferInstance();
    unsigned short GetFirstUsedFrame(BOOL bAlreadyLocked);
    unsigned short GetUnusedFrame(BOOL bAlreadyLocked);
    BOOL SetFrameData(unsigned short nFrame, unsigned char* pData, unsigned long nSize, unsigned long nConnectionId,
                      unsigned long nProtocol, BOOL bAlreadyLocked);
    BOOL GetFrameData(unsigned short nFrame, unsigned char** pData, unsigned long* pSize, unsigned long* pConnectionId,
                      unsigned short* pNextFrame, BOOL bAlreadyLocked);
    unsigned char* GetFramePointer(unsigned short nFrame, BOOL bAlreadyLocked);
    unsigned long ChangeFrameReference(unsigned short nFrame, int nChange, BOOL bAlreadyLocked);

    unsigned short m_nFirstUsedFrame;
    unsigned long m_nCurrentFrameBuffer;
    unsigned long m_nCurrentFrames;
    unsigned long m_nMaximumFrames;
    unsigned long m_nCurrentFrameBuffers;
    unsigned long m_nMaximumFrameBuffers;
    CExoNetFrameBuffer* m_pFrameBuffers[FRAME_BUFFERS];
    Multithreading::CriticalSection m_cCriticalSection;
};

#endif
