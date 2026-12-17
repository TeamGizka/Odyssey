#ifndef AURDXPOOL_H
#define AURDXPOOL_H

#include <d3d9.h>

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

    int m_anReserved[20];
};
}

#endif
