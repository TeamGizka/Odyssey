#include "XMLBuilderBase.h"
#include "XMLNodeBuilder.h"
#include "../Shared/Logging.h"

using namespace ECBase;

namespace XMLParser2
{

// PC 0x008523F0
static void XMLCALL OnStartElement(void* a_pUserData, const XML_Char* a_szName, const XML_Char** a_aszAttributes)
{
    ((IBuilder*)a_pUserData)->StartElement(a_szName, a_aszAttributes);
}

static void XMLCALL OnEndElement(void* a_pUserData, const XML_Char* a_szName)
{
    ((IBuilder*)a_pUserData)->EndElement(a_szName);
}

static void XMLCALL OnCharacterData(void* a_pUserData, const XML_Char* a_szData, int a_nLength)
{
    ((IBuilder*)a_pUserData)->CharacterData(a_szData, a_nLength);
}

// PC 0x00852410
void XMLBuilderBase::EndElement(const XML_Char* a_szName)
{
    EndElement(ECString(a_szName));
}

// PC 0x00852480
XMLBuilderBase::XMLBuilderBase(IXMLParser* a_pParser)
{
    if (a_pParser != NULL)
    {
        m_pParser = a_pParser->GetParser();
        XML_ParserReset(m_pParser, NULL);
        XML_SetUserData(m_pParser, this);
        XML_SetElementHandler(m_pParser, OnStartElement, OnEndElement);
        XML_SetCharacterDataHandler(m_pParser, OnCharacterData);
    }
    else
    {
        m_pParser = NULL;
    }
}

// PC 0x00852530
void XMLBuilderBase::CharacterData(const XML_Char* a_szData, int a_nLength)
{
    ECStringStream Stream;
    Stream.Reset(ECString(a_szData, a_nLength));
    CharacterData(Stream);
}

// PC 0x008525E0
void XMLBuilderBase::StartElement(const XML_Char* a_szName, const XML_Char** a_aszAttributes)
{
    XMLAttributeMap mAttributes;
    for (int i = 0; a_aszAttributes[i] != NULL; i += 2)
    {
        EC_ASSERT(a_aszAttributes[i + 1] != NULL, L"Attribute strings are supposed to come in pairs (name, value)!");
        ECString sName(a_aszAttributes[i]);
        ECString& sValue = mAttributes[sName];
        sValue = a_aszAttributes[i + 1];
    }
    StartElement(ECString(a_szName), mAttributes);
}

}

namespace XMLParser3000
{

// PC 0x00852730
XMLNodeBuilder::XMLNodeBuilder()
{
}

// PC 0x00852750
void XMLNodeBuilder::CharacterData(const XML_Char* a_szData, int a_nLength)
{
    unsigned int nLength = m_CharacterData.m_nLength + a_nLength;
    if (m_CharacterData.m_nCapacity < nLength + 1)
    {
        unsigned int nCapacity = nLength * 2;
        wchar_t* pszData = new wchar_t[nCapacity];
        m_CharacterData.m_nCapacity = nCapacity;
        if (m_CharacterData.m_pszData != NULL)
        {
            memcpy(pszData, m_CharacterData.m_pszData, m_CharacterData.m_nLength * sizeof(wchar_t));
            delete[] m_CharacterData.m_pszData;
        }
        m_CharacterData.m_pszData = pszData;
    }
    memcpy(m_CharacterData.m_pszData + m_CharacterData.m_nLength, a_szData, a_nLength * sizeof(wchar_t));
    m_CharacterData.m_nLength += a_nLength;
    m_CharacterData.m_pszData[m_CharacterData.m_nLength] = 0;
}

// PC 0x008527E0
bool XMLNodeBuilder::EndChildElement(const XML_Char* a_szName, XMLNodeBuilder* a_pChild, bool& a_bDeleteChild)
{
    a_bDeleteChild = true;
    return false;
}

// PC 0x008527F0
XMLCharacterData::~XMLCharacterData()
{
    m_nCapacity = 0;
    m_nLength = 0;
    delete[] m_pszData;
    m_pszData = NULL;
}

// PC 0x00852820
XMLNodeBuilder::~XMLNodeBuilder()
{
}

}
