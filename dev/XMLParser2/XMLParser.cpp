#include "XMLParser.h"
#include "XMLNodeBuilder.h"
#include "../Shared/Logging.h"
#include "../MemoryMan/MemManager.h"

using namespace ECBase;

static XML_Memory_Handling_Suite s_ParserMemorySuite = { operator new, ECReallocate, operator delete };
static XML_Memory_Handling_Suite s_NodeParserMemorySuite = { operator new, ECReallocate, operator delete };

namespace XMLParser2
{

// PC 0x008514F0
XMLParserInternal::XMLParserInternal()
{
    m_pParser = XML_ParserCreate_MM(NULL, &s_ParserMemorySuite, NULL);
}

// PC 0x00851510
XMLParserInternal::~XMLParserInternal()
{
    XML_ParserFree(m_pParser);
}

// PC 0x00851520
bool XMLParserInternal::Parse(const char* a_pData, unsigned int a_nDataSize)
{
    XML_Status eStatus = XML_Parse(m_pParser, a_pData, a_nDataSize, 1);
    if (eStatus == XML_STATUS_ERROR)
    {
        XML_Error eError = XML_GetErrorCode(m_pParser);
        int nLine = XML_GetCurrentLineNumber(m_pParser);
        ECString sMessage(L"Failed to parse XML file: ");
        sMessage += XML_ErrorString(eError);
        sMessage += L"  Line Number: ";
        sMessage += nLine;
        EC_LOG(EC::LogType_Error, L"%s", sMessage.c_str());
    }
    else if (eStatus == XML_STATUS_OK)
    {
        return true;
    }
    return false;
}

// PC 0x00851610
XML_Parser XMLParser::GetParser()
{
    return m_pInternal->m_pParser;
}

// PC 0x00851620
bool XMLParser::Parse()
{
    return m_pInternal->Parse(m_pData, m_nDataSize);
}

// PC 0x00851640
void IXMLParser::Destroy(IXMLParser* a_pParser)
{
    delete a_pParser;
}

// PC 0x00851690
XMLParser::XMLParser(const char* a_pData, unsigned int a_nDataSize)
    : m_pData(a_pData)
    , m_nDataSize(a_nDataSize)
{
    m_pInternal = new XMLParserInternal();
}

// PC 0x00851710
XMLParser::~XMLParser()
{
    delete m_pInternal;
}

// PC 0x00851740
IXMLParser* IXMLParser::Create(const char* a_pData, unsigned int a_nDataSize)
{
    return new XMLParser(a_pData, a_nDataSize);
}

}

namespace XMLParser3000
{

bool XMLParser::s_bActive;

// PC 0x00851830
void XMLParser::CharacterData(const XML_Char* a_szData, int a_nLength)
{
    XMLNodeBuilder* pBuilder = m_aBuilderStack.GetLast();
    if (pBuilder != NULL)
    {
        pBuilder->CharacterData(a_szData, a_nLength);
    }
}

// PC 0x00851850
void XMLParser::EndElement(const XML_Char* a_szName)
{
    XMLNodeBuilder* pBuilder = m_aBuilderStack.GetLast();
    if (pBuilder == NULL)
    {
        m_aBuilderStack.pop_back();
    }
    else
    {
        pBuilder->EndElement(a_szName);
        m_aBuilderStack.pop_back();
        bool bHandled = false;
        bool bDeleteBuilder = true;
        for (int i = m_aBuilderStack.GetSize() - 1; i >= 0 && !bHandled; i--)
        {
            XMLNodeBuilder* pParent = m_aBuilderStack[i];
            bool bDeleteChild = false;
            if (pParent != NULL)
            {
                bHandled = pParent->EndChildElement(a_szName, pBuilder, bDeleteChild);
            }
            else
            {
                bHandled = true;
            }
            bDeleteBuilder = bDeleteBuilder && bDeleteChild;
        }
        if (bDeleteBuilder == true)
        {
            delete pBuilder;
        }
        if (!bHandled)
        {
            ECString sMessage(L"XML file contains an orphaned node:");
            sMessage += a_szName;
            EC_LOG(EC::LogType_Error, L"%s", sMessage.c_str());
        }
    }
}

// PC 0x008519D0
void XMLCALL XMLParser::OnCharacterData(void* a_pUserData, const XML_Char* a_szData, int a_nLength)
{
    if (s_bActive)
    {
        ((XMLParser*)a_pUserData)->CharacterData(a_szData, a_nLength);
    }
}

// PC 0x008519F0
void XMLCALL XMLParser::OnEndElement(void* a_pUserData, const XML_Char* a_szName)
{
    if (s_bActive)
    {
        ((XMLParser*)a_pUserData)->EndElement(a_szName);
    }
}

// PC 0x00851A10
XMLParser::XMLParser()
{
    m_pParser = XML_ParserCreate_MM(NULL, &s_NodeParserMemorySuite, NULL);
    s_bActive = true;
}

// PC 0x00851A40
XMLParser::~XMLParser()
{
    XML_ParserFree(m_pParser);
    m_aBuilderStack.SetSize(0);
    s_bActive = false;
}

// PC 0x00851AB0
void XMLParser::StartElement(const XML_Char* a_szName, const XML_Char** a_aszAttributes)
{
    XMLAttributeMap mAttributes;
    for (int i = 0; a_aszAttributes[i] != NULL; i += 2)
    {
        EC_ASSERT(a_aszAttributes[i + 1] != NULL, L"Attribute strings are supposed to come in pairs (name, value)!");
        ECString sName(a_aszAttributes[i]);
        ECString& sValue = mAttributes[sName];
        sValue = a_aszAttributes[i + 1];
    }
    int nIndex = m_aBuilderStack.GetSize();
    XMLNodeBuilder* pChild = NULL;
    while (nIndex > 0 && pChild == NULL)
    {
        nIndex--;
        XMLNodeBuilder* pBuilder = m_aBuilderStack[nIndex];
        if (pBuilder != NULL)
        {
            pChild = pBuilder->BeginChildElement(a_szName, mAttributes);
        }
    }
    if (pChild == NULL)
    {
        ECString sMessage(L"Unknown node in the XML file:");
        sMessage += a_szName;
        EC_LOG(EC::LogType_Error, L"%s", sMessage.c_str());
    }
    m_aBuilderStack.Add(pChild);
}

// PC 0x00851CC0
void XMLCALL XMLParser::OnStartElement(void* a_pUserData, const XML_Char* a_szName, const XML_Char** a_aszAttributes)
{
    if (s_bActive)
    {
        ((XMLParser*)a_pUserData)->StartElement(a_szName, a_aszAttributes);
    }
}

// PC 0x00851CE0
bool XMLParser::Parse(const char* a_pData, unsigned int a_nDataSize, XMLNodeBuilder* a_pRootBuilder)
{
    XML_SetElementHandler(m_pParser, OnStartElement, OnEndElement);
    XML_SetCharacterDataHandler(m_pParser, OnCharacterData);
    XML_SetUserData(m_pParser, this);
    if (m_aBuilderStack.GetSize() != 0)
    {
        EC_LOG(EC::LogType_FW_Graphics, L"Parsing an XML file with nodes still on the builder stack. Has the builder been reset...?");
    }
    m_aBuilderStack.Add(a_pRootBuilder);
    XML_Status eStatus = XML_Parse(m_pParser, a_pData, a_nDataSize, 1);
    if (eStatus == XML_STATUS_OK)
    {
        return true;
    }
    if (eStatus == XML_STATUS_ERROR)
    {
        XML_Error eError = XML_GetErrorCode(m_pParser);
        int nLine = XML_GetCurrentLineNumber(m_pParser);
        ECString sMessage(L"Failed to parse XML file: ");
        sMessage += XML_ErrorString(eError);
        sMessage += L"  Line Number: ";
        sMessage += nLine;
        EC_LOG(EC::LogType_Error, L"%s", sMessage.c_str());
    }
    return false;
}

}
