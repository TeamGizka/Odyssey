#ifndef AURVERTEXPROG_H
#define AURVERTEXPROG_H

class VertexProgram
{
public:
    static void SetCacheDirty();
    static void EnableCache(bool bEnable);
    static void EnableNullShader();
};

#endif
