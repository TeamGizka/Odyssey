#ifndef FONTBUILDERXML2_H
#define FONTBUILDERXML2_H

#include "../XMLParser2/XMLBuilderBase.h"
#include "../Shared/BaseClasses/ECDynArray.h"

namespace GraphicsStructures
{

class Font;

class FontBuilderXML2 : public XMLParser2::IBuilder
{
public:
    enum
    {
        TEXTURE_COORDINATE_COUNT    = 512,
        MIN_CHARACTER_DATA_CAPACITY = 4096
    };

    FontBuilderXML2(XMLParser2::IXMLParser* a_pParser, Font* a_pFont);
    virtual ~FontBuilderXML2();

    virtual void StartElement(const XML_Char* a_szName, const XML_Char** a_aszAttributes);
    virtual void EndElement(const XML_Char* a_szName);
    virtual void CharacterData(const XML_Char* a_szData, int a_nLength);
    virtual void ParseAttributes(const XML_Char** a_aszAttributes);
    virtual Font* DetachFont();

protected:
    Font*                                m_pFont;
    ECBase::ECDynArray<ECBase::ECString> m_aTagList;
    bool                                 m_bFinished;
    float                                m_afTextureCoordinates[TEXTURE_COORDINATE_COUNT];
    wchar_t*                             m_szCharacterData;
    unsigned int                         m_nCharacterDataLength;
    unsigned int                         m_nCharacterDataCapacity;
    bool                                 m_bInMeta;
    XML_Parser                           m_pParser;
};

}

#endif // FONTBUILDERXML2_H
