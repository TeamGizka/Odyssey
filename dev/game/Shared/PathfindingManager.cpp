#include "PathfindingManager.h"

namespace Pathfinding
{

PathfindingManager* PathfindingManager::s_pPathfindingManager = NULL;

// PC 0x00A454D0
PathfindingManager* PathfindingManager::GetInstance()
{
    if (s_pPathfindingManager == NULL)
    {
        s_pPathfindingManager = new PathfindingManager();
    }
    return s_pPathfindingManager;
}

// PC 0x00A45540
void PathfindingManager::DestroyInstance()
{
    if (s_pPathfindingManager != NULL)
    {
        delete s_pPathfindingManager;
        s_pPathfindingManager = NULL;
    }
}

} // namespace Pathfinding
