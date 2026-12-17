#ifndef TEXTUREMANAGER_H
#define TEXTUREMANAGER_H

#include "../../Shared/BaseClasses/ECString.h"

namespace TexManager
{

class TextureManager
{
public:
    static void ReloadTextureData(void* a_pTexture, void* a_pData, unsigned int a_nSize);

    static const ECBase::ECString s_sDDSExtension;
};

}

#endif // TEXTUREMANAGER_H
