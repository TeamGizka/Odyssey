#include <stdlib.h>
#include <string.h>
#include "FontBuilderXML2.h"
#include "../Font.h"
#include "../Shared/Logging.h"

using namespace ECBase;

namespace GraphicsStructures
{

static void XMLCALL OnStartElement(void* a_pUserData, const XML_Char* a_szName, const XML_Char** a_aszAttributes)
{
    ((XMLParser2::IBuilder*)a_pUserData)->StartElement(a_szName, a_aszAttributes);
}

static void XMLCALL OnEndElement(void* a_pUserData, const XML_Char* a_szName)
{
    ((XMLParser2::IBuilder*)a_pUserData)->EndElement(a_szName);
}

static void XMLCALL OnCharacterData(void* a_pUserData, const XML_Char* a_szData, int a_nLength)
{
    ((XMLParser2::IBuilder*)a_pUserData)->CharacterData(a_szData, a_nLength);
}

// PC 0x0055D280
void FontBuilderXML2::ParseAttributes(const XML_Char** a_aszAttributes)
{
    for (int i = 0; a_aszAttributes[i] != NULL; i += 2)
    {
        if (_wcsicmp(a_aszAttributes[i], L"Spacing") == 0)
        {
            int nSpacing = _wtol(a_aszAttributes[i + 1]);
            m_pFont->SetSpacing(nSpacing);
        }
    }
}

// PC 0x0055D2D0
void FontBuilderXML2::CharacterData(const XML_Char* a_szData, int a_nLength)
{
    if (m_bInMeta != true)
    {
        unsigned int nLength = m_nCharacterDataLength + a_nLength;
        if (m_nCharacterDataCapacity <= nLength + 1)
        {
            unsigned int nCapacity = (nLength + 1) * 2;
            if (nCapacity < MIN_CHARACTER_DATA_CAPACITY)
            {
                nCapacity = MIN_CHARACTER_DATA_CAPACITY;
            }
            wchar_t* szData = new wchar_t[nCapacity];
            m_nCharacterDataCapacity = nCapacity;
            if (m_szCharacterData != NULL)
            {
                memcpy(szData, m_szCharacterData, m_nCharacterDataLength * sizeof(wchar_t));
                delete[] m_szCharacterData;
            }
            m_szCharacterData = szData;
        }
        memcpy(m_szCharacterData + m_nCharacterDataLength, a_szData, a_nLength * sizeof(wchar_t));
        m_nCharacterDataLength += a_nLength;
        m_szCharacterData[m_nCharacterDataLength] = 0;
    }
}

// PC 0x0055D3A0
Font* FontBuilderXML2::DetachFont()
{
    if (!m_bFinished)
    {
        return NULL;
    }
    Font* pFont = m_pFont;
    m_bFinished = false;
    m_pFont = NULL;
    return pFont;
}

// PC 0x0055D3C0
FontBuilderXML2::~FontBuilderXML2()
{
    delete[] m_szCharacterData;
}

// PC 0x0055D450
FontBuilderXML2::FontBuilderXML2(XMLParser2::IXMLParser* a_pParser, Font* a_pFont)
    : m_pFont(a_pFont)
    , m_bFinished(false)
    , m_szCharacterData(NULL)
    , m_nCharacterDataLength(0)
    , m_nCharacterDataCapacity(0)
    , m_bInMeta(false)
{
    m_pParser = a_pParser->GetParser();
    XML_ParserReset(m_pParser, NULL);
    XML_SetUserData(m_pParser, this);
    XML_SetElementHandler(m_pParser, OnStartElement, OnEndElement);
    XML_SetCharacterDataHandler(m_pParser, OnCharacterData);
    EC_ASSERT(a_pFont != NULL, L"Font cannot be NULL in the font XML builder.");
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0055D520
void FontBuilderXML2::StartElement(const XML_Char* a_szName, const XML_Char** a_aszAttributes)
{
    if (_wcsicmp(a_szName, L"Meta") == 0)
    {
        m_bInMeta = true;
    }
    else
    {
        ECString sTag(a_szName);
        m_aTagList.Add(sTag);
        if (_wcsicmp(a_szName, L"Font") == 0)
        {
            EC_ASSERT(m_aTagList.GetSize() == 1, L"Font must be at initial level in XML file.");
        }
        ParseAttributes(a_aszAttributes);
    }
}

//
//
//
//
//
//
// PC 0x0055D5E0
void FontBuilderXML2::EndElement(const XML_Char* a_szName)
{
    if (_wcsicmp(a_szName, L"Meta") == 0)
    {
        m_bInMeta = false;
    }
    else
    {
        EC_ASSERT(!m_aTagList.IsEmpty(), L"The list of tags should not be empty here");
        if (m_aTagList.GetLast().CompareNoCase(L"Font") == true)
        {
            ECStringStream Stream;
            Stream.Reset(m_szCharacterData);
            int nCoordinates = 0;
            for (float* pfCoordinate = m_afTextureCoordinates; ; pfCoordinate++)
            {
                wchar_t cSkipped;
                for (; !Stream.AtEnd(); Stream.Get(cSkipped))
                {
                    if (iswdigit(Stream.Peek()))
                    {
                        break;
                    }
                    if (Stream.Peek() == L'.')
                    {
                        break;
                    }
                }
                if (Stream.AtEnd() == true)
                {
                    break;
                }
                Stream.m_Stream >> *pfCoordinate;
                nCoordinates++;
            }
            EC_ASSERT(nCoordinates == TEXTURE_COORDINATE_COUNT, L"Not enough texture coordinates in font file!");
            m_pFont->SetTextureCoordinates(m_afTextureCoordinates);
        }
        m_aTagList.pop_back();
        m_bFinished = true;
    }
}

}
