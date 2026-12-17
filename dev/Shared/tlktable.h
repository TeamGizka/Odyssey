#ifndef TLKTABLE_H
#define TLKTABLE_H

#include "BaseClasses/ECString.h"
#include "BaseClasses/ECDynArray.h"
#include "Messages/Observable.h"
#include "../include/Message.h"
#include "../include/GFFReader.h"
#include "WorldDatabase/ResourceProxy.h"

enum
{
    TLK_TALK_STRING_LIST = 19001,
    TLK_TALK_STRING_ID = 19002,
    TLK_TALK_STRING = 19003
};

class RimLoadedMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
    virtual Messages::MessageType* GetType() const;

    ECBase::ECString m_sRimName;
};

class RimUnloadedMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
    virtual Messages::MessageType* GetType() const;

    ECBase::ECString m_sRimName;
};

class CTlkFile
{
public:
    CTlkFile(ECBase::ECString sFileName);

    const wchar_t* GetString(unsigned int nStrRef) const;

    GFFReader        m_Reader;
    ECBase::ECString m_sFileName;
};

class CTlkTable : public Messages::MessageObserver
{
public:
    enum
    {
        GENDER_MALE = 0,
        GENDER_FEMALE = 1
    };

    struct STlkFileEntry
    {
        CTlkFile*     m_pFile;
        ResourceProxy m_Resource;
        bool          m_bFeminine;
    };

    CTlkTable();
    CTlkTable(const CTlkTable& a_Other);
    virtual ~CTlkTable();

    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::MessageObserver::GetStaticType());
        return &s_Type;
    }

    virtual Messages::MessageType* GetType() const;
    virtual Messages::MessageReceiver* Clone() const;
    virtual void RegisterType();
    virtual void RegisterMessageHandlers();

    bool HandleMessage(const RimLoadedMessage& a_Message);
    bool HandleMessage(const RimUnloadedMessage& a_Message);

    CTlkFile* OpenRimFile(ECBase::ECString sRimName);
    bool OpenFile(const ECBase::ECString& sFileName);
    bool OpenFile(const ECBase::ECString& sFileName, const ECBase::ECString& sLanguage, bool bFeminine);
    bool CloseFile(const ECBase::ECString& sFileName);
    void SetGender(unsigned char nGender);

    bool Fetch(unsigned int nStrRef, ECBase::ECString& sResult, unsigned char nGender)
    {
        m_nCurGender = nGender;
        return FetchInternal(nStrRef, sResult, false);
    }
    bool FetchInternal(unsigned int nStrRef, ECBase::ECString& sResult, bool bParseTokens);

    unsigned char                     m_nCurGender;
    int                               m_nLanguage;
    ECBase::ECDynArray<STlkFileEntry> m_aFiles;
};

extern CTlkTable* g_pTlkTable;

#endif // TLKTABLE_H
