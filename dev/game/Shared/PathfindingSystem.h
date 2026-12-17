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
    // the map abstraction object built at +4; its class is written with the constructor at 0x00A46590
    unsigned char m_aMapAbstraction[0xDC];
    ITimer* m_pTimer;
};

} // namespace Pathfinding

#endif // PATHFINDINGSYSTEM_H
