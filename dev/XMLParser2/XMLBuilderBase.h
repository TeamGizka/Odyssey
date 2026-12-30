#ifndef XMLBUILDERBASE_H
#define XMLBUILDERBASE_H

#include "XMLParser.h"
#include "../Shared/BaseClasses/ECStringStream.h"

namespace XMLParser2
{

class IBuilder
{
public:
    virtual ~IBuilder()
    {
    }

    virtual void StartElement(const XML_Char* a_szName, const XML_Char** a_aszAttributes) = 0;
    virtual void EndElement(const XML_Char* a_szName) = 0;
    virtual void CharacterData(const XML_Char* a_szData, int a_nLength) = 0;
};

class XMLBuilderBase : public IBuilder
{
public:
    XMLBuilderBase(IXMLParser* a_pParser);

    virtual void StartElement(const XML_Char* a_szName, const XML_Char** a_aszAttributes);
    virtual void EndElement(const XML_Char* a_szName);
    virtual void CharacterData(const XML_Char* a_szData, int a_nLength);

    virtual void StartElement(const ECBase::ECString& a_sName, const XMLAttributeMap& a_mAttributes)
    {
    }

    virtual void EndElement(const ECBase::ECString& a_sName)
    {
    }

    virtual void CharacterData(ECBase::ECStringStream& a_Stream)
    {
    }

protected:
    XML_Parser m_pParser;
};

}

#endif // XMLBUILDERBASE_H
