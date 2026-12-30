#include <string.h>
#include <malloc.h>
#include "aurdxpool.h"
#include "aurrenderdx.h"

AurDirectX::RequestPoolManager* AurDirectX::RequestPoolManager::g_pRequestPoolManager = NULL;
List<sPoolLock> g_listPoolLock;

static int FindPoolLock(unsigned long nPool)
{
    for (int i = 0; i < g_listPoolLock.GetSize(); i++)
    {
        if (g_listPoolLock[i].m_nPool == nPool)
        {
            return i;
        }
    }
    return -1;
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
    m_pVertexBufferDescs = NULL;
    m_pIndexBufferDescs = NULL;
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

// PC 0x0063D9D0
AurDirectX::RequestPoolManager::~RequestPoolManager()
{
    g_listPoolLock.SetSize(0);
    m_lstFreeVertexPools.SetSize(0);
    if (m_ppVertexPools != 0)
    {
        delete[] m_ppVertexPools;
        m_ppVertexPools = 0;
    }
    if (m_pnVertexPoolSizes != 0)
    {
        delete[] m_pnVertexPoolSizes;
        m_pnVertexPoolSizes = 0;
    }
    if (m_ppVertexPoolData != 0)
    {
        delete[] m_ppVertexPoolData;
        m_ppVertexPoolData = 0;
    }
    m_lstFreeIndexPools.SetSize(0);
    if (m_ppIndexPools != 0)
    {
        delete[] m_ppIndexPools;
        m_ppIndexPools = 0;
    }
    if (m_pnIndexPoolSizes != 0)
    {
        delete[] m_pnIndexPoolSizes;
        m_pnIndexPoolSizes = 0;
    }
    if (m_pnMinIndex != 0)
    {
        delete[] m_pnMinIndex;
        m_pnMinIndex = 0;
    }
    if (m_pnNumVertices != 0)
    {
        delete[] m_pnNumVertices;
        m_pnNumVertices = 0;
    }
    if (m_ppIndexPoolData != 0)
    {
        delete[] m_ppIndexPoolData;
        m_ppIndexPoolData = 0;
    }
}

// PC 0x0063DBD0
AurDirectX::RequestPoolManager* AurDirectX::RequestPoolManager::GetRef()
{
    if (g_pRequestPoolManager == NULL)
    {
        g_pRequestPoolManager = new RequestPoolManager;
    }
    return g_pRequestPoolManager;
}

// PC 0x0063DC40
unsigned long AurDirectX::RequestPoolManager::RequestVertexPool(unsigned long nSize, unsigned long nUsage, unsigned long nFVF,
                                                                unsigned long* pnPool, IDirect3DDevice9* pDevice)
{
    if (nSize == 0)
    {
        *pnPool = AUR_POOL_NONE;
        return AUR_POOL_NONE;
    }
    totalvertexpool += nSize;
    totalvertexpool4k += (nSize + POOL_PAGE_ROUNDING) & POOL_PAGE_MASK;

    IDirect3DVertexBuffer9* pBuffer;
    if (nUsage & POOL_NO_DEVICE_BUFFER)
    {
        pBuffer = NULL;
    }
    else
    {
        unsigned long nD3DUsage = D3DUsageConvert(nUsage | POOL_COLOR);
        if (FAILED(pDevice->CreateVertexBuffer(nSize, nD3DUsage, nFVF, D3DPOOL_DEFAULT, &pBuffer, 0)))
        {
            *pnPool = AUR_POOL_NONE;
            return AUR_POOL_NONE;
        }
    }
    if (m_lstFreeVertexPools.GetSize() > 0)
    {
        unsigned long nPool = m_lstFreeVertexPools[m_lstFreeVertexPools.GetSize() - 1];
        m_ppVertexPools[nPool] = pBuffer;
        m_ppVertexPoolData[nPool] = (unsigned char*)_aligned_malloc(nSize, 16);
        *pnPool = nPool | AUR_POOL_VERTEX_FLAG;
        m_pnVertexPoolSizes[nPool] = nSize;
        m_lstFreeVertexPools.DelIndex(m_lstFreeVertexPools.GetSize() - 1);
        return *pnPool;
    }

    for (unsigned int i = 1; i < m_nMaxVertexPools; i++)
    {
        m_lstFreeVertexPools.Add(m_nMaxVertexPools + i);
    }

    unsigned int* pSizes = new unsigned int[m_nMaxVertexPools * 2];
    memset(pSizes, 0, m_nMaxVertexPools * 2 * sizeof(unsigned int));
    memcpy(pSizes, m_pnVertexPoolSizes, m_nMaxVertexPools * sizeof(unsigned int));
    delete[] m_pnVertexPoolSizes;
    m_pnVertexPoolSizes = pSizes;
    m_pnVertexPoolSizes[m_nMaxVertexPools] = nSize;

    IDirect3DVertexBuffer9** ppPools = new IDirect3DVertexBuffer9*[m_nMaxVertexPools * 2];
    memset(ppPools, 0, m_nMaxVertexPools * 2 * sizeof(IDirect3DVertexBuffer9*));
    memcpy(ppPools, m_ppVertexPools, m_nMaxVertexPools * sizeof(IDirect3DVertexBuffer9*));
    delete[] m_ppVertexPools;
    m_ppVertexPools = ppPools;
    m_ppVertexPools[m_nMaxVertexPools] = pBuffer;

    unsigned char** ppData = new unsigned char*[m_nMaxVertexPools * 2];
    memset(ppData, 0, m_nMaxVertexPools * 2 * sizeof(unsigned char*));
    memcpy(ppData, m_ppVertexPoolData, m_nMaxVertexPools * sizeof(unsigned char*));
    delete[] m_ppVertexPoolData;
    m_ppVertexPoolData = ppData;
    m_ppVertexPoolData[m_nMaxVertexPools] = (unsigned char*)_aligned_malloc(nSize, 16);

    *pnPool = m_nMaxVertexPools | AUR_POOL_VERTEX_FLAG;
    m_nMaxVertexPools *= 2;
    return *pnPool;
}

// PC 0x0063DEA0
unsigned long AurDirectX::RequestPoolManager::RequestIndexPool(unsigned long nSize, unsigned long nUsage, D3DFORMAT nFormat,
                                                               unsigned long* pnPool, IDirect3DDevice9* pDevice)
{
    if (nSize == 0)
    {
        *pnPool = AUR_POOL_NONE;
        return AUR_POOL_NONE;
    }
    totalindexpool += nSize;
    totalindexpool4 += (nSize + POOL_INDEX_ROUNDING) & POOL_INDEX_ROUND_MASK;

    IDirect3DIndexBuffer9* pBuffer;
    if (nUsage & POOL_NO_DEVICE_BUFFER)
    {
        pBuffer = NULL;
    }
    else
    {
        unsigned long nD3DUsage = D3DUsageConvert(nUsage | POOL_COLOR);
        if (FAILED(pDevice->CreateIndexBuffer(nSize, nD3DUsage, nFormat, D3DPOOL_DEFAULT, &pBuffer, 0)))
        {
            *pnPool = AUR_POOL_NONE;
            return AUR_POOL_NONE;
        }
    }
    if (m_lstFreeIndexPools.GetSize() > 0)
    {
        unsigned long nPool = m_lstFreeIndexPools[m_lstFreeIndexPools.GetSize() - 1];
        m_lstFreeIndexPools.DelIndex(m_lstFreeIndexPools.GetSize() - 1);
        m_ppIndexPools[nPool] = pBuffer;
        m_pnIndexPoolSizes[nPool] = nSize;
        m_pnMinIndex[nPool] = 0;
        m_pnNumVertices[nPool] = 0;
        m_ppIndexPoolData[nPool] = (unsigned short*)new unsigned char[nSize];
        *pnPool = nPool;
        return nPool;
    }

    for (unsigned int i = 1; i < m_nMaxIndexPools; i++)
    {
        m_lstFreeIndexPools.Add(m_nMaxIndexPools + i);
    }

    IDirect3DIndexBuffer9** ppPools = new IDirect3DIndexBuffer9*[m_nMaxIndexPools * 2];
    memset(ppPools, 0, m_nMaxIndexPools * 2 * sizeof(IDirect3DIndexBuffer9*));
    memcpy(ppPools, m_ppIndexPools, m_nMaxIndexPools * sizeof(IDirect3DIndexBuffer9*));
    delete[] m_ppIndexPools;
    m_ppIndexPools = ppPools;
    m_ppIndexPools[m_nMaxIndexPools] = pBuffer;

    unsigned int* pSizes = new unsigned int[m_nMaxIndexPools * 2];
    memset(pSizes, 0, m_nMaxIndexPools * 2 * sizeof(unsigned int));
    memcpy(pSizes, m_pnIndexPoolSizes, m_nMaxIndexPools * sizeof(unsigned int));
    delete[] m_pnIndexPoolSizes;
    m_pnIndexPoolSizes = pSizes;
    m_pnIndexPoolSizes[m_nMaxIndexPools] = nSize;

    unsigned int* pMinIndex = new unsigned int[m_nMaxIndexPools * 2];
    memset(pMinIndex, 0, m_nMaxIndexPools * 2 * sizeof(unsigned int));
    memcpy(pMinIndex, m_pnMinIndex, m_nMaxIndexPools * sizeof(unsigned int));
    delete[] m_pnMinIndex;
    m_pnMinIndex = pMinIndex;

    unsigned int* pNumVertices = new unsigned int[m_nMaxIndexPools * 2];
    memset(pNumVertices, 0, m_nMaxIndexPools * 2 * sizeof(unsigned int));
    memcpy(pNumVertices, m_pnNumVertices, m_nMaxIndexPools * sizeof(unsigned int));
    delete[] m_pnNumVertices;
    m_pnNumVertices = pNumVertices;

    unsigned short** ppData = new unsigned short*[m_nMaxIndexPools * 2];
    memset(ppData, 0, m_nMaxIndexPools * 2 * sizeof(unsigned short*));
    memcpy(ppData, m_ppIndexPoolData, m_nMaxIndexPools * sizeof(unsigned short*));
    delete[] m_ppIndexPoolData;
    m_ppIndexPoolData = ppData;
    m_ppIndexPoolData[m_nMaxIndexPools] = (unsigned short*)new unsigned char[nSize];

    *pnPool = m_nMaxIndexPools;
    m_nMaxIndexPools *= 2;
    return *pnPool;
}

// PC 0x0063E1B0
void* AurDirectX::RequestPoolManager::LockPool(unsigned long nPool, unsigned long nOffset, unsigned long nSize, unsigned long nFlags)
{
    if (nPool == AUR_POOL_NONE)
    {
        return NULL;
    }
    if (nPool & AUR_POOL_VERTEX_FLAG)
    {
        unsigned long nVertexPool = nPool & ~AUR_POOL_VERTEX_FLAG;
        if (m_ppVertexPools[nVertexPool] != NULL)
        {
            sPoolLock lock;
            lock.m_nPool = nPool;
            lock.m_nFlags = nFlags;
            lock.m_nOffset = nOffset;
            if (nSize == 0)
            {
                lock.m_nSize = m_pnVertexPoolSizes[nVertexPool];
            }
            else
            {
                lock.m_nSize = nSize;
            }
            g_listPoolLock.Add(lock);
        }
        return m_ppVertexPoolData[nVertexPool] + nOffset;
    }
    if (m_ppIndexPools[nPool] != NULL)
    {
        sPoolLock lock;
        lock.m_nPool = nPool;
        lock.m_nFlags = nFlags;
        lock.m_nOffset = nOffset;
        if (nSize == 0)
        {
            lock.m_nSize = m_pnIndexPoolSizes[nPool];
        }
        else
        {
            lock.m_nSize = nSize;
        }
        g_listPoolLock.Add(lock);
    }
    return (unsigned char*)m_ppIndexPoolData[nPool] + nOffset;
}

// PC 0x0063CEC0
IDirect3DVertexBuffer9* AurDirectX::RequestPoolManager::GetPool(unsigned long nPool)
{
    if (nPool == AUR_POOL_NONE)
    {
        return NULL;
    }
    if (nPool & AUR_POOL_VERTEX_FLAG)
    {
        return m_ppVertexPools[nPool & ~AUR_POOL_VERTEX_FLAG];
    }
    return (IDirect3DVertexBuffer9*)m_ppIndexPools[nPool];
}

// PC 0x0063E280
void AurDirectX::RequestPoolManager::DeletePool(unsigned long nPool)
{
    if (nPool == AUR_POOL_NONE)
    {
        return;
    }
    int nLock = -1;
    for (int i = 0; i < g_listPoolLock.GetSize(); i++)
    {
        if (g_listPoolLock[i].m_nPool == nPool)
        {
            nLock = i;
            break;
        }
    }
    if (nLock >= 0)
    {
        g_listPoolLock.DelIndex(nLock);
    }
    if (nPool & AUR_POOL_VERTEX_FLAG)
    {
        unsigned long nVertexPool = nPool & ~AUR_POOL_VERTEX_FLAG;
        D3DRender::cm_lpd3dDevice->SetStreamSource(0, NULL, 0, 0);
        D3DRender::cm_lpd3dDevice->SetStreamSource(1, NULL, 0, 0);
        D3DRender::cm_lpd3dDevice->SetStreamSource(2, NULL, 0, 0);
        if (m_ppVertexPoolData[nVertexPool] != NULL)
        {
            _aligned_free(m_ppVertexPoolData[nVertexPool]);
            m_ppVertexPoolData[nVertexPool] = NULL;
        }
        if (m_ppVertexPools[nVertexPool] != NULL)
        {
            m_ppVertexPools[nVertexPool]->Release();
            m_ppVertexPools[nVertexPool] = NULL;
        }
        totalvertexpool -= m_pnVertexPoolSizes[nVertexPool];
        totalvertexpool4k -= (m_pnVertexPoolSizes[nVertexPool] + POOL_PAGE_ROUNDING) & POOL_PAGE_MASK;
        m_pnVertexPoolSizes[nVertexPool] = 0;
        m_lstFreeVertexPools.Add(nVertexPool);
    }
    else
    {
        D3DRender::cm_lpd3dDevice->SetIndices(NULL);
        if (m_ppIndexPools[nPool] != NULL)
        {
            m_ppIndexPools[nPool]->Release();
            m_ppIndexPools[nPool] = NULL;
        }
        if (m_ppIndexPoolData[nPool] != NULL)
        {
            delete[] m_ppIndexPoolData[nPool];
            m_ppIndexPoolData[nPool] = NULL;
        }
        m_pnMinIndex[nPool] = 0;
        m_pnNumVertices[nPool] = 0;
        totalindexpool -= m_pnIndexPoolSizes[nPool];
        totalindexpool4 -= (m_pnIndexPoolSizes[nPool] + POOL_INDEX_ROUNDING) & POOL_INDEX_ROUND_MASK;
        m_pnIndexPoolSizes[nPool] = 0;
        m_lstFreeIndexPools.Add(nPool);
    }
}

// PC 0x0063D620
void AurDirectX::RequestPoolManager::UnlockPool(unsigned long nPool)
{
    int nLock = FindPoolLock(nPool);
    if (nPool != AUR_POOL_NONE && nLock >= 0)
    {
        sPoolLock& lock = g_listPoolLock[nLock];
        if (!(lock.m_nFlags & D3DLOCK_READONLY))
        {
            if (nPool & AUR_POOL_VERTEX_FLAG)
            {
                void* pData;
                unsigned long nVertexPool = nPool & ~AUR_POOL_VERTEX_FLAG;
                m_ppVertexPools[nVertexPool]->Lock(lock.m_nOffset, lock.m_nSize, &pData, lock.m_nFlags);
                memcpy(pData, m_ppVertexPoolData[nVertexPool] + lock.m_nOffset, lock.m_nSize);
                m_ppVertexPools[nVertexPool]->Unlock();
            }
            else
            {
                void* pData;
                m_ppIndexPools[nPool]->Lock(lock.m_nOffset, lock.m_nSize, &pData, lock.m_nFlags);
                memcpy(pData, (unsigned char*)m_ppIndexPoolData[nPool] + lock.m_nOffset, lock.m_nSize);
                m_ppIndexPools[nPool]->Unlock();
                FindMinMaxIndex(nPool);
            }
        }
        g_listPoolLock.DelIndex(nLock);
    }
}

// PC 0x0063CEF0
bool AurDirectX::RequestPoolManager::ResizePool(unsigned long nPool, unsigned long nSize, IDirect3DDevice9* pDevice)
{
    if (nPool == AUR_POOL_NONE)
    {
        return true;
    }
    if (nPool & AUR_POOL_VERTEX_FLAG)
    {
        unsigned long nVertexPool = nPool & ~AUR_POOL_VERTEX_FLAG;
        IDirect3DVertexBuffer9* pNewBuffer = 0;
        unsigned int nCopy = m_pnVertexPoolSizes[nVertexPool] < nSize ? m_pnVertexPoolSizes[nVertexPool] : nSize;
        if (m_ppVertexPools[nVertexPool] != NULL)
        {
            IDirect3DVertexBuffer9* pOldBuffer = m_ppVertexPools[nVertexPool];
            D3DVERTEXBUFFER_DESC desc;
            memset(&desc, 0, sizeof(desc));
            pOldBuffer->GetDesc(&desc);
            if (FAILED(pDevice->CreateVertexBuffer(nSize, desc.Usage, desc.FVF, desc.Pool, &pNewBuffer, 0)))
            {
                return false;
            }
            void* pDest;
            pNewBuffer->Lock(0, 0, &pDest, 0);
            memcpy(pDest, m_ppVertexPoolData[nVertexPool], nCopy);
            pNewBuffer->Unlock();
            pOldBuffer->Release();
        }
        unsigned char* pData = (unsigned char*)_aligned_malloc(nSize, 16);
        memcpy(pData, m_ppVertexPoolData[nVertexPool], nCopy);
        _aligned_free(m_ppVertexPoolData[nVertexPool]);
        m_ppVertexPoolData[nVertexPool] = pData;
        m_ppVertexPools[nVertexPool] = pNewBuffer;
        m_pnVertexPoolSizes[nVertexPool] = nSize;
        return true;
    }
    unsigned int nCopy = m_pnIndexPoolSizes[nPool] < nSize ? m_pnIndexPoolSizes[nPool] : nSize;
    if (m_ppIndexPools[nPool] != NULL)
    {
        IDirect3DIndexBuffer9* pOldBuffer = m_ppIndexPools[nPool];
        IDirect3DIndexBuffer9* pNewBuffer;
        D3DINDEXBUFFER_DESC desc;
        pOldBuffer->GetDesc(&desc);
        if (FAILED(pDevice->CreateIndexBuffer(nSize, desc.Usage, D3DFMT_INDEX16, desc.Pool, &pNewBuffer, 0)))
        {
            return false;
        }
        void* pDest;
        pNewBuffer->Lock(0, 0, &pDest, 0);
        memcpy(pDest, m_ppIndexPoolData[nPool], nCopy);
        pNewBuffer->Unlock();
        pOldBuffer->Release();
        m_ppIndexPools[nPool] = pNewBuffer;
        m_pnIndexPoolSizes[nPool] = nSize;
    }
    unsigned short* pData = (unsigned short*)new unsigned char[nSize];
    memcpy(pData, m_ppIndexPoolData[nPool], nCopy);
    delete[] m_ppIndexPoolData[nPool];
    m_ppIndexPoolData[nPool] = pData;
    return true;
}

// PC 0x0063D150
void AurDirectX::RequestPoolManager::ShutdownPool()
{
    unsigned int i;
    for (i = 0; i < m_nMaxVertexPools; i++)
    {
        if (m_ppVertexPools[i] != NULL)
        {
            m_ppVertexPools[i]->Release();
            m_ppVertexPools[i] = NULL;
        }
        if (m_ppVertexPoolData[i] != NULL)
        {
            _aligned_free(m_ppVertexPoolData[i]);
            m_ppVertexPoolData[i] = NULL;
        }
    }
    for (i = 0; i < m_nMaxIndexPools; i++)
    {
        if (m_ppIndexPools[i] != NULL)
        {
            m_ppIndexPools[i]->Release();
            m_ppIndexPools[i] = NULL;
        }
        if (m_ppIndexPoolData[i] != NULL)
        {
            delete[] m_ppIndexPoolData[i];
            m_ppIndexPoolData[i] = NULL;
        }
    }
}

// PC 0x0063D200
unsigned int AurDirectX::RequestPoolManager::GetPoolSize(unsigned long nPool)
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

// PC 0x0063D230
void AurDirectX::RequestPoolManager::BackUpBuffers()
{
    m_pVertexBufferDescs = new D3DVERTEXBUFFER_DESC[m_nMaxVertexPools];
    memset(m_pVertexBufferDescs, 0, m_nMaxVertexPools * sizeof(D3DVERTEXBUFFER_DESC));
    m_pIndexBufferDescs = new D3DINDEXBUFFER_DESC[m_nMaxIndexPools];
    memset(m_pIndexBufferDescs, 0, m_nMaxIndexPools * sizeof(D3DINDEXBUFFER_DESC));
    unsigned int i;
    for (i = 0; i < m_nMaxVertexPools; i++)
    {
        if (m_ppVertexPools[i] != NULL)
        {
            m_ppVertexPools[i]->GetDesc(&m_pVertexBufferDescs[i]);
            if (m_ppVertexPools[i] != NULL)
            {
                m_ppVertexPools[i]->Release();
                m_ppVertexPools[i] = NULL;
            }
        }
    }
    for (i = 0; i < m_nMaxIndexPools; i++)
    {
        if (m_ppIndexPools[i] != NULL)
        {
            m_ppIndexPools[i]->GetDesc(&m_pIndexBufferDescs[i]);
            if (m_ppIndexPools[i] != NULL)
            {
                m_ppIndexPools[i]->Release();
                m_ppIndexPools[i] = NULL;
            }
        }
    }
}

// PC 0x0063D340
void AurDirectX::RequestPoolManager::RestoreBuffers()
{
    IDirect3DDevice9* pDevice = D3DRender::cm_lpd3dDevice;
    IDirect3DVertexBuffer9* pVertexBuffer;
    IDirect3DIndexBuffer9* pIndexBuffer;
    void* pDest;
    if (m_pVertexBufferDescs != NULL)
    {
        unsigned int i;
        for (i = 0; i < m_nMaxVertexPools; i++)
        {
            if (m_pVertexBufferDescs[i].Size > 0)
            {
                pDevice->CreateVertexBuffer(m_pnVertexPoolSizes[i], m_pVertexBufferDescs[i].Usage, m_pVertexBufferDescs[i].FVF, m_pVertexBufferDescs[i].Pool, &pVertexBuffer, NULL);
                pVertexBuffer->Lock(0, 0, &pDest, 0);
                memcpy(pDest, m_ppVertexPoolData[i], m_pnVertexPoolSizes[i]);
                pVertexBuffer->Unlock();
                m_ppVertexPools[i] = pVertexBuffer;
            }
        }
        for (i = 0; i < m_nMaxIndexPools; i++)
        {
            if (m_pIndexBufferDescs[i].Size > 0)
            {
                pDevice->CreateIndexBuffer(m_pnIndexPoolSizes[i], m_pIndexBufferDescs[i].Usage, m_pIndexBufferDescs[i].Format, m_pIndexBufferDescs[i].Pool, &pIndexBuffer, NULL);
                pIndexBuffer->Lock(0, 0, &pDest, 0);
                memcpy(pDest, m_ppIndexPoolData[i], m_pnIndexPoolSizes[i]);
                pIndexBuffer->Unlock();
                m_ppIndexPools[i] = pIndexBuffer;
            }
        }
        if (m_pVertexBufferDescs != NULL)
        {
            delete[] m_pVertexBufferDescs;
            m_pVertexBufferDescs = NULL;
        }
        if (m_pIndexBufferDescs != NULL)
        {
            delete[] m_pIndexBufferDescs;
            m_pIndexBufferDescs = NULL;
        }
    }
}

// PC 0x0063D4D0
void AurDirectX::RequestPoolManager::FindMinMaxIndex(unsigned long nPool)
{
    unsigned short* pIndices = m_ppIndexPoolData[nPool];
    unsigned short nMaxIndex = 0;
    unsigned short nMinIndex = 0xFFFF;
    unsigned int nIndices = m_pnIndexPoolSizes[nPool] / sizeof(unsigned short);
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
