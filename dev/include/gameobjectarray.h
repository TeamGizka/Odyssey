#ifndef GAMEOBJECTARRAY_H
#define GAMEOBJECTARRAY_H

class CGameObject;

class GameObjectArray
{
public:
    unsigned char GetGameObject(unsigned int nId, CGameObject** ppObject);
    int AddGameObject(unsigned int nId, CGameObject* pObject);
    int DeleteGameObject(unsigned int nId);
    unsigned int AddObject(unsigned int nId, CGameObject* pObject);
    static void RemoveObject(unsigned int nId);
    static void DeleteObject(unsigned int nId, bool bDelete);

    static const unsigned char SUCCESS;
    static const unsigned char BAD_ID;
    static const unsigned long INVALIDOBJID;
};

#endif // GAMEOBJECTARRAY_H
