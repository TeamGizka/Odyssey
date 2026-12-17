#ifndef FLOATYMANAGER_H
#define FLOATYMANAGER_H

#include "../Shared/BaseClasses/ECString.h"

class CCObject;
class Floaty;

class FloatyManager
{
public:
    static FloatyManager* GetInstance();

    void SetPlotIcon(CCObject* pObject, const ECBase::ECString& sIcon);
    Floaty* CreateFloaty(CCObject* pObject, int nFloatyType);
    void RemoveFloaty(Floaty* pFloaty);
};

#endif // FLOATYMANAGER_H
