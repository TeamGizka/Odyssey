#ifndef __NWCCREATUREAPPEARANCE_H__
#define __NWCCREATUREAPPEARANCE_H__

class CCAppearanceInfo
{
public:

    enum { APPEARANCE_SAFE_PROJECTILE_DUMMY = 201,
           BODY_VARIATION_B = 2, BODY_VARIATION_I = 9, BODY_VARIATION_L = 12, BODY_VARIATION_N = 14, HANDMAIDEN_BODY_VARIATION_ROBED = 2, HANDMAIDEN_ALIGNMENT_DARK = 40, APPEARANCE_HANDMAIDEN_ROBED_DARK = 669, APPEARANCE_HANDMAIDEN_ROBED_LIGHT = 454, APPEARANCE_HANDMAIDEN_DEFAULT = 638, APPEARANCE_GRAN_01 = 565 };

    enum Gender
    {
        GENDER_MALE = 0,
        GENDER_FEMALE = 1
    };
    static const unsigned char HEAD_OVERRIDE_DEFAULT = 255;
#ifndef _XBOX
#endif

    unsigned char m_nBodyVariation;
    unsigned char m_nTextureVar;

    unsigned short m_anArmorModelPart[6];
    unsigned long m_oidHeadItem;

    unsigned long m_bUseBodyVariation;
    unsigned short m_nAppearance;
    unsigned char m_nHead;
    unsigned char m_nGender;
    unsigned char m_nHeadVariation;
    unsigned char m_nColorSkin;
    unsigned char m_nColorHair;
    unsigned char m_nColorTattoo1;
    unsigned char m_nColorTattoo2;
    unsigned char m_nTail;
    unsigned char m_nWing;
    float m_fPersonalSpace;
    float m_fDefaultHeight;
    short m_nAlignment;
    unsigned long m_bUseBackupHead;
    unsigned char m_nHeadOverride;

    BOOL m_bGroundTilt;
};

class CCAppearanceInfo;
class CAurObject;
class CExoString;
class CResRef;
class CSWCCreature;

class CSWCCreatureAppearance : public CCAppearanceInfo
{
public:
    CSWCCreatureAppearance(CSWCCreature* pCreature);

    ~CSWCCreatureAppearance();

    BOOL CreateHead(unsigned char nType, CCAppearanceInfo* pAppearance);
    char GetGenderChar();
    unsigned char GetAnimType(const CExoString& sModelType);
    int RequestSimple(CCAppearanceInfo* pAppearance);
    int RequestHeadAppearance(CCAppearanceInfo* pAppearance);
    int RequestTailAppearance(CCAppearanceInfo* pAppearance);
    int RequestWingAppearance(CCAppearanceInfo* pAppearance);
    float GetHeight();
    CAurObject* GetCameraFollowPart();
    int GetFollowingBody();
    void GetPartVariations(unsigned char* pVariations, unsigned char nPart);
    int GetArmourClass();
    float GetHeadHeightOffset();
    float GetCameraOffset();
    float GetRunLooksAwfulRate();
    void GetBTypeModelAndTextureResRef(CCAppearanceInfo* pAppearance,
                                       CResRef* pModel, CResRef* pTexture);
    void ForceAnimate();
    BOOL CreateHeadAppearance(CCAppearanceInfo* pAppearance);
    BOOL CreateTailAppearance(CCAppearanceInfo* pAppearance);
    BOOL CreateTail(unsigned char nType, CCAppearanceInfo* pAppearance);
    BOOL CreateWingAppearance(CCAppearanceInfo* pAppearance);
    BOOL CreateWing(unsigned char nType, CCAppearanceInfo* pAppearance);
    int RequestBType(CCAppearanceInfo* pAppearance);
    BOOL CreateBTypeBody(unsigned char nType, CCAppearanceInfo* pAppearance);
    void SetAppearanceAlignment(short nAlignment);
    BOOL CreateSimple(unsigned char nType, CCAppearanceInfo* pAppearance);
    int RequestBodyAppearance(CCAppearanceInfo* pAppearance);
    BOOL CreateBodyAppearance(CCAppearanceInfo* pAppearance);

    CSWCCreature* m_pCreature;
    unsigned long m_bHeadDirty;
    unsigned long m_bTailDirty;
    unsigned long m_bWingDirty;
    unsigned long m_bBodyDirty;
    unsigned long m_bAlignmentDirty;
    unsigned long m_bTextureDirty;

    float m_fDriveAcceleration;
    float m_fDriveMaxSpeed;
    float m_fDriveAnimWalk;
    float m_fDriveAnimRun;
    unsigned long m_bForceAnimate;
};

#endif
