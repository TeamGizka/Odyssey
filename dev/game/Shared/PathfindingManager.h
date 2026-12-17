#ifndef PATHFINDINGMANAGER_H
#define PATHFINDINGMANAGER_H

#include "PathfindingSystem.h"

namespace Pathfinding
{

class PathfindingManager : public PathfindingSystem
{
public:
    static PathfindingManager* GetInstance();
    static void DestroyInstance();

private:
    static PathfindingManager* s_pPathfindingManager;
};

} // namespace Pathfinding

#endif // PATHFINDINGMANAGER_H
