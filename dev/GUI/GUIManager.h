#ifndef GUIMANAGER_H
#define GUIMANAGER_H

#include "../include/Message.h"
#include "../SmartData/SmartObject.h"

namespace GUI
{

class GUIManager : public SmartData::SmartObject
{
public:
    static GUIManager* GetInstance();
};

}

#endif // GUIMANAGER_H
