#ifndef XMLPARSER_H
#define XMLPARSER_H

#define XML_STATIC
#define XML_UNICODE_WCHAR_T
#include "../../3rdparty/expat-1.95.7/lib/expat.h"
#include "../Shared/BaseClasses/ECHashMap.h"

typedef ECBase::ECHashMap<ECBase::ECString, ECBase::ECString> XMLAttributeMap;

namespace XMLParser2
{

class IXMLParser
{
public:
    IXMLParser()
    {
    }
    virtual ~IXMLParser()
    {
    }

    virtual bool Parse() = 0;
    virtual XML_Parser GetParser() = 0;

    static IXMLParser* Create(const char* a_pData, unsigned int a_nDataSize);
    static void Destroy(IXMLParser* a_pParser);
};

class XMLParserInternal
{
public:
    XMLParserInternal();
    ~XMLParserInternal();

    bool Parse(const char* a_pData, unsigned int a_nDataSize);

    XML_Parser m_pParser;
};

class XMLParser : public IXMLParser
{
public:
    XMLParser(const char* a_pData, unsigned int a_nDataSize);
    virtual ~XMLParser();

    virtual bool Parse();
    virtual XML_Parser GetParser();

private:
    XMLParserInternal* m_pInternal;
    const char*        m_pData;
    unsigned int       m_nDataSize;
};

}

namespace XMLParser3000
{

class XMLNodeBuilder;

class XMLParser
{
public:
    XMLParser();
    ~XMLParser();

    bool Parse(const char* a_pData, unsigned int a_nDataSize, XMLNodeBuilder* a_pRootBuilder);

private:
    void StartElement(const XML_Char* a_szName, const XML_Char** a_aszAttributes);
    void EndElement(const XML_Char* a_szName);
    void CharacterData(const XML_Char* a_szData, int a_nLength);

    static void XMLCALL OnStartElement(void* a_pUserData, const XML_Char* a_szName, const XML_Char** a_aszAttributes);
    static void XMLCALL OnEndElement(void* a_pUserData, const XML_Char* a_szName);
    static void XMLCALL OnCharacterData(void* a_pUserData, const XML_Char* a_szData, int a_nLength);

    static bool s_bActive;

    XML_Parser                             m_pParser;
    ECBase::ECDynArray<XMLNodeBuilder*>    m_aBuilderStack;
};

}

#endif // XMLPARSER_H
