#ifndef XMLNODEBUILDER_H
#define XMLNODEBUILDER_H

#include "XMLParser.h"

namespace XMLParser3000
{

class XMLCharacterData
{
public:
    XMLCharacterData()
        : m_nCapacity(0)
        , m_nLength(0)
        , m_pszData(NULL)
    {
    }
    ~XMLCharacterData();

    unsigned int m_nCapacity;
    unsigned int m_nLength;
    wchar_t*     m_pszData;
};

class XMLNodeBuilder
{
public:
    XMLNodeBuilder();
    virtual ~XMLNodeBuilder();

    virtual void BeginElement(const XMLAttributeMap& a_mAttributes)
    {
    }

    virtual XMLNodeBuilder* BeginChildElement(const XML_Char* a_szName, const XMLAttributeMap& a_mAttributes)
    {
        return NULL;
    }

    virtual bool EndChildElement(const XML_Char* a_szName, XMLNodeBuilder* a_pChild, bool& a_bDeleteChild);
    virtual void CharacterData(const XML_Char* a_szData, int a_nLength);

    virtual void EndElement(const XML_Char* a_szName)
    {
    }

protected:
    XMLCharacterData m_CharacterData;
};

}

#endif // XMLNODEBUILDER_H
