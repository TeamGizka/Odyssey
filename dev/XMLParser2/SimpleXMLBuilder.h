#ifndef SIMPLEXMLBUILDER_H
#define SIMPLEXMLBUILDER_H

#include "XMLBuilderBase.h"
#include "../Shared/BaseClasses/ECDynArray.h"
#include "../Shared/WorldDatabase/ResourceProxy.h"

namespace XMLParser2
{

int CompareNoCase(const ECBase::ECString& a_sFirst, const ECBase::ECString& a_sSecond);

class SimpleXMLBuilderHelper
{
public:
    SimpleXMLBuilderHelper(const ECBase::ECString& a_sFileName, bool a_bFromResource);
    virtual ~SimpleXMLBuilderHelper();

    virtual bool Parse();

protected:
    char*         m_pData;
    ResourceProxy m_Resource;
    IXMLParser*   m_pXMLParser;
};

class SimpleXMLBuilder : private SimpleXMLBuilderHelper, public XMLBuilderBase
{
public:
    SimpleXMLBuilder(const ECBase::ECString& a_sFileName, bool a_bFromResource, unsigned int a_nFlags);
    virtual ~SimpleXMLBuilder();

    using SimpleXMLBuilderHelper::Parse;

    virtual void StartElement(const XML_Char* a_szName, const XML_Char** a_aszAttributes);
    virtual void EndElement(const XML_Char* a_szName);

protected:
    ECBase::ECString                   m_sFileName;
    ECBase::ECDynArray<ECBase::ECString> m_aElementStack;
};

}

#endif // SIMPLEXMLBUILDER_H
