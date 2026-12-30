#ifndef FONT_H
#define FONT_H

#include "IGraphicsInterface.h"

namespace GraphicsStructures
{

class Font : public Graphics::IFont
{
public:
    virtual ~Font();

    virtual void RenderText(const ECBase::ECString& a_sText, int a_nX, int a_nY, unsigned int a_nColor);
    virtual void BeginRender();
    virtual void EndRender(int a_nPass);
    virtual void SetTextureCoordinates(const float* a_pfCoordinates);
    virtual void SetSpacing(int a_nSpacing);
    virtual bool SetSize(int a_nSize);
};

}

#endif // FONT_H
