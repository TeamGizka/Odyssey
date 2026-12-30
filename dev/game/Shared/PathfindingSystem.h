#ifndef PATHFINDINGSYSTEM_H
#define PATHFINDINGSYSTEM_H

#include <stddef.h>

class ITimer;

namespace Pathfinding
{

class PathfindingSystem
{
public:
    PathfindingSystem();
    ~PathfindingSystem();

protected:
    void* m_pAreaMaps;
    unsigned char m_aMapAbstraction[0xDC];
    ITimer* m_pTimer;
};

} // namespace Pathfinding

#endif // PATHFINDINGSYSTEM_H
