#include "SimpleXMLBuilder.h"
#include <ctype.h>
#include "../Shared/BaseClasses/FileAccess.h"
#include "../Shared/WorldDatabase/WorldDatabase.h"
#include "../Shared/Logging.h"

using namespace ECBase;
using namespace ECFileAccess;

namespace XMLParser2
{

// PC 0x00851E00
int CompareNoCase(const ECString& a_sFirst, const ECString& a_sSecond)
{
    if (a_sFirst.size() != a_sSecond.size())
    {
        return -1;
    }
    ECString::const_iterator itFirst = a_sFirst.begin();
    ECString::const_iterator itSecond = a_sSecond.begin();
    if (a_sFirst.size() != a_sSecond.size())
    {
        return -1;
    }
    while (itFirst != a_sFirst.end() && itSecond != a_sSecond.end())
    {
        if (toupper(*itFirst) != toupper(*itSecond))
        {
            return -1;
        }
        ++itFirst;
        ++itSecond;
    }
    return 0;
}

// PC 0x00852030
SimpleXMLBuilderHelper::~SimpleXMLBuilderHelper()
{
    if (m_pData != NULL)
    {
        delete[] m_pData;
        m_pData = NULL;
    }
}

// PC 0x00852060
bool SimpleXMLBuilderHelper::Parse()
{
    if (m_pXMLParser != NULL && m_pXMLParser->Parse())
    {
        return true;
    }
    return false;
}

// PC 0x00852080
SimpleXMLBuilderHelper::SimpleXMLBuilderHelper(const ECString& a_sFileName, bool a_bFromResource)
    : m_pData(NULL)
    , m_pXMLParser(NULL)
{
    if (a_bFromResource == true)
    {
        m_Resource = WorldDatabase::DemandResource(a_sFileName);
        if (m_Resource.m_pResource != NULL)
        {
            m_pXMLParser = IXMLParser::Create((const char*)m_Resource.GetData(), m_Resource.GetSize());
        }
    }
    else
    {
        FileAccess file(a_sFileName, FileAccess::ACCESS_READ, FileAccess::CREATION_OPEN_EXISTING, AccessPattern_Default);
        if (file.IsOpen())
        {
            unsigned int nSize = file.GetSize();
            m_pData = new char[nSize];
            file.Read(m_pData, 1, nSize);
            if (m_pData != NULL && nSize > 0)
            {
                m_pXMLParser = IXMLParser::Create(m_pData, nSize);
            }
        }
    }
}

// PC 0x008521D0
SimpleXMLBuilder::~SimpleXMLBuilder()
{
    IXMLParser::Destroy(m_pXMLParser);
    delete[] m_pData;
}

// PC 0x00852280
void SimpleXMLBuilder::EndElement(const XML_Char* a_szName)
{
    XMLBuilderBase::EndElement(a_szName);
    if (!m_aElementStack.IsEmpty() && m_aElementStack.GetLast() == a_szName)
    {
        m_aElementStack.pop_back();
        return;
    }
    EC_LOG(EC::LogType_Error, L"End tag ('%s') with no matching start tag!", a_szName);
}

// PC 0x008522E0
SimpleXMLBuilder::SimpleXMLBuilder(const ECString& a_sFileName, bool a_bFromResource, unsigned int a_nFlags)
    : SimpleXMLBuilderHelper(a_sFileName, a_bFromResource)
    , XMLBuilderBase(m_pXMLParser)
    , m_sFileName(a_sFileName)
{
}

// PC 0x00852370
void SimpleXMLBuilder::StartElement(const XML_Char* a_szName, const XML_Char** a_aszAttributes)
{
    m_aElementStack.Add(a_szName);
    XMLBuilderBase::StartElement(a_szName, a_aszAttributes);
}

}
