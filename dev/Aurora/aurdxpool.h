#ifndef AURDXPOOL_H
#define AURDXPOOL_H

#include <d3d9.h>
#include "aurlist.h"

// A pool number with this bit set names a vertex pool, without it an index pool.
#define AUR_POOL_VERTEX_FLAG 0x80000000
#define AUR_POOL_NONE 0xFFFFFFFF
#define AUR_MAX_POOLS 50

struct sPoolLock
{
    unsigned int m_nPool;
    unsigned int m_nFlags;
    unsigned int m_nOffset;
    unsigned int m_nSize;
};

extern List<sPoolLock> g_listPoolLock;

namespace AurDirectX
{
class RequestPoolManager
{
public:
    RequestPoolManager();
    ~RequestPoolManager();

    static RequestPoolManager* GetRef();

    IDirect3DVertexBuffer9* GetPool(unsigned int nPool);
    bool ResizePool(unsigned int nPool, unsigned int nSize, IDirect3DDevice9* pDevice);
    void ShutdownPool();
    unsigned int GetPoolSize(unsigned int nPool);
    void BackUpBuffers();
    void RestoreBuffers();
    void FindMinMaxIndex(unsigned int nPool);
    void UnlockPool(unsigned int nPool);
    int RequestVertexPool(unsigned int nSize, unsigned int nUsage, unsigned int nFVF,
                          unsigned int* pnPool, IDirect3DDevice9* pDevice);
    int RequestIndexPool(unsigned int nSize, unsigned int nUsage, D3DFORMAT nFormat,
                         unsigned int* pnPool, IDirect3DDevice9* pDevice);
    void* LockPool(unsigned int nPool, unsigned int nOffset, unsigned int nSize, unsigned int nFlags);
    void DeletePool(unsigned int nPool);

    static RequestPoolManager* g_pRequestPoolManager;

    unsigned int m_nMaxVertexPools;
    List<int> m_lstFreeVertexPools;
    IDirect3DVertexBuffer9** m_ppVertexPools;
    int m_nReserved14;
    unsigned int* m_pnVertexPoolSizes;
    unsigned char** m_ppVertexPoolData;
    unsigned int m_nMaxIndexPools;
    List<int> m_lstFreeIndexPools;
    IDirect3DIndexBuffer9** m_ppIndexPools;
    int m_nReserved34;
    unsigned int* m_pnIndexPoolSizes;
    unsigned int* m_pnMinIndex;
    unsigned int* m_pnNumVertices;
    unsigned short** m_ppIndexPoolData;
    void* m_pReserved48;
    void* m_pReserved4C;
};
}

#endif
