#ifndef _CTUTORIAL_H_
#define _CTUTORIAL_H_

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../exosound/exosound.h"

class CResGFF;
class CResStruct;
class CObjectId;

///////////////////////////////////////////////////////////////////////////////
//  CTutorial
//
//  The tutorials of the game: which were shown, how often, and how each
//  kind is shown.
///////////////////////////////////////////////////////////////////////////////

#define TUTORIAL_TYPE_MASK      0xFF000000
#define TUTORIAL_ID_MASK        0x00FFFFFF

// The speaker of the tutorial lines in the conversation history
#define TUTORIAL_SPEAKER_STRREF     72269

enum eTutorial
{
    TUTORIAL_NONE               = 0x01000000,
    TUTORIAL_MOVE               = 0x02000000,
    TUTORIAL_FOCUS              = 0x03000000,
    TUTORIAL_TARGET_SWITCH      = 0x04000000,
    TUTORIAL_EVADE              = 0x05000000,
    TUTORIAL_STYLE_SWITCH       = 0x06000000,
    TUTORIAL_STYLE_DEMON        = 0x07000000,
    TUTORIAL_GUI                = 0x08000000,
    TUTORIAL_GENERAL_TEXT       = 0x09000000,
    TUTORIAL_BUTTON_A           = 0x0A000000,
    TUTORIAL_BUTTON_B           = 0x0B000000,
    TUTORIAL_BUTTON_X           = 0x0C000000,
    TUTORIAL_BUTTON_Y           = 0x0D000000,
    TUTORIAL_BUTTON_AX          = 0x0E000000,
    TUTORIAL_BUTTON_AB          = 0x0F000000,
    TUTORIAL_BUTTON_DPAD        = 0x10000000,
    TUTORIAL_GENERAL_TEXT2      = 0x11000000,
    TUTORIAL_BUTTON_BLACK       = 0x12000000,
    TUTORIAL_BUTTON_WHITE       = 0x13000000,
    TUTORIAL_BUTTON_BACK        = 0x14000000,
    TUTORIAL_BUTTON_START       = 0x15000000,
    TUTORIAL_TEXT               = 0x16000000
};

#define TUTORIAL_SHOW_ALWAYS    1000000

class CTutorialStorage
{
public:
    CTutorialStorage()
    {
        m_nID = TUTORIAL_NONE;
        m_nCount = 0;
    }

    unsigned int m_nID;                     // +0
    int m_nCount;                           // +4
};

class CTutorial
{
public:
    CTutorial();

    void ShowTutorial_Image(CExoString sImage);
    void ShowTutorial_GUI(unsigned long nStrRef);
    void ShowTutorial_General_Text(unsigned long nStrRef);
    void ShowTutorial_ImageText(CExoString sImage, unsigned long nStrRef);
    void ShowTutorial_TwoImageText(CExoString sImage1, CExoString sImage2, unsigned long nStrRef);
    int BinarySearch(unsigned long nID, int nLow, int nHigh);
    void Save(CResGFF* pGFF, CResStruct* pStruct);
    int AddToList(unsigned long nID, bool bSorted);
    void ShowTutorial_Move(unsigned long nStrRef);
    BOOL Load(CResGFF* pGFF, CResStruct* pStruct);
    static void Clean();
    void ShowByType(unsigned long nTutorial);
    int GetNumberTimesShown(unsigned long nTutorial, int* pnIndex);
    BOOL ShouldShowTutorial(unsigned long nTutorial, int* pnIndex);
    BOOL ShowTutorial(eTutorial nType, unsigned long nID, const CExoString& sConversation, const CObjectId& oidSpeaker);
    void ShowTutorialForce(eTutorial nType, unsigned long nID);
    void ClearTutorialsOfType(eTutorial);
    int GetIndexOfTutorial(unsigned long);
    void ShowTutorial_FocusMode(unsigned long);

    static CExoArrayList<CTutorialStorage*> m_Storage;

    CSoundCue m_cSoundCue;                  // +0
};

#endif
