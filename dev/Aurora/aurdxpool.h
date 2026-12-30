#ifndef AURDXPOOL_H
#define AURDXPOOL_H

#include <d3d9.h>
#include "aurlist.h"

// A pool number with this bit set names a vertex pool, without it an index pool.
#define AUR_POOL_VERTEX_FLAG 0x80000000
#define AUR_POOL_NONE 0xFFFFFFFF
#define AUR_MAX_POOLS 50

extern int totalvertexpool;
extern int totalvertexpool4k;
extern int totalindexpool;
extern int totalindexpool4;

struct sPoolLock
{
    unsigned long m_nPool;
    unsigned int m_nFlags;
    unsigned int m_nOffset;
    unsigned int m_nSize;
};

extern List<sPoolLock> g_listPoolLock;

namespace AurDirectX
{
unsigned long D3DUsageConvert(unsigned long nUsage);
unsigned long D3DFormatConvert(unsigned long nFormat);
unsigned long D3DLockModeConvert(unsigned long nLockMode);

class RequestPoolManager
{
public:

    enum PoolUsage
    {
        POOL_DYNAMIC = 0x02,
        POOL_NPATCHES = 0x08,
        POOL_COLOR = 0x40,
        POOL_NO_DEVICE_BUFFER = 0x80
    };

    enum
    {
        POOL_PAGE_ROUNDING = 4095,
        POOL_PAGE_MASK = 0xFFFFF000,
        POOL_INDEX_ROUNDING = 3,
        POOL_INDEX_ROUND_MASK = 0xFFFFFFFC
    };
    RequestPoolManager();
    ~RequestPoolManager();

    static RequestPoolManager* GetRef();

    IDirect3DVertexBuffer9* GetPool(unsigned long nPool);
    bool ResizePool(unsigned long nPool, unsigned long nSize, IDirect3DDevice9* pDevice);
    void ShutdownPool();
    unsigned int GetPoolSize(unsigned long nPool);
    void BackUpBuffers();
    void RestoreBuffers();
    void FindMinMaxIndex(unsigned long nPool);
    void UnlockPool(unsigned long nPool);
    unsigned long RequestVertexPool(unsigned long nSize, unsigned long nUsage, unsigned long nFVF,
                                    unsigned long* pnPool, IDirect3DDevice9* pDevice);
    unsigned long RequestIndexPool(unsigned long nSize, unsigned long nUsage, D3DFORMAT nFormat,
                                   unsigned long* pnPool, IDirect3DDevice9* pDevice);
    void* LockPool(unsigned long nPool, unsigned long nOffset, unsigned long nSize, unsigned long nFlags);
    void DeletePool(unsigned long nPool);

    static RequestPoolManager* g_pRequestPoolManager;

    unsigned int m_nMaxVertexPools;
    List<int> m_lstFreeVertexPools;
    IDirect3DVertexBuffer9** m_ppVertexPools;
    int m_nUsedVertexPools;
    unsigned int* m_pnVertexPoolSizes;
    unsigned char** m_ppVertexPoolData;
    unsigned int m_nMaxIndexPools;
    List<int> m_lstFreeIndexPools;
    IDirect3DIndexBuffer9** m_ppIndexPools;
    int m_nUsedIndexPools;
    unsigned int* m_pnIndexPoolSizes;
    unsigned int* m_pnMinIndex;
    unsigned int* m_pnNumVertices;
    unsigned short** m_ppIndexPoolData;
    D3DVERTEXBUFFER_DESC* m_pVertexBufferDescs;
    D3DINDEXBUFFER_DESC* m_pIndexBufferDescs;
};
}

#endif
