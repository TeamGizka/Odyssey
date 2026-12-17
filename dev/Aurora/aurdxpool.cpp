#include <string.h>
#include <malloc.h>
#include "aurdxpool.h"

AurDirectX::RequestPoolManager* AurDirectX::RequestPoolManager::g_pRequestPoolManager = 0;
List<sPoolLock> g_listPoolLock;

// PC 0x0063CEC0
IDirect3DVertexBuffer9* AurDirectX::RequestPoolManager::GetPool(unsigned int nPool)
{
    if (nPool == AUR_POOL_NONE)
    {
        return 0;
    }
    if (nPool & AUR_POOL_VERTEX_FLAG)
    {
        return m_ppVertexPools[nPool & ~AUR_POOL_VERTEX_FLAG];
    }
    return (IDirect3DVertexBuffer9*)m_ppIndexPools[nPool];
}

// TODO 0x0063CEF0 AurDirectX::RequestPoolManager::ResizePool(unsigned int, unsigned int, IDirect3DDevice9*)

// PC 0x0063D150
void AurDirectX::RequestPoolManager::ShutdownPool()
{
    unsigned int i;
    for (i = 0; i < m_nMaxVertexPools; i++)
    {
        if (m_ppVertexPools[i] != 0)
        {
            m_ppVertexPools[i]->Release();
            m_ppVertexPools[i] = 0;
        }
        if (m_ppVertexPoolData[i] != 0)
        {
            _aligned_free(m_ppVertexPoolData[i]);
            m_ppVertexPoolData[i] = 0;
        }
    }
    for (i = 0; i < m_nMaxIndexPools; i++)
    {
        if (m_ppIndexPools[i] != 0)
        {
            m_ppIndexPools[i]->Release();
            m_ppIndexPools[i] = 0;
        }
        if (m_ppIndexPoolData[i] != 0)
        {
            delete[] m_ppIndexPoolData[i];
            m_ppIndexPoolData[i] = 0;
        }
    }
}

// PC 0x0063D200
unsigned int AurDirectX::RequestPoolManager::GetPoolSize(unsigned int nPool)
{
    if (nPool == AUR_POOL_NONE)
    {
        return 0;
    }
    if (nPool & AUR_POOL_VERTEX_FLAG)
    {
        return m_pnVertexPoolSizes[nPool & ~AUR_POOL_VERTEX_FLAG];
    }
    return m_pnIndexPoolSizes[nPool];
}

// TODO 0x0063D230 AurDirectX::RequestPoolManager::BackUpBuffers()
// TODO 0x0063D340 AurDirectX::RequestPoolManager::RestoreBuffers()

// PC 0x0063D4D0
void AurDirectX::RequestPoolManager::FindMinMaxIndex(unsigned int nPool)
{
    unsigned short* pIndices = m_ppIndexPoolData[nPool];
    unsigned int nIndices = m_pnIndexPoolSizes[nPool] / sizeof(unsigned short);
    unsigned short nMinIndex = 0xFFFF;
    unsigned short nMaxIndex = 0;
    for (unsigned int i = 0; i < nIndices; i++)
    {
        if (nMinIndex > pIndices[i])
        {
            nMinIndex = pIndices[i];
        }
        if (nMaxIndex < pIndices[i])
        {
            nMaxIndex = pIndices[i];
        }
    }
    m_pnMinIndex[nPool] = nMinIndex;
    m_pnNumVertices[nPool] = nMaxIndex - nMinIndex + 1;
}

// PC 0x0063D620
void AurDirectX::RequestPoolManager::UnlockPool(unsigned int nPool)
{
    int nLock = -1;
    for (int i = 0; i < g_listPoolLock.m_nCount; i++)
    {
        if (g_listPoolLock[i].m_nPool == nPool)
        {
            nLock = i;
            break;
        }
    }
    if (nPool != AUR_POOL_NONE && nLock >= 0)
    {
        sPoolLock& lock = g_listPoolLock[nLock];
        if (!(lock.m_nFlags & D3DLOCK_READONLY))
        {
            void* pData;
            if (nPool & AUR_POOL_VERTEX_FLAG)
            {
                unsigned int nVertexPool = nPool & ~AUR_POOL_VERTEX_FLAG;
                m_ppVertexPools[nVertexPool]->Lock(lock.m_nOffset, lock.m_nSize, &pData, lock.m_nFlags);
                memcpy(pData, m_ppVertexPoolData[nVertexPool] + lock.m_nOffset, lock.m_nSize);
                m_ppVertexPools[nVertexPool]->Unlock();
            }
            else
            {
                m_ppIndexPools[nPool]->Lock(lock.m_nOffset, lock.m_nSize, &pData, lock.m_nFlags);
                memcpy(pData, (unsigned char*)m_ppIndexPoolData[nPool] + lock.m_nOffset, lock.m_nSize);
                m_ppIndexPools[nPool]->Unlock();
                FindMinMaxIndex(nPool);
            }
        }
        g_listPoolLock.DelIndex(nLock);
    }
}

// PC 0x0063D780
AurDirectX::RequestPoolManager::RequestPoolManager()
{
    g_listPoolLock.allocate(4);
    g_listPoolLock.m_nCount = 0;
    unsigned int i;
    m_nMaxVertexPools = AUR_MAX_POOLS;
    m_lstFreeVertexPools.SetSize(AUR_MAX_POOLS);
    for (i = 0; i < AUR_MAX_POOLS; i++)
    {
        m_lstFreeVertexPools[i] = i;
    }
    m_nMaxIndexPools = AUR_MAX_POOLS;
    m_lstFreeIndexPools.SetSize(AUR_MAX_POOLS);
    for (i = 0; i < AUR_MAX_POOLS; i++)
    {
        m_lstFreeIndexPools[i] = i;
    }
    m_pReserved48 = 0;
    m_pReserved4C = 0;
    m_ppVertexPools = new IDirect3DVertexBuffer9*[m_nMaxVertexPools];
    memset(m_ppVertexPools, 0, m_nMaxVertexPools * sizeof(IDirect3DVertexBuffer9*));
    m_pnVertexPoolSizes = new unsigned int[m_nMaxVertexPools];
    memset(m_pnVertexPoolSizes, 0, m_nMaxVertexPools * sizeof(unsigned int));
    m_ppVertexPoolData = new unsigned char*[m_nMaxVertexPools];
    memset(m_ppVertexPoolData, 0, m_nMaxVertexPools * sizeof(unsigned char*));
    m_ppIndexPools = new IDirect3DIndexBuffer9*[m_nMaxIndexPools];
    memset(m_ppIndexPools, 0, m_nMaxIndexPools * sizeof(IDirect3DIndexBuffer9*));
    m_pnIndexPoolSizes = new unsigned int[m_nMaxIndexPools];
    memset(m_pnIndexPoolSizes, 0, m_nMaxIndexPools * sizeof(unsigned int));
    m_pnMinIndex = new unsigned int[m_nMaxIndexPools];
    memset(m_pnMinIndex, 0, m_nMaxIndexPools * sizeof(unsigned int));
    m_pnNumVertices = new unsigned int[m_nMaxIndexPools];
    memset(m_pnNumVertices, 0, m_nMaxIndexPools * sizeof(unsigned int));
    m_ppIndexPoolData = new unsigned short*[m_nMaxIndexPools];
    memset(m_ppIndexPoolData, 0, m_nMaxIndexPools * sizeof(unsigned short*));
}

// TODO 0x0063D9D0 AurDirectX::RequestPoolManager::~RequestPoolManager()

// PC 0x0063DBD0
AurDirectX::RequestPoolManager* AurDirectX::RequestPoolManager::GetRef()
{
    if (g_pRequestPoolManager == 0)
    {
        g_pRequestPoolManager = new RequestPoolManager;
    }
    return g_pRequestPoolManager;
}

// TODO 0x0063DC40 AurDirectX::RequestPoolManager::RequestVertexPool(unsigned int, unsigned int, unsigned int, unsigned int*, IDirect3DDevice9*)
// TODO 0x0063DEA0 AurDirectX::RequestPoolManager::RequestIndexPool(unsigned int, unsigned int, D3DFORMAT, unsigned int*, IDirect3DDevice9*)
// PC 0x0063E1B0
void* AurDirectX::RequestPoolManager::LockPool(unsigned int nPool, unsigned int nOffset, unsigned int nSize, unsigned int nFlags)
{
    if (nPool == AUR_POOL_NONE)
    {
        return 0;
    }
    if (nPool & AUR_POOL_VERTEX_FLAG)
    {
        if (m_ppVertexPools[nPool & ~AUR_POOL_VERTEX_FLAG] != 0)
        {
            sPoolLock lock;
            lock.m_nPool = nPool;
            lock.m_nFlags = nFlags;
            lock.m_nOffset = nOffset;
            lock.m_nSize = nSize;
            if (nSize == 0)
            {
                lock.m_nSize = m_pnVertexPoolSizes[nPool & ~AUR_POOL_VERTEX_FLAG];
            }
            g_listPoolLock.Add(lock);
        }
        return m_ppVertexPoolData[nPool & ~AUR_POOL_VERTEX_FLAG] + nOffset;
    }
    if (m_ppIndexPools[nPool] != 0)
    {
        sPoolLock lock;
        lock.m_nPool = nPool;
        lock.m_nFlags = nFlags;
        lock.m_nOffset = nOffset;
        lock.m_nSize = nSize;
        if (nSize == 0)
        {
            lock.m_nSize = m_pnIndexPoolSizes[nPool];
        }
        g_listPoolLock.Add(lock);
    }
    return (unsigned char*)m_ppIndexPoolData[nPool] + nOffset;
}
// TODO 0x0063E280 AurDirectX::RequestPoolManager::DeletePool(unsigned int)
