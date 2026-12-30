#ifndef _CWARTLKTABLE_H_
#define _CWARTLKTABLE_H_

#include "exobase.h"
#include "exotlktable.h"

class CGameObject;

///////////////////////////////////////////////////////////////////////////////
//  CWarTlkTable
//
//  The game's talk table: the tokens of the game, for the object that speaks.
///////////////////////////////////////////////////////////////////////////////

class CWarTlkTable : public CTlkTable
{
public:
    CWarTlkTable(CIniParser& iniFile) : CTlkTable(iniFile) {} virtual void GetTokenValue(const CTlkTableToken& cTlkTableToken, CExoString& sToken);
    virtual unsigned int GetGameVersion();
    virtual BOOL GetCombatStatus();
    virtual const char* GetAreaName();
    virtual unsigned int GetAreaId();
    virtual int GetInputClass();
    unsigned char GetObjectGender();

    CGameObject* m_pObject;                 // +80
    BOOL m_bUseObject;                       // +84
    BOOL m_bRemoveActions;                  // +88
};

#endif
