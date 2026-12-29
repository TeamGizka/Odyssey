#ifndef _MGOBJECT_H_
#define _MGOBJECT_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurlist.h"
#include "../exosound/exosound.h"
#include "../Warriors/cdtree.h"

class CAurObject;
class CAurPart;
class CMGProjectile;
class StringCallBack;

// More damage than any object of the mini-game takes
#define MG_DESTROY_DAMAGE               0x40000000

///////////////////////////////////////////////////////////////////////////////
//  The states of a minigame object
///////////////////////////////////////////////////////////////////////////////

#define MGOBJECT_STATE_INACTIVE         0
#define MGOBJECT_STATE_SPAWNING         1
#define MGOBJECT_STATE_ACTIVE           2
#define MGOBJECT_STATE_DYING            3
#define MGOBJECT_STATE_INVULNERABLE     4

#define MGOBJECT_INDESTRUCTIBLE         -1

enum CMGWeaponId
{
    MG_WEAPON_PRIMARY = 0,
    MG_WEAPON_SECONDARY = 1
};

enum CMGElement
{
    MG_ELEMENT_NONE = 0,
    MG_ELEMENT_BODY = 1,
    MG_ELEMENT_MIND = 2,
    MG_ELEMENT_SPIRIT = 3
};

typedef int CMGWeaponDef;

///////////////////////////////////////////////////////////////////////////////
//  CMGObject
//
//  Every object of the flying mini-game: a model, its collision tree, its
//  damage and its weapon hooks (212 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGObject
{
public:
    CMGObject();
    virtual ~CMGObject();

    virtual void Update(float fDeltaTime);
    // PC 0x006816F0
    virtual bool IsInvulnerable() { return m_nState == MGOBJECT_STATE_INVULNERABLE; }
    virtual bool IsProjectile() { return false; }
    virtual bool IsPlayerShip() { return false; }
    virtual bool IsShield() { return false; }
    virtual CMGObject* GetNext() = 0;
    virtual void Activate();
    virtual void Deactivate();
    virtual bool TakeDamage(int nDamage);

    int Spawn(char* sModel, Vector& vPosition, float fSpeed, int nMaxDamage, int nHitDamage, int nTeam, CMGElement eElement);
    CMGProjectile* Fire(CMGWeaponDef nWeapon, CMGWeaponId eWeaponId, int nHook);
    Vector& GetWeaponHook(CMGWeaponId eWeaponId, int nHook);
    Vector GetPosition();
    bool IsOnScreen();
    bool InRange(CMGObject* pOther);
    BOOL Collides(CMGObject* pOther)
    {
        CCdTree* pOtherTree = pOther->m_pCdTree;

        return m_pCdTree->AttackViciously(*pOtherTree, 0.0f);
    }
    // PC 0x00681650
    void SetPosition(Vector& vPosition) { m_pModel->SetPosition(vPosition); }
    // PC 0x00681560
    bool IsAlive()
    {
        return m_nState == MGOBJECT_STATE_SPAWNING || m_nState == MGOBJECT_STATE_ACTIVE ||
               m_nState == MGOBJECT_STATE_INVULNERABLE;
    }

    static int EnumPrimWeapHooks(CAurPart* pPart);
    static int EnumSecWeapHooks(CAurPart* pPart);
    static int CompAurPart(const void* pFirst, const void* pSecond);
    static void DoneSpawn(CAurObject* pObject, char* sEvent, void* pData, void* pUserData);
    static void DoneDie(CAurObject* pObject, char* sEvent, void* pData, void* pUserData);
    static void DoneExplode(CAurObject*, char*, void*, void*);
    static char* m_sElementNames[4];
    int m_nState;                           // +4
    float m_fSpeed;                         // +8
    float m_fRadius;                        // +12
    CAurObject* m_pModel;                   // +16
    CResRef m_cResRef;                      // +20
    bool m_bOwnsModel;                      // +36
    bool m_bOnScreen;                       // +37
    int m_nFlashTime;                       // +40
    CCdTree* m_pCdTree;                     // +44
    int m_nDamage;                          // +48
    int m_nMaxDamage;                       // +52
    StringCallBack* m_pDoneDieCallBack;     // +56
    StringCallBack* m_pDoneSpawnCallBack;   // +60
    Vector m_vVelocity;                     // +64
    int m_nHitDamage;                       // +76
    int m_nTeam;                            // +80
    List<CAurPart*> m_lstPrimWeapHooks;     // +84
    List<CAurPart*> m_lstSecWeapHooks;      // +96
    char* m_sDeathSound;                    // +108
    CSoundCue m_cSoundCue;                  // +112
    int m_nDamageLevel;                     // +204
    CMGElement m_eElement;                  // +208
};

#endif
