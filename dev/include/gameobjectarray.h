#ifndef GAMEOBJECTARRAY_H
#define GAMEOBJECTARRAY_H

class CGameObject;

class GameObjectArray
{
public:
    int GetGameObject(unsigned int nId, CGameObject** ppObject);
    int AddGameObject(unsigned int nId, CGameObject* pObject);
    int DeleteGameObject(unsigned int nId);
    static unsigned int AddObject(unsigned int nId, CGameObject* pObject);
    static void RemoveObject(unsigned int nId);
    static void DeleteObject(unsigned int nId, bool bDelete);
};

#endif // GAMEOBJECTARRAY_H
