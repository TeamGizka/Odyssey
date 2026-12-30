#ifndef NODEATTACHSYSTEM_H
#define NODEATTACHSYSTEM_H

#include "../Shared/Math/Vector.h"

class CCCreature;

namespace GraphicsStructures
{
class ObjectNode;
}

#define NODE_ATTACH_INSTANT_SPEED 99.0f
#define NODE_ATTACH_DETACH_SPEED -10.0f

class NodeAttachSystem
{
public:
    struct AttachInfo
    {
        AttachInfo()
            : m_pAttachedTo(NULL)
            , m_pAttachNode(NULL)
            , m_pRootNode(NULL)
            , m_fAttachSpeed(0.0f)
            , m_bInstantAttach(false)
            , m_bUseNodeRotation(false)
            , m_fAttachScaling(1.0f)
        {
        }

        CCCreature*                     m_pAttachedTo;
        GraphicsStructures::ObjectNode* m_pAttachNode;
        GraphicsStructures::ObjectNode* m_pRootNode;
        float                           m_fAttachSpeed;
        bool                            m_bInstantAttach;
        bool                            m_bUseNodeRotation;
        float                           m_fAttachScaling;
    };

    NodeAttachSystem(CCCreature* a_pBaseCreature);
    ~NodeAttachSystem();

    AttachInfo* GetAttachInfo();
    void SetAttachScaling(float a_fScaling);
    void UpdateAttachScaling(int a_n2DA, int a_nRowId, unsigned int a_oidAttachTo);
    void SetAttachSpeed(float a_fSpeed);
    void FindAttachNodes();
    void Detach();
    void RefreshAttachNodes();
    BOOL IsDetached();
    bool IsAttached() const;
    void AttachToTarget(bool a_bUseNodeRotation);
    void DetachAttachedCreature();

    unsigned int m_oidAttachTo;
    unsigned int m_oidAttachedCreature;
    CCCreature*  m_pBaseCreature;
    AttachInfo*  m_pAttachInfo;
};

#endif // NODEATTACHSYSTEM_H
