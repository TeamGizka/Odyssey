#include "Lti/RenderSystem.h"

// PC 0x0064E060
int AurPixelShadersAvailable()
{
    static int returnval = -1;

    if (returnval == -1)
    {
        returnval = RenderSystem::pCurDev->m_cCaps.PixelShaderVersion >= 1;
    }

    return returnval;
}
