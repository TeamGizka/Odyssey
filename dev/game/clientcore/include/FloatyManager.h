#ifndef FLOATYMANAGER_H
#define FLOATYMANAGER_H

#include "../Shared/BaseClasses/ECString.h"

class CCObject;

class FloatyManager
{
public:
    static FloatyManager* GetInstance();

    void SetPlotIcon(CCObject* pObject, const ECBase::ECString& sIcon);
};

#endif // FLOATYMANAGER_H
