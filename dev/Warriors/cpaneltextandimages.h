#ifndef _CPANELTEXTANDIMAGES_H_
#define _CPANELTEXTANDIMAGES_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelTextAndImages
//
//  A panel with a text and the images of the buttons it names.
///////////////////////////////////////////////////////////////////////////////

class CPanelTextAndImages : public CGuiPanel
{
public:
    void SetText(CExoString sText, int bCenter);
};

#endif
