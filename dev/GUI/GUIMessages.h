#ifndef GUIMESSAGES_H
#define GUIMESSAGES_H

#include "../include/Message.h"

namespace GUI
{

class ForceInventoryRefreshMessage : public Messages::Message
{
public:
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
};

}

#endif // GUIMESSAGES_H
