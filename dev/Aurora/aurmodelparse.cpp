#include <string.h>
#include <stdio.h>
#include <math.h>
#include "aurora.h"
#include "aurmodel.h"
#include "aurio.h"
#include "aurtrigger.h"
#include "aurmaterial.h"
#include "aurrenderdx.h"
#include "aurlightmanager.h"
#include "aurconsole.h"
#include "aurparse.h"
#include "partcollision.h"
#define AURMODELPARSE_DEBUG 0

const float CULL_KEY_TOLERANCE = 0.0001f;
const float CULL_VECTOR_KEY_TOLERANCE = 0.0001f;

MdlNode* ParseNode(char* sField, MaxTree* pTree);
ModelParsingFlags g_ModelParsingFlags;
int countcontrollers = 0;
extern List<Model*> Models;

int uselastsupermodelname = 0;
char* lastsupermodelname = NULL;
// Binary models name their supermodel; 0 loads them without it.
extern const int usesupermodels = 1;

char* FindSpace(char* sText)
{
    for (; *sText != ' ' && *sText != '\t' && *sText != '\n' && *sText != '\r'; sText++)
    {
        if (*sText == 0)
        {
            return NULL;
        }
    }
    return sText;
}

// PC 0x005B65D0
char* skipspace(char* sText)
{
    if (sText == NULL)
    {
        return sText;
    }

    while (*sText == ' ' || *sText == '\t')
    {
        sText++;
    }

    return sText;
}
// PC 0x005B6600
char* firstword(char* sLine)
{
    static char buf[1024];
    int nLength;

    for (nLength = 0; sLine != NULL; sLine++)
    {
        if (*sLine == 0 || *sLine == ' ' || *sLine == '\t' || *sLine == '\n' ||
            *sLine == '\r')
        {
            break;
        }
        buf[nLength++] = *sLine;
    }
    buf[nLength] = 0;

    return buf;
}

// PC 0x005B7E30
template <> void Parse<char*>(char* sText, List<char*>& lstValues)
{
    int nCount = 0;
    if (sscanf(sText, "%d", &nCount) > 0)
    {
        lstValues.SetSize(nCount);
        for (int i = 0; i < lstValues.m_nCount; i++)
        {
            lstValues[i] = new char[128];
            Parse(AurResGetNextLine(), lstValues[i]);
        }
    }
    else
    {
        char* sLine = AurResGetNextLine();
        while (sLine != 0)
        {
            if (strncmp(skipspace(sLine), "endlist", 7) == 0)
                break;
            if (lstValues.m_nCount == 0)
                lstValues.SetSize(1);
            else if (lstValues.m_nCount == nCount)
                lstValues.Add(lstValues[nCount - 1]);
            lstValues[nCount] = new char[128];
            Parse(sLine, lstValues[nCount]);
            nCount++;
            sLine = AurResGetNextLine();
        }
        skipspace(skipspace(sLine) + 7);
    }
}

void Parse(char* sText, MdlNodeCloth::ClothConstraint& constraint)
{
    sscanf(sText, "%d %d %f", &constraint.m_nVertex1, &constraint.m_nVertex2,
           &constraint.m_fRestLength);
}

void Parse(char* sText, tmpCollider& collider)
{
    sscanf(sText, "%s", collider.m_sName);
}

void Parse(char* sText, MdlNodeCloth::tmpHardConstraint& constraint)
{
    sscanf(sText, "%d %f %f %f %s", &constraint.m_nVertex, &constraint.m_vPosition.m_fX,
           &constraint.m_vPosition.m_fY, &constraint.m_vPosition.m_fZ, constraint.m_sPart);
}

// PC 0x005B6650
int Parse(char* sText, Vector& vVector)
{
    return sscanf(sText, "%f %f %f", &vVector.m_fX, &vVector.m_fY,
                  &vVector.m_fZ);
}

void Parse(char* sText, Plane& plane)
{
    sscanf(sText, "%f %f %f %f", &plane.m_vNormal.m_fX, &plane.m_vNormal.m_fY, &plane.m_vNormal.m_fZ,
           &plane.m_fDistance);
    float fMagnitude = magnitude(plane.m_vNormal);
    plane.m_fDistance /= fMagnitude;
    plane.m_vNormal /= fMagnitude;
}

// PC 0x005B6670
void Parse(char* sText, char* sValue)
{
    int nRead = sscanf(sText, "%s", sValue);
    if (nRead == 0)
    {
        *sValue = 0;
    }
}
// PC 0x005B6690
int Parse(char* sText, float& fValue)
{
    return sscanf(sText, "%f", &fValue);
}
// PC 0x005B66B0
int Parse(char* sText, int& nValue)
{
    char sValue[64];
    int nResult;

    nResult = sscanf(sText, "%d", &nValue);
    if (nResult == 0)
    {
        sValue[0] = 0;
        sscanf(sText, "%s", sValue);
        if (stricmp("TRUE", sValue) == 0)
        {
            nValue = 1;
        }
        nResult = stricmp("FALSE", sValue);
        if (nResult == 0)
        {
            nValue = 0;
        }
    }

    return nResult;
}

void Parse(char* sText, unsigned int& nValue)
{
    char sValue[64];
    int nInteger;

    if (sscanf(sText, "%d", &nInteger) == 0)
    {
        sValue[0] = 0;
        sscanf(sText, "%s", sValue);
        if (stricmp("TRUE", sValue) == 0)
        {
            nInteger = 1;
        }
        if (stricmp("FALSE", sValue) == 0)
        {
            nInteger = 0;
        }
    }
    nValue = nInteger;
}

// PC 0x005B6730
void Parse(char* sText, short& nValue)
{
    int nInteger;

    sscanf(sText, "%d", &nInteger);
    nValue = (short)nInteger;
}

void Parse(char* sText, unsigned char& nValue)
{
    sscanf(sText, "%c", &nValue);
}

// PC 0x005B6760
int Parse(char* sText, bool& bValue)
{
    char sValue[8];
    int nResult;

    sValue[0] = 0;
    sscanf(sText, "%s", sValue);
    if (stricmp("true", sValue) == 0)
    {
        bValue = true;
    }
    if (stricmp("false", sValue) == 0)
    {
        bValue = false;
    }
    if (stricmp("1", sValue) == 0)
    {
        bValue = true;
    }
    nResult = stricmp("0", sValue);
    if (nResult == 0)
    {
        bValue = false;
    }

    return nResult;
}
// PC 0x005B6800
void Parse(char* sText, Quaternion& qOrientation)
{
    float fAngle;
    Vector vAxis;

    sscanf(sText, "%f %f %f %f", &vAxis.m_fX, &vAxis.m_fY, &vAxis.m_fZ,
           &fAngle);
    if (vAxis.m_fX == 0.0f && vAxis.m_fY == 0.0f && vAxis.m_fZ == 0.0f)
    {
        qOrientation = Quaternion();
    }
    else
    {
        qOrientation = Quaternion(vAxis, fAngle);
    }
}
// PC 0x005B6900
void Parse(char* sText, AurGenericKey& key)
{
    int nValues = sscanf(sText, "%f %f %f %f %f %f %f %f %f %f %f %f %f",
                           &key.m_fTime, &key.m_afValues[0], &key.m_afValues[1],
                           &key.m_afValues[2], &key.m_afValues[3], &key.m_afValues[4],
                           &key.m_afValues[5], &key.m_afValues[6], &key.m_afValues[7],
                           &key.m_afValues[8], &key.m_afValues[9], &key.m_afValues[10],
                           &key.m_afValues[11]);
    key.m_nValues = nValues;

    int nFirst;
    if (nValues == AurGenericKey::AXIS_ANGLE_FIELD_COUNT)
    {
        nFirst = 1;
    }
    else if (nValues == AurGenericKey::BEZIER_AXIS_ANGLE_FIELD_COUNT)
    {
        nFirst = 1;
    }
    else
    {
        nFirst = -1;
        nValues = -1;
    }

    for (int i = nFirst; i < nValues; i += 4)
    {
        static Vector v;
        v.m_fX = key.m_afValues[i - 1];
        v.m_fY = key.m_afValues[i];
        v.m_fZ = key.m_afValues[i + 1];
        Quaternion q(v, key.m_afValues[i + 2]);
        key.m_afValues[i - 1] = q.m_fX;
        key.m_afValues[i] = q.m_fY;
        key.m_afValues[i + 1] = q.m_fZ;
        key.m_afValues[i + 2] = q.m_fW;
    }
}

void Parse(char* sText, MaxFace_PostProcess& face)
{
    sscanf(sText, "%d %d %d %d %d %d %d %d", &face.m_pVertexIndices[0],
           &face.m_pVertexIndices[1], &face.m_pVertexIndices[2], &face.m_nSmoothingGroup,
           &face.m_pTexIndices0[0], &face.m_pTexIndices0[1], &face.m_pTexIndices0[2],
           &face.m_nSurfaceType);
}

void Parse(char* sText, MaxFace& face)
{
}

// PC 0x005B6A20
void Parse(char* sText, SkinVertexWeight& weight)
{
    char sBone0[32];
    char sBone1[32];
    char sBone2[32];
    char sBone3[32];

    sprintf(sBone1, "ROOT");
    weight.m_afWeights[1] = 0.0f;
    sprintf(sBone2, "ROOT");
    weight.m_afWeights[2] = 0.0f;
    sprintf(sBone3, "ROOT");
    weight.m_afWeights[3] = 0.0f;
    int nFields = sscanf(sText, "%s %f %s %f %s %f %s %f", sBone0,
                               &weight.m_afWeights[0], sBone1,
                               &weight.m_afWeights[1], sBone2,
                               &weight.m_afWeights[2], sBone3,
                               &weight.m_afWeights[3]);
    weight.m_anBoneIndices[1] = -1;
    weight.m_nWeights = nFields / 2;
    weight.m_anBoneIndices[0] = -1;
    weight.CopyStrings(sBone0, sBone1, sBone2, sBone3);
}

void Parse(char* sText, unsigned int* pValues)
{
    int nCount = 0;
    sscanf(sText, "%d", &nCount);
    for (int i = 0; i < nCount; i++)
    {
        sscanf(AurResGetNextLine(), "%d", &pValues[i]);
    }
}

void Parse(char* sText, int* pValues)
{
    int nCount = 0;
    sscanf(sText, "%d", &nCount);
    for (int i = 0; i < nCount; i++)
    {
        sscanf(AurResGetNextLine(), "%d", &pValues[i]);
    }
}

// PC 0x005B6B00
void Parse(char* sText, AABB*& pAABB)
{
    sText = skipspace(sText);
    Vector vMinimum;
    Vector vMaximum;
    int nFaceIndex;
    int nSplitMask;
    int nFields = sscanf(sText, "%f %f %f %f %f %f %d %d",
                         &vMinimum.m_fX, &vMinimum.m_fY, &vMinimum.m_fZ,
                         &vMaximum.m_fX, &vMaximum.m_fY, &vMaximum.m_fZ,
                         &nFaceIndex, &nSplitMask);
    pAABB = new AABB;
    pAABB->m_nFaceIndex = nFaceIndex;
    pAABB->m_vMinimum = vMinimum;
    pAABB->m_vMaximum = vMaximum;
    if (nFields == 7)
    {
        vMinimum = vMinimum - Vector(AABB_BOUNDING_TOLERANCE,
                                     AABB_BOUNDING_TOLERANCE,
                                     AABB_BOUNDING_TOLERANCE);
        vMaximum = vMaximum + Vector(AABB_BOUNDING_TOLERANCE,
                                     AABB_BOUNDING_TOLERANCE,
                                     AABB_BOUNDING_TOLERANCE);
    }
    if (pAABB->m_nFaceIndex == AABB::INTERNAL_NODE)
    {
        char* sLine = AurResGetNextLine();
        Parse(sLine, pAABB->m_pLeftChild);
        sLine = AurResGetNextLine();
        Parse(sLine, pAABB->m_pRightChild);
        if (nFields == 7)
        {
            Vector vLeft = pAABB->m_pLeftChild->m_vMinimum +
                           pAABB->m_pLeftChild->m_vMaximum;
            Vector vRight = pAABB->m_pRightChild->m_vMinimum +
                            pAABB->m_pRightChild->m_vMaximum;
            Vector vDelta = vRight - vLeft;
            if (AbsoluteValue(vDelta.m_fX) > AbsoluteValue(vDelta.m_fY) &&
                AbsoluteValue(vDelta.m_fX) > AbsoluteValue(vDelta.m_fZ))
                pAABB->m_nSplitMask = 1 << (vDelta.m_fX > 0.0f ?
                    AABB::POSITIVE_X : AABB::NEGATIVE_X);
            else if (AbsoluteValue(vDelta.m_fY) > AbsoluteValue(vDelta.m_fZ))
                pAABB->m_nSplitMask = 1 << (vDelta.m_fY > 0.0f ?
                    AABB::POSITIVE_Y : AABB::NEGATIVE_Y);
            else
                pAABB->m_nSplitMask = 1 << (vDelta.m_fZ > 0.0f ?
                    AABB::POSITIVE_Z : AABB::NEGATIVE_Z);
        }
        else
            pAABB->m_nSplitMask = nSplitMask;
    }
}

void Parse(char* sText, EventKey& event)
{
    int nLength;

    if (sscanf(sText, "%f %s%n %d", &event.m_fTime, event.m_sEvent, &nLength, &event.m_nFlags) == 2)
    {
        event.m_nFlags = 0;
    }
}

template <> void Parse<unsigned int*>(char* sText, List<unsigned int*>& lstValues)
{
    int nCount = 0;
    sscanf(sText, "%d", &nCount);
    lstValues.SetSize(nCount);
    for (int i = 0; i < lstValues.m_nCount; i++)
    {
        int nValues;
        char* sLine = AurResGetNextLine();
        sscanf(sLine, "%d", &nValues);
        lstValues[i] = new unsigned int[nValues];
        Parse(sLine, lstValues[i]);
    }
}

// PC 0x005B7770
MdlNode* FindMdlNode(MdlNode* pNode, char* sName)
{

    if (pNode == NULL)
    {
        return NULL;
    }

    if (stricmp(sName, pNode->TranslateNodeName()) == 0)
    {
        return pNode;
    }

    int nChildren = pNode->m_lChildren.m_nCount;
    for (int i = 0; i < nChildren; i++)
    {
        MdlNode* pFound = FindMdlNode(pNode->m_lChildren.m_pList[i], sName);
        if (pFound != NULL)
        {
            return pFound;
        }
    }

    return NULL;
}

MdlNode* FindMdlNode(MaxTree* pTree, char* sName)
{
    if (pTree == NULL || pTree->m_pRootNode == NULL)
    {
        return NULL;
    }
    return FindMdlNode(pTree->m_pRootNode, sName);
}

void CompressQuaternionKey32Bit(List<AurGenericKey>& keys)
{
    Quaternion q;
    for (int i = 0; i < keys.m_nCount; i++)
    {
        AurGenericKey key;
        key.m_fTime = keys[i].m_fTime;
        q.m_fX = keys[i].m_afValues[0];
        q.m_fY = keys[i].m_afValues[1];
        q.m_fZ = keys[i].m_afValues[2];
        q.m_fW = keys[i].m_afValues[3];
        key.m_nValues = AurGenericKey::COMPRESSED_QUATERNION_FIELD_COUNT;
        if (q.m_fW < 0.0f)
            q = q * -1.0f;

        float fX = max(0.0f, min((float)AurGenericKey::QUATERNION_XY_MAX,
                               (q.m_fX + 1.0f) * AurGenericKey::QUATERNION_XY_MAX * 0.5f));
        float fY = max(0.0f, min((float)AurGenericKey::QUATERNION_XY_MAX,
                               (q.m_fY + 1.0f) * AurGenericKey::QUATERNION_XY_MAX * 0.5f));
        float fZ = max(0.0f, min((float)AurGenericKey::QUATERNION_Z_MAX,
                               (q.m_fZ + 1.0f) * AurGenericKey::QUATERNION_Z_MAX * 0.5f));
        int nX;
        int nY;
        int nZ;
        roundToInt(nX, fX);
        roundToInt(nY, fY);
        roundToInt(nZ, fZ);
        *(unsigned int*)&key.m_afValues[0] = nX | (nY << AurGenericKey::QUATERNION_XY_BITS) |
                                             (nZ << (2 * AurGenericKey::QUATERNION_XY_BITS));
        keys[i] = key;
    }
}

// PC 0x005B6E60
Quaternion UncompressQuaternion32Bit(float fPacked)
{
    unsigned int nPacked = *(unsigned int*)&fPacked;
    Quaternion q;
    q.m_fX = (float)(int)(nPacked & AurGenericKey::QUATERNION_XY_MASK) * (1.0f / AurGenericKey::QUATERNION_XY_SCALE) - 1.0f;
    q.m_fY = (float)(int)((nPacked >> AurGenericKey::QUATERNION_XY_BITS) & AurGenericKey::QUATERNION_XY_MASK) * (1.0f / AurGenericKey::QUATERNION_XY_SCALE) - 1.0f;
    q.m_fZ = (float)(int)(nPacked >> (2 * AurGenericKey::QUATERNION_XY_BITS)) * (1.0f / AurGenericKey::QUATERNION_Z_SCALE) - 1.0f;
    float fMagnitude = q.m_fZ * q.m_fZ + q.m_fY * q.m_fY + q.m_fX * q.m_fX;
    if (fMagnitude <= 1.0f)
    {
        q.m_fW = sqrtf(1.0f - fMagnitude);
    }
    else
    {
        q.m_fW = 0.0f;
        float fScale = 1.0f / sqrtf(fMagnitude);
        q.m_fX *= fScale;
        q.m_fY *= fScale;
        q.m_fZ *= fScale;
    }
    return q;
}

// PC 0x005B77D0
void CompressQuaternionKey64Bit(List<AurGenericKey>& keys)
{
    Quaternion q;
    for (int i = 0; i < keys.m_nCount; i++)
    {
        AurGenericKey key;
        key.m_fTime = keys[i].m_fTime;
        q.m_fX = keys[i].m_afValues[0];
        q.m_fY = keys[i].m_afValues[1];
        q.m_fZ = keys[i].m_afValues[2];
        q.m_fW = keys[i].m_afValues[3];
        key.m_nValues = AurGenericKey::COMPRESSED_QUATERNION_64_FIELD_COUNT;
        if (q.m_fW < 0.0f)
            q = q * -1.0f;

        float fX = max(0.0f, min((float)AurGenericKey::QUATERNION64_XY_MAX,
                               (q.m_fX + 1.0f) * AurGenericKey::QUATERNION64_XY_SCALE));
        float fY = max(0.0f, min((float)AurGenericKey::QUATERNION64_XY_MAX,
                               (q.m_fY + 1.0f) * AurGenericKey::QUATERNION64_XY_SCALE));
        float fZ = max(0.0f, min((float)AurGenericKey::QUATERNION64_Z_MAX,
                               (q.m_fZ + 1.0f) * AurGenericKey::QUATERNION64_Z_SCALE));
        int nX;
        int nY;
        int nZ;
        roundToInt(nX, fX);
        roundToInt(nY, fY);
        roundToInt(nZ, fZ);
        *(unsigned int*)&key.m_afValues[0] = (nZ << (2 * AurGenericKey::QUATERNION64_XY_BITS - 32)) |
                                             (nY >> (32 - AurGenericKey::QUATERNION64_XY_BITS));
        *(unsigned int*)&key.m_afValues[1] = nX | (nY << AurGenericKey::QUATERNION64_XY_BITS);
        keys[i] = key;
    }
}

// PC 0x005B6F50
Quaternion UncompressQuaternion64Bit(float fPackedHigh, float fPackedLow)
{
    unsigned int nHigh = *(unsigned int*)&fPackedHigh;
    unsigned int nLow = *(unsigned int*)&fPackedLow;
    Quaternion q;
    q.m_fX = (float)(int)(nLow & AurGenericKey::QUATERNION64_XY_MASK) * (1.0f / AurGenericKey::QUATERNION64_XY_SCALE) - 1.0f;
    q.m_fY = (float)(int)((nLow >> AurGenericKey::QUATERNION64_XY_BITS) | ((nHigh & AurGenericKey::QUATERNION64_Y_HIGH_MASK) << (32 - AurGenericKey::QUATERNION64_XY_BITS))) * (1.0f / AurGenericKey::QUATERNION64_XY_SCALE) - 1.0f;
    q.m_fZ = (float)(int)(nHigh >> (2 * AurGenericKey::QUATERNION64_XY_BITS - 32)) * (1.0f / AurGenericKey::QUATERNION64_Z_SCALE) - 1.0f;
    float fMagnitude = q.m_fZ * q.m_fZ + q.m_fY * q.m_fY + q.m_fX * q.m_fX;
    if (fMagnitude <= 1.0f)
    {
        q.m_fW = sqrtf(1.0f - fMagnitude);
    }
    else
    {
        q.m_fW = 0.0f;
        float fScale = 1.0f / sqrtf(fMagnitude);
        q.m_fX *= fScale;
        q.m_fY *= fScale;
        q.m_fZ *= fScale;
    }
    return q;
}

#define PARSE_CONTROLLER(sName, pPartMember, pNodeMember) \
    if (stricmp(sName, firstword(sField)) == 0) \
        AddGenericControllerSingle(firstword(sField), sField + sizeof(sName) - 1, \
                                   lstControllers, lstControllerKeys, lstControllerData, \
                                   (void*)(pPartMember), NODE_OFFSET_NONE); \
    else if (stricmp(sName "key", firstword(sField)) == 0) \
        AddGenericController(firstword(sField), sField + sizeof(sName "key") - 1, \
                             lstControllers, lstControllerKeys, lstControllerData, \
                             (void*)(pPartMember), (void*)(pNodeMember)); \
    else if (stricmp(sName "bezierkey", firstword(sField)) == 0) \
        AddBezierController(firstword(sField), sField + sizeof(sName "bezierkey") - 1, \
                            lstControllers, lstControllerKeys, lstControllerData, \
                            (void*)(pPartMember), (void*)(pNodeMember))

#define NODE_OFFSET_NONE ((void*)GenericController::NODE_OFFSET_NONE)

#define KEY_TIME_WARNING(sName) \
    sprintf(sBuffer, "Controller %s on node %s on animation %s on model %s has key time greater than 256 seconds.\n", \
            sName, g_ModelParsingFlags.m_sNodeName, g_ModelParsingFlags.m_pAnimation->m_sName, \
            g_ModelParsingFlags.m_pModel->m_sName)

// PC 0x005B7FD0
void AddGenericControllerSingle(char* sName, char* sText,
                                List<GenericController>& lstControllers,
                                TightList<unsigned short>& lstControllerKeys,
                                TightList<float>& lstControllerData,
                                void* pOffset, void* pType)
{
    GenericController controller;
    controller.m_nOffset = (int)pOffset;
    controller.m_nNumKeys = (short)(int)pType;
    controller.m_nRows = 1;

    AurGenericKey key;
    Parse(sText, key);
    if (key.m_nValues == AurGenericKey::SINGLE_AXIS_ANGLE_FIELD_COUNT)
    {
        Quaternion q(Vector(key.m_fTime, key.m_afValues[0], key.m_afValues[1]), key.m_afValues[2]);
        key.m_fTime = q.m_fX;
        key.m_afValues[0] = q.m_fY;
        key.m_afValues[1] = q.m_fZ;
        key.m_afValues[2] = q.m_fW;
    }

    float* pFields = (float*)&key;
    for (int i = key.m_nValues - 1; i >= 0; i--)
        key.m_afValues[i] = pFields[i];
    key.m_fTime = 0.0f;
    key.m_nValues++;
    switch (key.m_nValues - 1)
    {
    case 1:
        controller.m_nValueFormat = GenericController::VALUE_TYPE_FLOAT;
        break;
    case 3:
        controller.m_nValueFormat = GenericController::VALUE_TYPE_VECTOR;
        break;
    case 4:
        {
            controller.m_nValueFormat = GenericController::VALUE_TYPE_QUATERNION;
            List<AurGenericKey> keys;
            keys.Add(key);
            CompressQuaternionKey64Bit(keys);
            controller.m_nValueFormat = GenericController::VALUE_TYPE_COMPRESSED_QUATERNION_64;
            key = keys[0];
        }
        break;
    }
    if (key.m_fTime >= ANIMATION_KEY_TIME_LIMIT)
    {
        char sBuffer[256];
        KEY_TIME_WARNING(sName);
    }

    controller.m_nKeyIndex = (unsigned short)lstControllerKeys.m_nCount;
    lstControllerKeys.Add((unsigned short)(key.m_fTime * ANIMATION_KEY_TIME_SCALE));
    controller.m_nColumnIndex = (unsigned short)lstControllerData.m_nCount;
    for (int j = 1; j < key.m_nValues; j++)
        lstControllerData.Add(pFields[j]);
    lstControllers.Add(controller);
    countcontrollers++;
}

// PC 0x005B7A30
void CullUnnecessaryKeys(List<AurGenericKey>& keys)
{
    for (int i = keys.m_nCount - 2; i > 0; i--)
    {
        Quaternion qPrevious(keys[i - 1].m_afValues[3], keys[i - 1].m_afValues[0],
                             keys[i - 1].m_afValues[1], keys[i - 1].m_afValues[2]);
        Quaternion qCurrent(keys[i].m_afValues[3], keys[i].m_afValues[0],
                            keys[i].m_afValues[1], keys[i].m_afValues[2]);
        Quaternion qNext(keys[i + 1].m_afValues[3], keys[i + 1].m_afValues[0],
                         keys[i + 1].m_afValues[1], keys[i + 1].m_afValues[2]);
        float fAngleToPrevious = (qCurrent * -qPrevious).angle();
        float fAngleToNext = (qNext * -qCurrent).angle();
        if (fAngleToPrevious > PI)
            fAngleToPrevious -= 2.0f * PI;
        if (fAngleToNext > PI)
            fAngleToNext -= 2.0f * PI;
        if (fabs(fAngleToPrevious) < CULL_KEY_TOLERANCE && fabs(fAngleToNext) < CULL_KEY_TOLERANCE)
            keys.DelIndex(i);
    }
}
// PC 0x005B7CA0
void CullUnnecessaryVectorKeys(List<AurGenericKey>& keys)
{
    for (int i = keys.m_nCount - 2; i > 0; i--)
    {
        Vector vPrevious(keys[i - 1].m_afValues[0], keys[i - 1].m_afValues[1],
                         keys[i - 1].m_afValues[2]);
        Vector vCurrent(keys[i].m_afValues[0], keys[i].m_afValues[1],
                        keys[i].m_afValues[2]);
        Vector vNext(keys[i + 1].m_afValues[0], keys[i + 1].m_afValues[1],
                     keys[i + 1].m_afValues[2]);
        if (magnitude(vCurrent - vPrevious) < CULL_VECTOR_KEY_TOLERANCE &&
            magnitude(vNext - vCurrent) < CULL_VECTOR_KEY_TOLERANCE)
            keys.DelIndex(i);
    }
}

// PC 0x005B97E0
void AddGenericController(char* sName, char* sText,
                          List<GenericController>& lstControllers,
                          TightList<unsigned short>& lstControllerKeys,
                          TightList<float>& lstControllerData,
                          void* pOffset, void* pType)
{
    List<AurGenericKey> keys;
    keys.EnsureCapacity(1000);
    Parse(sText, keys);
    int nKeys = keys.m_nCount;
    if (nKeys == 0)
        return;
    GenericController controller;
    controller.m_nOffset = (int)pOffset;
    controller.m_nRows = (unsigned short)nKeys;
    controller.m_nNumKeys = (short)(int)pType;
    switch (keys[0].m_nValues - 1)
    {
    case 1:
        controller.m_nValueFormat = GenericController::VALUE_TYPE_FLOAT;
        break;
    case 3:
        controller.m_nValueFormat = GenericController::VALUE_TYPE_VECTOR;
        CullUnnecessaryVectorKeys(keys);
        nKeys = keys.m_nCount;
        controller.m_nRows = (unsigned short)nKeys;
        break;
    case 4:
        CullUnnecessaryKeys(keys);
        nKeys = keys.m_nCount;
        controller.m_nRows = (unsigned short)nKeys;
        CompressQuaternionKey64Bit(keys);
        controller.m_nValueFormat = GenericController::VALUE_TYPE_COMPRESSED_QUATERNION_64;
        break;
    }
    int nValues = 0;
    int nColumns = keys[0].m_nValues - 1;
    if (nKeys != 0)
        nValues = nColumns * nKeys;
    int nDataStart = lstControllerData.m_nCount;
    int nKeyStart = lstControllerKeys.m_nCount;
    lstControllerKeys.allocate(lstControllerKeys.m_nCount + nKeys);
    lstControllerData.allocate(lstControllerData.m_nCount + nValues);
    unsigned short* pKeys = lstControllerKeys.m_pList;
    float* pData = lstControllerData.m_pList;
    controller.m_nKeyIndex = (unsigned short)nKeyStart;
    bool bLongKeyTime = false;
    int i;
    for (i = 0; i < nKeys; i++)
    {
        if (keys[i].m_fTime >= ANIMATION_KEY_TIME_LIMIT)
            bLongKeyTime = true;
        pKeys[nKeyStart++] = (unsigned short)(keys[i].m_fTime * ANIMATION_KEY_TIME_SCALE);
    }
    if (bLongKeyTime)
    {
        char sBuffer[256];
        KEY_TIME_WARNING(sName);
    }
    controller.m_nColumnIndex = (unsigned short)nDataStart;
    for (i = 0; i < nKeys; i++)
    {
        memcpy(&pData[nDataStart], keys[i].m_afValues, nColumns * sizeof(float));
        nDataStart += nColumns;
    }
    countcontrollers += nKeys;
    lstControllers.Add(controller);
}
// PC 0x005B9AA0
void AddBezierController(char* sName, char* sText,
                         List<GenericController>& lstControllers,
                         TightList<unsigned short>& lstControllerKeys,
                         TightList<float>& lstControllerData,
                         void* pOffset, void* pType)
{
    List<AurGenericKey> keys;
    GenericController controller;
    controller.m_nOffset = (int)pOffset;
    controller.m_nNumKeys = (short)(int)pType;
    Parse(sText, keys);
    int nKeys = keys.m_nCount;
    controller.m_nRows = (unsigned short)nKeys;
    if (nKeys == 0)
        return;
    int nValues = keys[0].m_nValues;
    int nColumns = nValues - 1;
    switch (nColumns / 3)
    {
    case 1:
        controller.m_nValueFormat = GenericController::VALUE_TYPE_FLOAT;
        break;
    case 3:
        controller.m_nValueFormat = GenericController::VALUE_TYPE_VECTOR;
        break;
    case 4:
        controller.m_nValueFormat = GenericController::VALUE_TYPE_QUATERNION;
        break;
    }
    controller.m_nValueFormat |= GenericController::INTERPOLATION_BEZIER;
    int nDataStart = lstControllerData.m_nCount;
    int nKeyStart = lstControllerKeys.m_nCount;
    lstControllerKeys.allocate(lstControllerKeys.m_nCount + nKeys);
    lstControllerData.allocate(lstControllerData.m_nCount + nColumns * nKeys);
    unsigned short* pKeys = lstControllerKeys.m_pList;
    float* pData = lstControllerData.m_pList;
    bool bLongKeyTime = false;
    controller.m_nKeyIndex = (unsigned short)nKeyStart;
    int i;
    for (i = 0; i < nKeys; i++)
    {
        if (keys[i].m_fTime >= ANIMATION_KEY_TIME_LIMIT)
            bLongKeyTime = true;
        pKeys[nKeyStart++] = (unsigned short)(keys[i].m_fTime * ANIMATION_KEY_TIME_SCALE);
    }
    if (bLongKeyTime)
    {
        char sBuffer[256];
        KEY_TIME_WARNING(sName);
    }
    controller.m_nColumnIndex = (unsigned short)nDataStart;
    for (i = 0; i < nKeys; i++)
    {
        memcpy(&pData[nDataStart], keys[i].m_afValues, nColumns * sizeof(float));
        nDataStart += nColumns;
    }
    countcontrollers += nKeys;
    lstControllers.Add(controller);
}

void ParseMaterial(char* sText, CNodeMaterial* pMaterial)
{
    char* sLine = skipspace(AurResGetNextLine());
    while (sLine != NULL)
    {
        if (strncmp(sLine, "endmaterial", 11) == 0)
            break;
        pMaterial->ParseField(sLine);
        sLine = skipspace(AurResGetNextLine());
    }
}

// PC 0x005B7040
void CBaseMaterial::ParseField(char* sField)
{
    int& nRenderPathID = m_nRenderPathID;
    int& nOpacity1 = m_nOpacity1;
    int& nOpacity2 = m_nOpacity2;
    float& fCubeMultiplier = m_fCubeMultiplier;
    float& fFalloff = m_fFalloff;
    bool& bBumpMapIsSpecular = m_bBumpMapIsSpecular;
    float& fWaterAlpha = m_fWaterAlpha;
    bool& bDoublesided = m_bDoublesided;
    Vector& vDecalMultiplier = m_vDecalMultiplier;
    Vector& vAmbient = m_vAmbient;
    float& fBumpCoordMultiplier = m_fBumpCoordMultiplier;
    float& fTerrainCoordMultiplier = m_fTerrainCoordMultiplier;
    int nBlending = 0;

    if (stricmp("RenderPathID", firstword(sField)) == 0)
        Parse(sField + 12, nRenderPathID);
    if (stricmp("Opacity1", firstword(sField)) == 0)
        Parse(sField + 8, nOpacity1);
    if (stricmp("Opacity2", firstword(sField)) == 0)
        Parse(sField + 8, nOpacity2);
    if (stricmp("CubeMultiplier", firstword(sField)) == 0)
        Parse(sField + 14, fCubeMultiplier);
    if (stricmp("Falloff", firstword(sField)) == 0)
        Parse(sField + 7, fFalloff);
    if (stricmp("BumpMapIsSpecular", firstword(sField)) == 0)
        Parse(sField + 17, bBumpMapIsSpecular);
    if (stricmp("WaterAlpha", firstword(sField)) == 0)
        Parse(sField + 10, fWaterAlpha);
    if (stricmp("DoubleSided", firstword(sField)) == 0)
        Parse(sField + 11, bDoublesided);
    if (stricmp("blending", firstword(sField)) == 0)
        Parse(sField + 8, nBlending);
    if (stricmp("Diffuse", firstword(sField)) == 0)
        Parse(sField + 7, vDecalMultiplier);
    if (stricmp("Ambient", firstword(sField)) == 0)
        Parse(sField + 7, vAmbient);
    if (stricmp("BumpCoordMultiplier", firstword(sField)) == 0)
        Parse(sField + 19, fBumpCoordMultiplier);
    if (stricmp("TerrainCoordMultiplier", firstword(sField)) == 0)
        Parse(sField + 22, fTerrainCoordMultiplier);

    if (nBlending == MATERIAL_BLENDING_ADDITIVE)
    {
        m_nSourceBlend = Aurora::BLEND_SRC_ALPHA;
        m_nDestBlend = Aurora::BLEND_ONE;
    }
    else if (nBlending == MATERIAL_BLENDING_PUNCHTHROUGH)
    {
        m_nSourceBlend = Aurora::BLEND_ONE;
        m_nDestBlend = Aurora::BLEND_ZERO;
    }
}
// PC 0x005B72D0
void CNodeMaterial::ParseField(char* sField)
{
    CBaseMaterial::ParseField(sField);

    char* sTexture0 = m_asTextures[0];
    char* sTexture1 = m_asTextures[1];
    char* sTexture2 = m_asTextures[2];
    char* sTexture3 = m_asTextures[3];
    char* sBumpMap = m_asTextures[4];
    char* sEnvironmentMap = m_asTextures[5];

    if (stricmp("Texture0", firstword(sField)) == 0)
        Parse(sField + 8, sTexture0);
    if (stricmp("Texture1", firstword(sField)) == 0)
        Parse(sField + 8, sTexture1);
    if (stricmp("Texture2", firstword(sField)) == 0)
        Parse(sField + 8, sTexture2);
    if (stricmp("Texture3", firstword(sField)) == 0)
        Parse(sField + 8, sTexture3);
    if (stricmp("bumpmap", firstword(sField)) == 0)
        Parse(sField + 7, sBumpMap);
    if (stricmp("envmap", firstword(sField)) == 0)
        Parse(sField + 6, sEnvironmentMap);
}

void CAurMaterialLibrary::InternalParseField(char* sField)
{
    CNodeMaterial* pMaterial = new CNodeMaterial;
    if (strncmp(sField, "beginmaterial", 13) == 0)
    {
        while (true)
        {
            char* sLine = AurResGetNextLine();
            if (sLine == NULL)
                break;
            while (*sLine == '\t' || *sLine == ' ')
                sLine++;
            if (sLine == NULL || strncmp(sLine, "endmaterial", 11) == 0)
                break;
            pMaterial->ParseField(sLine);
        }
    }
    if (m_bLoadingGlobalRepository)
        AddByID(pMaterial, pMaterial->m_nMaterialID);
    else
        AddTempASCIIMaterial(pMaterial);
}

// PC 0x005B82D0
void MdlNode::InternalParseField(char* sField)
{
    if (disablepostprocessing == false)
    {
        Vector& vPosition = m_vPosition;
        Quaternion& qOrientation = m_qOrientation;
        float& fMaxAnimDistance = m_fMaxAnimDistance;
        if (stricmp("position", firstword(sField)) == 0)
            Parse(sField + 8, vPosition);
        if (stricmp("orientation", firstword(sField)) == 0)
            Parse(sField + 11, qOrientation);
        if (stricmp("scale", firstword(sField)) == 0)
            Parse(sField + 5, m_fScale);
        if (stricmp("maxanimdistance", firstword(sField)) == 0)
            Parse(sField + 15, fMaxAnimDistance);
    }
    if (strncmp("parent", sField, 6) == 0)
    {
        char sParent[64];
        sscanf(sField + 6, "%s", sParent);
        if (stricmp(sParent, "NULL") == 0)
        {
            m_pParentNode = NULL;
            m_pModel->m_pRootNode = this;
        }
        else
        {
            MdlNode* pParent;
            if (m_pModel == NULL || m_pModel->m_pRootNode == NULL)
                pParent = NULL;
            else
                pParent = FindMdlNode(m_pModel->m_pRootNode, sParent);
            m_pParentNode = pParent;
            if (pParent != NULL)
                pParent->m_lChildren.Add(this);
        }
    }
}

// PC 0x005B9D10
void MdlNode::InternalParseControl(char* sField, List<GenericController>& lstControllers,
                                   TightList<unsigned short>& lstControllerKeys,
                                   TightList<float>& lstControllerData)
{
    PARSE_CONTROLLER("position", &((Part*)0)->m_vPosition, &((MdlNode*)0)->m_vPosition);
    PARSE_CONTROLLER("orientation", &((Part*)0)->m_qOrientation, &((MdlNode*)0)->m_qOrientation);
    PARSE_CONTROLLER("scale", &((Part*)0)->m_fScale, NODE_OFFSET_NONE);
}

// PC 0x005B8460
void MdlNodeGob::InternalParseField(char* sField)
{
    if (disablepostprocessing == false)
    {
        if (stricmp("m_bMoveGob", firstword(sField)) == 0)
            Parse(sField + 10, m_bMoveGob);
        if (stricmp("m_bBillBoardGob", firstword(sField)) == 0)
            Parse(sField + 15, m_bBillBoardGob);
        if (stricmp("m_vBillBoardAxis", firstword(sField)) == 0)
            Parse(sField + 16, m_vBillBoardAxis);
        if (stricmp("m_fFrictionMultiplier", firstword(sField)) == 0)
            Parse(sField + 21, m_fFrictionMultiplier);
        if (stricmp("m_fAccuracyMultiplier", firstword(sField)) == 0)
            Parse(sField + 21, m_fAccuracyMultiplier);
        if (stricmp("m_fGravityMultiplier", firstword(sField)) == 0)
            Parse(sField + 20, m_fGravityMultiplier);
    }
    MdlNode::InternalParseField(sField);
}

// PC 0x005B9F10
void MdlNodeGob::InternalParseControl(char* sField, List<GenericController>& lstControllers,
                                      TightList<unsigned short>& lstControllerKeys,
                                      TightList<float>& lstControllerData)
{
    PARSE_CONTROLLER("m_fFrictionMultiplier", &((PartGob*)0)->m_fFrictionMultiplier, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("m_fAccuracyMultiplier", &((PartGob*)0)->m_fAccuracyMultiplier, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("m_fGravityMultiplier", &((PartGob*)0)->m_fGravityMultiplier, NODE_OFFSET_NONE);
    MdlNode::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}

// PC 0x005B8590
void MdlNodeCollisionSphere::InternalParseField(char* sField)
{
    if (disablepostprocessing == false)
    {
        bool& bCollideWithRoomsOnly = m_bCollideWithRoomsOnly;
        bool& bBlockLensFlares = m_bBlockLensFlares;

        if (stricmp("m_vPointA", firstword(sField)) == 0)
            Parse(sField + 9, m_vPointA);
        if (stricmp("m_fRadius", firstword(sField)) == 0)
            Parse(sField + 9, m_fRadius);
        if (stricmp("m_fClothRadius", firstword(sField)) == 0)
            Parse(sField + 14, m_fClothRadius);
        if (stricmp("collidewithroomsonly", firstword(sField)) == 0)
            Parse(sField + 20, bCollideWithRoomsOnly);
        if (stricmp("blocklensflares", firstword(sField)) == 0)
            Parse(sField + 15, bBlockLensFlares);
    }
    MdlNode::InternalParseField(sField);
}
void MdlNodeCollisionSphere::InternalParseControl(char* sField, List<GenericController>& lstControllers,
                                      TightList<unsigned short>& lstControllerKeys,
                                      TightList<float>& lstControllerData)
{
    MdlNode::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}

// PC 0x005B86A0
void MdlNodeCollisionCapsule::InternalParseField(char* sField)
{
    if (disablepostprocessing == false)
    {
        bool& bCollideWithRoomsOnly = m_bCollideWithRoomsOnly;
        bool& bBlockLensFlares = m_bBlockLensFlares;

        if (stricmp("m_vPointA", firstword(sField)) == 0)
            Parse(sField + 9, m_vPointA);
        if (stricmp("m_vPointB", firstword(sField)) == 0)
            Parse(sField + 9, m_vPointB);
        if (stricmp("m_fRadius", firstword(sField)) == 0)
            Parse(sField + 9, m_fRadius);
        if (stricmp("m_fClothRadius", firstword(sField)) == 0)
            Parse(sField + 14, m_fClothRadius);
        if (stricmp("collidewithroomsonly", firstword(sField)) == 0)
            Parse(sField + 20, bCollideWithRoomsOnly);
        if (stricmp("blocklensflares", firstword(sField)) == 0)
            Parse(sField + 15, bBlockLensFlares);
    }
    MdlNode::InternalParseField(sField);
}
void MdlNodeCollisionCapsule::InternalParseControl(char* sField, List<GenericController>& lstControllers,
                                      TightList<unsigned short>& lstControllerKeys,
                                      TightList<float>& lstControllerData)
{
    MdlNode::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}

// PC 0x005B87E0
void MdlNodeCollisionLozenge::InternalParseField(char* sField)
{
    if (disablepostprocessing == false)
    {
        bool& bCollideWithRoomsOnly = m_bCollideWithRoomsOnly;
        bool& bBlockLensFlares = m_bBlockLensFlares;

        if (stricmp("m_vPointA", firstword(sField)) == 0)
            Parse(sField + 9, m_vPointA);
        if (stricmp("m_vPointB", firstword(sField)) == 0)
            Parse(sField + 9, m_vPointB);
        if (stricmp("m_vPointC", firstword(sField)) == 0)
            Parse(sField + 9, m_vPointC);
        if (stricmp("m_fRadius", firstword(sField)) == 0)
            Parse(sField + 9, m_fRadius);
        if (stricmp("m_fClothRadius", firstword(sField)) == 0)
            Parse(sField + 14, m_fClothRadius);
        if (stricmp("collidewithroomsonly", firstword(sField)) == 0)
            Parse(sField + 20, bCollideWithRoomsOnly);
        if (stricmp("blocklensflares", firstword(sField)) == 0)
            Parse(sField + 15, bBlockLensFlares);
    }
    MdlNode::InternalParseField(sField);
}

void MdlNodeCollisionLozenge::InternalParseControl(char* sField, List<GenericController>& lstControllers,
                                      TightList<unsigned short>& lstControllerKeys,
                                      TightList<float>& lstControllerData)
{
    MdlNode::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}

// PC 0x005BA130
void MdlNodeLight::InternalParseField(char* sField)
{
    if (disablepostprocessing == false)
    {
        if (stricmp("ambientonly", firstword(sField)) == 0)
            Parse(sField + 11, m_bAmbientOnly);
        if (stricmp("shadow", firstword(sField)) == 0)
            Parse(sField + 6, m_bShadow);
        if (stricmp("nAffectType", firstword(sField)) == 0)
            Parse(sField + 11, m_nAffectType);
        if (stricmp("lightpriority", firstword(sField)) == 0)
            Parse(sField + 13, m_nPriority);
        if (stricmp("flarehitcheck", firstword(sField)) == 0)
            Parse(sField + 13, m_bFlareHitCheck);
        if (stricmp("texturenames", firstword(sField)) == 0)
            Parse(sField + 12, m_lstTextureNames);
        if (stricmp("flaresizes", firstword(sField)) == 0)
            Parse(sField + 10, m_lstFlareSizes);
        if (stricmp("flarepositions", firstword(sField)) == 0)
            Parse(sField + 14, m_lstFlarePositions);
        if (stricmp("flarecolorshifts", firstword(sField)) == 0)
            Parse(sField + 16, m_lstFlareColorShifts);
        if (stricmp("flareradius", firstword(sField)) == 0)
            Parse(sField + 11, m_fFlareRadius);
        if (stricmp("fadingLight", firstword(sField)) == 0)
            Parse(sField + 11, m_bFadingLight);
        if (stricmp("nSceneAmbientOnly", firstword(sField)) == 0)
            Parse(sField + 17, m_bSceneAmbientOnly);
        if (stricmp("color", firstword(sField)) == 0)
            Parse(sField + 5, m_vColor);
        if (stricmp("shadowcolor", firstword(sField)) == 0)
            Parse(sField + 11, m_vShadowColor);
        if (stricmp("rimlightColor", firstword(sField)) == 0)
            Parse(sField + 13, m_vRimLightColor);
        if (stricmp("radius", firstword(sField)) == 0)
            Parse(sField + 6, m_fRadius);
        if (stricmp("shadowradius", firstword(sField)) == 0)
            Parse(sField + 12, m_fShadowRadius);
        if (stricmp("verticaldisplacement", firstword(sField)) == 0)
            Parse(sField + 20, m_fVerticalDisplacement);
        if (stricmp("multiplier", firstword(sField)) == 0)
            Parse(sField + 10, m_fMultiplier);
        if (stricmp("shadowfadestart", firstword(sField)) == 0)
            Parse(sField + 15, m_fShadowFadeStart);
        if (stricmp("shadowfadeend", firstword(sField)) == 0)
            Parse(sField + 13, m_fShadowFadeEnd);
        if (stricmp("shadowalpha", firstword(sField)) == 0)
            Parse(sField + 11, m_fShadowAlpha);
    }
    MdlNode::InternalParseField(sField);
}
// PC 0x005BA550
void MdlNodeLight::InternalParseControl(char* sField, List<GenericController>& lstControllers,
                                        TightList<unsigned short>& lstControllerKeys,
                                        TightList<float>& lstControllerData)
{
    PARSE_CONTROLLER("color", &((PartLight*)0)->m_vColor, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("shadowcolor", &((PartLight*)0)->m_vShadowColor, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("rimlightColor", &((PartLight*)0)->m_vRimLightColor, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("radius", &((PartLight*)0)->m_fRadius, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("shadowradius", &((PartLight*)0)->m_fShadowRadius, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("verticaldisplacement", &((PartLight*)0)->m_fVerticalDisplacement, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("multiplier", &((PartLight*)0)->m_fMultiplier, NODE_OFFSET_NONE);
    MdlNode::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}
// PC 0x005BAA00
void MdlNodeEmitter::InternalParseField(char* sField)
{
    bool bPointToPoint = false;
    int nPointToPointSel = 0;
    bool bAffectedByWind = false;
    bool bTinted = false;
    bool bBouncing = false;
    int nRandom = 0;
    bool bInheriting = false;
    bool bInheritingVelocity = false;
    bool bInheritingLocal = false;
    bool bSplat = false;
    bool bInheritingPart = false;
    bool bDistortion = false;
    bool bAlwaysAnimating = false;
    char sSortType[64];
    sSortType[0] = 0;

    if (stricmp("texture", firstword(sField)) == 0)
        Parse(sField + 7, m_sTexture);
    if (stricmp("chunkName", firstword(sField)) == 0)
        Parse(sField + 9, m_sChunkName);

    if (disablepostprocessing == false)
    {
        if (stricmp("p2p", firstword(sField)) == 0)
            Parse(sField + 3, bPointToPoint);
        if (stricmp("p2p_sel", firstword(sField)) == 0)
            Parse(sField + 7, nPointToPointSel);
        if (stricmp("affectedByWind", firstword(sField)) == 0)
            Parse(sField + 14, bAffectedByWind);
        if (stricmp("m_isTinted", firstword(sField)) == 0)
            Parse(sField + 10, bTinted);
        if (stricmp("bounce", firstword(sField)) == 0)
            Parse(sField + 6, bBouncing);
        if (stricmp("random", firstword(sField)) == 0)
            Parse(sField + 6, nRandom);
        if (stricmp("inherit", firstword(sField)) == 0)
            Parse(sField + 7, bInheriting);
        if (stricmp("inheritvel", firstword(sField)) == 0)
            Parse(sField + 10, bInheritingVelocity);
        if (stricmp("inherit_local", firstword(sField)) == 0)
            Parse(sField + 13, bInheritingLocal);
        if (stricmp("splat", firstword(sField)) == 0)
            Parse(sField + 5, bSplat);
        if (stricmp("inherit_part", firstword(sField)) == 0)
            Parse(sField + 12, bInheritingPart);
        if (stricmp("bIsDistortion", firstword(sField)) == 0)
            Parse(sField + 13, bDistortion);
        if (stricmp("emitteralwaysanimates", firstword(sField)) == 0)
            Parse(sField + 21, bAlwaysAnimating);
        if (stricmp("sorttype", firstword(sField)) == 0)
            Parse(sField + 8, sSortType);

        if (bPointToPoint)
            EnablePointToPoint();
        if (nPointToPointSel == POINT_TO_POINT_SELECTED)
            EnablePointToPointSel();
        if (bAffectedByWind)
            EnableAffectedByWind();
        if (bTinted)
            EnableTinted();
        if (bBouncing)
            EnableBouncing();
        if (nRandom & RANDOM_ENABLED)
            EnableRandomStart();
        if (nRandom & RANDOM_ORDER)
            EnableRandomOrder();
        if (bInheriting)
            EnableInheriting();
        if (bInheritingVelocity)
            EnableInheritingVelocity();
        if (bInheritingLocal)
            EnableInheritingLocal();
        if (bSplat)
            EnableSplat();
        if (bInheritingPart)
            EnableInheritingPart();
        if (bDistortion)
            EnableDistortion();
        if (bAlwaysAnimating)
            EnableAlwaysAnimating();

        if (stricmp(sSortType, "emitter") == 0)
        {
            EnableSortedAsRenderable(false);
            EnableSortedAsParticle(false);
        }
        else if (stricmp(sSortType, "gob") == 0)
        {
            EnableSortedAsRenderable(true);
            EnableSortedAsParticle(false);
        }
        else if (stricmp(sSortType, "particle") == 0)
        {
            EnableSortedAsRenderable(false);
            EnableSortedAsParticle(true);
        }
        sSortType[0] = 0;

        if (stricmp("renderorder", firstword(sField)) == 0)
            Parse(sField + 11, m_nRenderOrder);
        if (stricmp("spawntype", firstword(sField)) == 0)
            Parse(sField + 9, m_nSpawnType);
        if (stricmp("update", firstword(sField)) == 0)
            Parse(sField + 6, m_sUpdate);
        if (stricmp("render", firstword(sField)) == 0)
            Parse(sField + 6, m_sRender);
        if (stricmp("blend", firstword(sField)) == 0)
            Parse(sField + 5, m_sBlend);
        if (stricmp("xgrid", firstword(sField)) == 0)
            Parse(sField + 5, m_nXGrid);
        if (stricmp("ygrid", firstword(sField)) == 0)
            Parse(sField + 5, m_nYGrid);
        if (stricmp("loop", firstword(sField)) == 0)
            Parse(sField + 4, m_nLoop);
        if (stricmp("deadspace", firstword(sField)) == 0)
            Parse(sField + 9, m_fDeadSpace);
        if (stricmp("twosidedtex", firstword(sField)) == 0)
            Parse(sField + 11, m_nTwoSidedTex);
        if (stricmp("blastRadius", firstword(sField)) == 0)
            Parse(sField + 11, m_fBlastRadius);
        if (stricmp("blastLength", firstword(sField)) == 0)
            Parse(sField + 11, m_fBlastLength);
        if (stricmp("m_bFrameBlending", firstword(sField)) == 0)
            Parse(sField + 16, m_bFrameBlending);
        if (stricmp("nDetonateCode", firstword(sField)) == 0)
            Parse(sField + 13, m_nDetonateCode);
        if (stricmp("fInitialRandomRotation", firstword(sField)) == 0)
            Parse(sField + 22, m_fInitialRandomRotation);
        if (stricmp("numBranches", firstword(sField)) == 0)
            Parse(sField + 11, m_nNumBranches);
        if (stricmp("controlptsmoothing", firstword(sField)) == 0)
            Parse(sField + 18, m_nControlPointSmoothing);
        if (stricmp("alphaStart", firstword(sField)) == 0)
            Parse(sField + 10, m_fAlphaStart);
        if (stricmp("alphaMid", firstword(sField)) == 0)
            Parse(sField + 8, m_fAlphaMid);
        if (stricmp("alphaEnd", firstword(sField)) == 0)
            Parse(sField + 8, m_fAlphaEnd);
        if (stricmp("sizeStart", firstword(sField)) == 0)
            Parse(sField + 9, m_fXSizeStart);
        if (stricmp("sizeMid", firstword(sField)) == 0)
            Parse(sField + 7, m_fXSizeMid);
        if (stricmp("sizeEnd", firstword(sField)) == 0)
            Parse(sField + 7, m_fXSizeEnd);
        if (stricmp("sizeStart_y", firstword(sField)) == 0)
            Parse(sField + 11, m_fYSizeStart);
        if (stricmp("sizeMid_y", firstword(sField)) == 0)
            Parse(sField + 9, m_fYSizeMid);
        if (stricmp("sizeEnd_y", firstword(sField)) == 0)
            Parse(sField + 9, m_fYSizeEnd);
        if (stricmp("percentStart", firstword(sField)) == 0)
            Parse(sField + 12, m_fPercentStart);
        if (stricmp("percentMid", firstword(sField)) == 0)
            Parse(sField + 10, m_fPercentMid);
        if (stricmp("percentEnd", firstword(sField)) == 0)
            Parse(sField + 10, m_fPercentEnd);
        if (stricmp("colorStart", firstword(sField)) == 0)
            Parse(sField + 10, m_vColorStart);
        if (stricmp("colorMid", firstword(sField)) == 0)
            Parse(sField + 8, m_vColorMid);
        if (stricmp("colorEnd", firstword(sField)) == 0)
            Parse(sField + 8, m_vColorEnd);
        if (stricmp("frameStart", firstword(sField)) == 0)
            Parse(sField + 10, m_fFrameStart);
        if (stricmp("frameEnd", firstword(sField)) == 0)
            Parse(sField + 8, m_fFrameEnd);
        if (stricmp("birthrate", firstword(sField)) == 0)
            Parse(sField + 9, m_fBirthRate);
        if (stricmp("bounce_co", firstword(sField)) == 0)
            Parse(sField + 9, m_fBounceCoefficient);
        if (stricmp("combinetime", firstword(sField)) == 0)
            Parse(sField + 11, m_fCombineTime);
        if (stricmp("drag", firstword(sField)) == 0)
            Parse(sField + 4, m_fDrag);
        if (stricmp("fps", firstword(sField)) == 0)
            Parse(sField + 3, m_fFramesPerSecond);
        if (stricmp("grav", firstword(sField)) == 0)
            Parse(sField + 4, m_fGravity);
        if (stricmp("lifeExp", firstword(sField)) == 0)
            Parse(sField + 7, m_fLifeTime);
        if (stricmp("mass", firstword(sField)) == 0)
            Parse(sField + 4, m_fMass);
        if (stricmp("p2p_bezier2", firstword(sField)) == 0)
            Parse(sField + 11, m_fPointToPointBezier2);
        if (stricmp("p2p_bezier3", firstword(sField)) == 0)
            Parse(sField + 11, m_fPointToPointBezier3);
        if (stricmp("particleRot", firstword(sField)) == 0)
            Parse(sField + 11, m_fParticleRotation);
        if (stricmp("randvel", firstword(sField)) == 0)
            Parse(sField + 7, m_fVelocityRandom);
        if (stricmp("spread", firstword(sField)) == 0)
            Parse(sField + 6, m_fSpread);
        if (stricmp("threshold", firstword(sField)) == 0)
            Parse(sField + 9, m_fThreshold);
        if (stricmp("velocity", firstword(sField)) == 0)
            Parse(sField + 8, m_fVelocity);
        if (stricmp("xsize", firstword(sField)) == 0)
            Parse(sField + 5, m_fXSize);
        if (stricmp("ysize", firstword(sField)) == 0)
            Parse(sField + 5, m_fYSize);
        if (stricmp("blurlength", firstword(sField)) == 0)
            Parse(sField + 10, m_fBlurLength);
        if (stricmp("lightningDelay", firstword(sField)) == 0)
            Parse(sField + 14, m_fLightningDelay);
        if (stricmp("lightningRadius", firstword(sField)) == 0)
            Parse(sField + 15, m_fLightningRadius);
        if (stricmp("lightningScale", firstword(sField)) == 0)
            Parse(sField + 14, m_fLightningScale);
        if (stricmp("lightningSubDiv", firstword(sField)) == 0)
            Parse(sField + 15, m_fLightningSubDivisions);
        if (stricmp("lightningZigzag", firstword(sField)) == 0)
            Parse(sField + 15, m_fLightningZigZag);
        if (stricmp("m_fRandomBirthRate", firstword(sField)) == 0)
            Parse(sField + 18, m_fBirthRateRandom);
        if (stricmp("targetsize", firstword(sField)) == 0)
            Parse(sField + 10, m_fTargetSize);
        if (stricmp("numcontrolpts", firstword(sField)) == 0)
            Parse(sField + 13, m_fNumControlPoints);
        if (stricmp("controlptradius", firstword(sField)) == 0)
            Parse(sField + 15, m_fControlPointRadius);
        if (stricmp("controlptdelay", firstword(sField)) == 0)
            Parse(sField + 14, m_fControlPointDelay);
        if (stricmp("tangentspread", firstword(sField)) == 0)
            Parse(sField + 13, m_fTangentSpread);
        if (stricmp("tangentlength", firstword(sField)) == 0)
            Parse(sField + 13, m_fTangentLength);
        if (stricmp("detonate", firstword(sField)) == 0)
            Parse(sField + 8, m_bDetonate);
        if (stricmp("batchpositions", firstword(sField)) == 0)
            Parse(sField + 14, m_lstBatchPositions);
    }
    MdlNode::InternalParseField(sField);
}
// PC 0x005BBAA0
void MdlNodeEmitter::InternalParseControl(char* sField, List<GenericController>& lstControllers,
                                          TightList<unsigned short>& lstControllerKeys,
                                          TightList<float>& lstControllerData)
{
    PARSE_CONTROLLER("alphaStart", &((PartEmitter*)0)->m_fAlphaStart, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("alphaMid", &((PartEmitter*)0)->m_fAlphaMid, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("alphaEnd", &((PartEmitter*)0)->m_fAlphaEnd, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("sizeStart", &((PartEmitter*)0)->m_fXSizeStart, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("sizeMid", &((PartEmitter*)0)->m_fXSizeMid, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("sizeEnd", &((PartEmitter*)0)->m_fXSizeEnd, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("sizeStart_y", &((PartEmitter*)0)->m_fYSizeStart, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("sizeMid_y", &((PartEmitter*)0)->m_fYSizeMid, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("sizeEnd_y", &((PartEmitter*)0)->m_fYSizeEnd, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("percentStart", &((PartEmitter*)0)->m_fPercentStart, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("percentMid", &((PartEmitter*)0)->m_fPercentMid, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("percentEnd", &((PartEmitter*)0)->m_fPercentEnd, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("colorStart", &((PartEmitter*)0)->m_vColorStart, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("colorMid", &((PartEmitter*)0)->m_vColorMid, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("colorEnd", &((PartEmitter*)0)->m_vColorEnd, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("frameStart", &((PartEmitter*)0)->m_fFrameStart, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("frameEnd", &((PartEmitter*)0)->m_fFrameEnd, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("birthrate", &((PartEmitter*)0)->m_fBirthRate, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("bounce_co", &((PartEmitter*)0)->m_fBounceCoefficient, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("combinetime", &((PartEmitter*)0)->m_fCombineTime, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("drag", &((PartEmitter*)0)->m_fDrag, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("fps", &((PartEmitter*)0)->m_fFramesPerSecond, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("grav", &((PartEmitter*)0)->m_fGravity, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("lifeExp", &((PartEmitter*)0)->m_fLifeTime, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("mass", &((PartEmitter*)0)->m_fMass, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("p2p_bezier2", &((PartEmitter*)0)->m_fPointToPointBezier2, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("p2p_bezier3", &((PartEmitter*)0)->m_fPointToPointBezier3, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("particleRot", &((PartEmitter*)0)->m_fParticleRotation, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("randvel", &((PartEmitter*)0)->m_fVelocityRandom, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("spread", &((PartEmitter*)0)->m_fSpread, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("threshold", &((PartEmitter*)0)->m_fThreshold, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("velocity", &((PartEmitter*)0)->m_fVelocity, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("xsize", &((PartEmitter*)0)->m_fXSize, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("ysize", &((PartEmitter*)0)->m_fYSize, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("blurlength", &((PartEmitter*)0)->m_fBlurLength, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("lightningDelay", &((PartEmitter*)0)->m_fLightningDelay, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("lightningRadius", &((PartEmitter*)0)->m_fLightningRadius, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("lightningScale", &((PartEmitter*)0)->m_fLightningScale, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("lightningSubDiv", &((PartEmitter*)0)->m_fLightningSubDivisions, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("lightningZigzag", &((PartEmitter*)0)->m_fLightningZigZag, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("m_fRandomBirthRate", &((PartEmitter*)0)->m_fBirthRateRandom, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("targetsize", &((PartEmitter*)0)->m_fTargetSize, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("numcontrolpts", &((PartEmitter*)0)->m_fNumControlPoints, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("controlptradius", &((PartEmitter*)0)->m_fControlPointRadius, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("controlptdelay", &((PartEmitter*)0)->m_fControlPointDelay, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("tangentspread", &((PartEmitter*)0)->m_fTangentSpread, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("tangentlength", &((PartEmitter*)0)->m_fTangentLength, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("detonate", &((PartEmitter*)0)->m_bDetonated, NODE_OFFSET_NONE);
    MdlNode::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}

#define DANGLYBONE_MINIMUM_LENGTH 0.01f

// PC 0x005BD9A0
void MdlNodeDanglyBone::InternalParseField(char* sField)
{
    if (disablepostprocessing == false)
    {
        if (stricmp("m_fLength", firstword(sField)) == 0)
            Parse(sField + 9, m_fLength);
        if (stricmp("m_fMass", firstword(sField)) == 0)
            Parse(sField + 7, m_fMass);
        if (stricmp("m_fRadius", firstword(sField)) == 0)
            Parse(sField + 9, m_fRadius);
        if (stricmp("m_fDampening", firstword(sField)) == 0)
            Parse(sField + 12, m_fDampening);
        if (stricmp("m_fConstraintAngle", firstword(sField)) == 0)
            Parse(sField + 18, m_fConstraintAngle);
        if (stricmp("m_fDampeningVariance", firstword(sField)) == 0)
            Parse(sField + 20, m_fDampeningVariance);
        if (stricmp("m_bLocalCollisions", firstword(sField)) == 0)
            Parse(sField + 18, m_bLocalCollisions);
        if (stricmp("m_vLocalGravity", firstword(sField)) == 0)
            Parse(sField + 15, m_vLocalGravity);
        if (stricmp("m_vGlobalGravity", firstword(sField)) == 0)
            Parse(sField + 16, m_vGlobalGravity);
        if (stricmp("m_lCollisionVolumes", firstword(sField)) == 0)
            Parse(sField + 19, m_lCollisionVolumes);
        if (m_fLength < DANGLYBONE_MINIMUM_LENGTH)
            m_fLength = DANGLYBONE_MINIMUM_LENGTH;
    }
    MdlNode::InternalParseField(sField);
}

void MdlNodeDanglyBone::InternalParseControl(char* sField, List<GenericController>& lstControllers,
    TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData)
{
    MdlNode::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}

// PC 0x005B8950
void MdlNodeCamera::InternalParseField(char* szField)
{
    MdlNode::InternalParseField(szField);
}

void MdlNodeCamera::InternalParseControl(char* sField, List<GenericController>& lstControllers,
    TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData)
{
    MdlNode::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}
void MdlNodeTrigger::InternalParseField(char* szField)
{
}

// PC 0x005BF330
void MdlNodeTriMesh::InternalParseField(char* sField)
{
    static char texname[32];
    if (stricmp("materialID", firstword(sField)) == 0)
    {
        int nMaterialID;
        Parse(sField + 10, nMaterialID);
        m_nMaterialID = nMaterialID;
    }

    if (disablepostprocessing == false)
    {
        if (m_pPostProcess == NULL)
            m_pPostProcess = new MdlNodeTriMesh_PostProcess;
        List<Vector>& lstPositions = m_pPostProcess->m_lPositions;
        List<Vector>& lstTextureCoordinates1 = m_pPostProcess->m_lTextureCoordinates1;
        List<Vector>& lstTextureCoordinates0 = m_pPostProcess->m_lTextureCoordinates0;
        List<Vector>& lstTextureCoordinates2 = m_pPostProcess->m_lTextureCoordinates2;
        List<Vector>& lstTextureCoordinates3 = m_pPostProcess->m_lTextureCoordinates3;
        List<Vector>& lstColors = m_pPostProcess->m_lColors;
        List<float>& lstVertexAlphas = m_pPostProcess->m_lVertexAlphas;
        List<MaxFace_PostProcess>& lstFaces = m_pPostProcess->m_lFaces;
        List<Vector>& lstTexIndices1 = m_pPostProcess->m_lTexIndices1;
        List<Vector>& lstTexIndices2 = m_pPostProcess->m_lTexIndices2;
        List<Vector>& lstTexIndices3 = m_pPostProcess->m_lTexIndices3;

        if (stricmp("verts", firstword(sField)) == 0)
            Parse<Vector>(sField + 5, lstPositions);
        if (stricmp("tverts", firstword(sField)) == 0)
            Parse<Vector>(sField + 6, lstTextureCoordinates0);
        BOOL bAnimateUV = FALSE;
        if (stricmp("animateuv", firstword(sField)) == 0)
            Parse(sField + 9, bAnimateUV);
        if (bAnimateUV)
            SetHasUVAnimInfo(true);
        if (HasUVAnimInfo())
        {
            Vector vDirection(m_fUVDirectionX, m_fUVDirectionY, 0.0f);
            if (stricmp("uvdirection", firstword(sField)) == 0)
                Parse(sField + 11, vDirection);
            m_fUVDirectionX = vDirection.m_fX;
            m_fUVDirectionY = vDirection.m_fY;
        }
        if (stricmp("tverts1", firstword(sField)) == 0)
            Parse<Vector>(sField + 7, lstTextureCoordinates1);
        if (stricmp("tverts2", firstword(sField)) == 0)
            Parse<Vector>(sField + 7, lstTextureCoordinates2);
        if (stricmp("tverts3", firstword(sField)) == 0)
            Parse<Vector>(sField + 7, lstTextureCoordinates3);
        if (stricmp("colors", firstword(sField)) == 0)
            Parse<Vector>(sField + 6, lstColors);
        if (stricmp("texindices1", firstword(sField)) == 0)
            Parse<Vector>(sField + 11, lstTexIndices1);
        if (stricmp("texindices2", firstword(sField)) == 0)
            Parse<Vector>(sField + 11, lstTexIndices2);
        if (stricmp("texindices3", firstword(sField)) == 0)
            Parse<Vector>(sField + 11, lstTexIndices3);
        if (stricmp("vertexalphas", firstword(sField)) == 0)
            Parse<float>(sField + 12, lstVertexAlphas);

        char sTexture[32];
        sTexture[0] = 0;
        if (stricmp("texture1", firstword(sField)) == 0)
            Parse(sField + 8, sTexture);
        if (sTexture[0] != 0)
        {
            strcpy(texname, sTexture);
            strcpy(m_sTexture1, sTexture);
        }

        if (strlen(m_sTexture1) != 0 && lstTextureCoordinates1.m_nCount > 0)
        {
            char* sPreviousField = sField;
            void* pLightMap = AurResGet(texname, ".lmt", NULL, true);
            if (pLightMap != NULL)
            {
                List<int> lstOffsets;
                sField = AurResGetNextLine();
                while (sField != NULL)
                {
                    while (*sField == ' ' || *sField == '\t')
                        ++sField;
                    if (stricmp("tverts1offset", firstword(sField)) == 0)
                        Parse<int>(sField + 13, lstOffsets);
                    if (stricmp("texture1", firstword(sField)) == 0)
                        Parse(sField + 8, sTexture);
                    sField = AurResGetNextLine();
                }
                strcpy(m_sTexture1, sTexture);
                AurResFree(pLightMap, 0);
                if (lstTextureCoordinates1.m_nCount * 4 == lstOffsets.m_nCount)
                {
                    for (int i = 0; i < lstTextureCoordinates1.m_nCount; ++i)
                    {
                        lstTextureCoordinates1[i] = (float)lstOffsets[i * 4] * lstTextureCoordinates1[i];
                        lstTextureCoordinates1[i].m_fX += lstOffsets[i * 4 + 1];
                        lstTextureCoordinates1[i].m_fY += lstOffsets[i * 4 + 2];
                        lstTextureCoordinates1[i] /= (float)lstOffsets[i * 4 + 3];
                    }
                }
            }
            sField = sPreviousField;
        }

        if (stricmp("faces", firstword(sField)) == 0)
            Parse<MaxFace_PostProcess>(sField + 5, lstFaces);
        int nShadow = m_nShadow;
        if (stricmp("shadow", firstword(sField)) == 0)
            Parse(sField + 6, nShadow);
        m_nShadow = (unsigned char)nShadow;
        if (stricmp("transparencyhint", firstword(sField)) == 0)
            Parse(sField + 16, m_nTransparencyHint);

        bool bLightMapped = IsLightMapped();
        bool bBackground = IsBackgroundGeometry();
        bool bBeaming = IsBeaming();
        bool bRender = IsMarkedRenderable();
        if (stricmp("lightmapped", firstword(sField)) == 0)
            Parse(sField + 11, bLightMapped);
        if (stricmp("m_bIsBackgroundGeometry", firstword(sField)) == 0)
            Parse(sField + 23, bBackground);
        if (stricmp("beaming", firstword(sField)) == 0)
            Parse(sField + 7, bBeaming);
        if (stricmp("render", firstword(sField)) == 0)
            Parse(sField + 6, bRender);
        SetIsLightMapped(bLightMapped);
        SetIsBackgroundGeometry(bBackground);
        SetIsBeaming(bBeaming);
        SetIsMarkedRenderable(bRender);

        if (stricmp("selfillumcolor", firstword(sField)) == 0)
            Parse(sField + 14, m_vSelfIllumColor);
        if (stricmp("alpha", firstword(sField)) == 0)
            Parse(sField + 5, m_fAlpha);
        if (stricmp("m_fTextureWCoord", firstword(sField)) == 0)
            Parse(sField + 16, m_fTextureWCoord);
        if (stricmp("m_nMaterialGroupID", firstword(sField)) == 0)
        {
            int nMaterialGroupID;
            Parse(sField + 18, nMaterialGroupID);
            m_nMaterialGroupID = nMaterialGroupID;
        }
    }
    MdlNode::InternalParseField(sField);
}

// PC 0x005BDBB0
void MdlNodeTriMesh::InternalParseControl(char* sField, List<GenericController>& lstControllers,
                                          TightList<unsigned short>& lstControllerKeys,
                                          TightList<float>& lstControllerData)
{
    PARSE_CONTROLLER("selfillumcolor", &((PartTriMesh*)0)->m_vSelfIllumColor, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("alpha", &((PartTriMesh*)0)->m_fAlpha, NODE_OFFSET_NONE);
    PARSE_CONTROLLER("m_fTextureWCoord", &((PartTriMesh*)0)->m_fTextureWCoord, NODE_OFFSET_NONE);
    MdlNode::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}

// PC 0x005BFB70
void MdlNodeWeaponTrail::InternalParseField(char* sField)
{
    bool bAdditiveBlend = false;
    bool bSplines = false;

    if (stricmp("m_fTaper", firstword(sField)) == 0)
        Parse(sField + 8, m_fTaper);
    if (stricmp("m_fSegmentInterval", firstword(sField)) == 0)
        Parse(sField + 18, m_fSegmentInterval);
    if (stricmp("m_fSegmentLife", firstword(sField)) == 0)
        Parse(sField + 14, m_fSegmentLife);
    if (stricmp("m_fMinDeltaT", firstword(sField)) == 0)
        Parse(sField + 12, m_fMinDeltaT);
    if (stricmp("m_bAdditiveBlend", firstword(sField)) == 0)
        Parse(sField + 16, bAdditiveBlend);
    if (stricmp("m_bSplines", firstword(sField)) == 0)
        Parse(sField + 10, bSplines);
    if (bAdditiveBlend)
        EnableAdditiveBlend(true);
    if (bSplines)
        EnableSplines(true);
    MdlNodeTriMesh::InternalParseField(sField);
}

void MdlNodeWeaponTrail::InternalParseControl(char* sField, List<GenericController>& lstControllers,
    TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData)
{
    MdlNodeTriMesh::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}
// PC 0x005BFCD0
void MdlNodeCloth::InternalParseField(char* sField)
{
    if (disablepostprocessing == false)
    {
        float& fWindMultiplier = m_fWindMultiplier;

        if (stricmp("friction", firstword(sField)) == 0)
            Parse(sField + 8, m_fFriction);
        if (stricmp("gravity", firstword(sField)) == 0)
            Parse(sField + 7, m_vGravity);
        if (stricmp("movableconstraints", firstword(sField)) == 0)
            Parse(sField + 18, m_lMovableConstraints);
        if (stricmp("attachments", firstword(sField)) == 0)
            Parse(sField + 11, m_lAttachments);
        if (stricmp("fixedconstraints", firstword(sField)) == 0)
            Parse(sField + 16, m_lFixedConstraints);
        if (stricmp("collisionvolumes", firstword(sField)) == 0)
            Parse(sField + 16, m_lCollisionVolumes);
        if (stricmp("accuracy", firstword(sField)) == 0)
            Parse(sField + 8, m_nAccuracy);
        if (stricmp("windmultiplier", firstword(sField)) == 0)
            Parse(sField + 14, fWindMultiplier);
    }
    MdlNodeTriMesh::InternalParseField(sField);
}

void MdlNodeCloth::InternalParseControl(char* sField, List<GenericController>& lstControllers,
    TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData)
{
    MdlNodeTriMesh::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}
// PC 0x005BFE70
void MdlNodeSkin::InternalParseField(char* sField)
{
    if (disablepostprocessing == false)
    {
        if (stricmp("weights", firstword(sField)) == 0)
            Parse<SkinVertexWeight>(sField + 7, m_lstSkinWeights);
        if (stricmp("boneconstantindices", firstword(sField)) == 0)
            Parse<int>(sField + 19, m_lstBoneConstantIndices);
    }
    MdlNodeTriMesh::InternalParseField(sField);
}

void MdlNodeSkin::InternalParseControl(char* sField, List<GenericController>& lstControllers,
    TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData)
{
    MdlNodeTriMesh::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}

// PC 0x005B8960
void MdlNodeReference::InternalParseField(char* sField)
{
    if (disablepostprocessing == false)
    {
        if (stricmp("refModel", firstword(sField)) == 0)
            Parse(sField + 8, m_sRefModel);
        if (stricmp("reattachable", firstword(sField)) == 0)
            Parse(sField + 12, m_bReattachable);
        if (stricmp("m_sStartAnimation", firstword(sField)) == 0)
            Parse(sField + 17, m_sStartAnimation);
        if (stricmp("m_fRandomSpeed", firstword(sField)) == 0)
            Parse(sField + 14, m_fRandomSpeed);
        if (stricmp("m_fRandomStartTime", firstword(sField)) == 0)
            Parse(sField + 18, m_fRandomStartTime);
        if (stricmp("m_fScale", firstword(sField)) == 0)
            Parse(sField + 8, m_fScale);
        if (stricmp("m_sLightmapPrefix", firstword(sField)) == 0)
            Parse(sField + 17, m_sLightmapPrefix);
    }
    MdlNode::InternalParseField(sField);
}

void MdlNodeReference::InternalParseControl(char* sField, List<GenericController>& lstControllers,
    TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData)
{
    MdlNode::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}

// PC 0x005BFEF0
void MdlNodeAABB::InternalParseField(char* sField)
{
    if (disablepostprocessing == false)
    {
        if (stricmp("aabb", firstword(sField)) == 0)
            Parse(sField + 4, m_pAABBTree);
    }
    if (stricmp("puddlefaces", firstword(sField)) == 0)
        Parse<float>(sField + 11, m_lPuddleFaces);
    MdlNodeTriMesh::InternalParseField(sField);
}

void MdlNodeAABB::InternalParseControl(char* sField, List<GenericController>& lstControllers,
    TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData)
{
    MdlNodeTriMesh::InternalParseControl(sField, lstControllers, lstControllerKeys, lstControllerData);
}

// PC 0x005BDDD0
void MdlNodeAnim::InternalParseField(char* sField)
{
    if (disablepostprocessing == false)
    {
        if (stricmp("visemeindex", firstword(sField)) == 0)
            Parse(sField + 11, m_nVisemeIndex);
    }
    if (disablepostprocessing == false)
    {
        if (stricmp("sensitive", firstword(sField)) == 0)
            Parse(sField + 9, g_ModelParsingFlags.m_nSensitive);

        if (m_nAnimatedNodeType == MDLNODE_BASE_ID)
            MdlNode::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_LIGHT_ID)
            MdlNodeLight::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_AABB_ID)
            MdlNodeTriMesh::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_CAMERA_ID)
            MdlNode::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_EMITTER_ID)
            MdlNodeEmitter::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_REFERENCE_ID)
            MdlNode::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_SKIN_ID)
            MdlNodeTriMesh::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_TRIGGER_ID)
            MdlNode::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_TRIMESH_ID)
            MdlNodeTriMesh::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_WEAPONTRAIL_ID)
            MdlNodeTriMesh::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_GOB_ID)
            MdlNodeGob::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_COLLISION_ID)
            ;
        else if (m_nAnimatedNodeType == MDLNODE_COLLISIONSPHERE_ID)
            MdlNode::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_COLLISIONCAPSULE_ID)
            MdlNode::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_COLLISIONLOZENGE_ID)
            MdlNode::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_CLOTH_ID)
            MdlNodeTriMesh::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
        else if (m_nAnimatedNodeType == MDLNODE_DANGLYBONE_ID)
            MdlNode::InternalParseControl(sField, m_lControllers, m_lControllerKeys, m_lControllerData);
    }
    MdlNode::InternalParseField(sField);
}
// PC 0x005BDF90
MdlNode* ParseNode(char* sField, MaxTree* pTree)
{
    char sType[64];
    char sName[64];
    MdlNode* pNode;
    CNodeMaterial** ppMaterial = 0;
    unsigned int* pnMaterialID = 0;
    sscanf(sField, "%s %s", sType, sName);
    if (stricmp(sType, "camera") == 0)
        pNode = new MdlNodeCamera(sName);
    else if (stricmp(sType, "emitter") == 0)
        pNode = new MdlNodeEmitter(sName);
    else if (stricmp(sType, "light") == 0)
        pNode = new MdlNodeLight(sName);
    else if (stricmp(sType, "trimesh") == 0)
    {
        pNode = new MdlNodeTriMesh(sName);
        ppMaterial = &pNode->AsMdlNodeTriMesh()->m_pNodeMaterial;
        pnMaterialID = &pNode->AsMdlNodeTriMesh()->m_nMaterialID;
    }
    else if (stricmp(sType, "cloth") == 0)
    {
        pNode = new MdlNodeCloth(sName);
        ppMaterial = &pNode->AsMdlNodeCloth()->m_pNodeMaterial;
        pnMaterialID = &pNode->AsMdlNodeCloth()->m_nMaterialID;
    }
    else if (stricmp(sType, "reference") == 0)
        pNode = new MdlNodeReference(sName);
    else if (stricmp(sType, "aabb") == 0)
        pNode = new MdlNodeAABB(sName);
    else if (stricmp(sType, "skin") == 0)
    {
        pNode = new MdlNodeSkin(sName);
        ppMaterial = &pNode->AsMdlNodeTriMesh()->m_pNodeMaterial;
        pnMaterialID = &pNode->AsMdlNodeTriMesh()->m_nMaterialID;
    }
    else if (stricmp(sType, "lightsaber") == 0 || stricmp(sType, "weapontrail") == 0)
    {
        pNode = new MdlNodeWeaponTrail(sName);
        ppMaterial = &pNode->AsMdlNodeTriMesh()->m_pNodeMaterial;
        pnMaterialID = &pNode->AsMdlNodeTriMesh()->m_nMaterialID;
    }
    else if (stricmp(sType, "gob") == 0)
        pNode = new MdlNodeGob(sName);
    else if (stricmp(sType, "collisionsphere") == 0)
        pNode = new MdlNodeCollisionSphere(sName);
    else if (stricmp(sType, "collisioncapsule") == 0)
        pNode = new MdlNodeCollisionCapsule(sName);
    else if (stricmp(sType, "collisionlozenge") == 0)
        pNode = new MdlNodeCollisionLozenge(sName);
    else if (stricmp(sType, "danglybone") == 0)
        pNode = new MdlNodeDanglyBone(sName);
    else
        pNode = new MdlNode(sName);
    if (pTree->AsAnimation())
    {
        MdlNodeAnim* pAnimationNode = new MdlNodeAnim(sName);
        pAnimationNode->m_nAnimatedNodeType = pNode->m_nNodeType;
        MdlNode* pOldNode = pNode;
        pNode = pAnimationNode;
        ppMaterial = NULL;
        pnMaterialID = NULL;
        if (pOldNode->IsMdlNodeAABB())
            delete pOldNode->AsMdlNodeAABB();
        else if (pOldNode->IsMdlNodeCamera())
            delete pOldNode->AsMdlNodeCamera();
        else if (pOldNode->IsMdlNodeEmitter())
            delete pOldNode->AsMdlNodeEmitter();
        else if (pOldNode->IsMdlNodeLight())
            delete pOldNode->AsMdlNodeLight();
        else if (pOldNode->IsMdlNodeWeaponTrail())
            delete pOldNode->AsMdlNodeWeaponTrail();
        else if (pOldNode->IsMdlNodeReference())
            delete pOldNode->AsMdlNodeReference();
        else if (pOldNode->IsMdlNodeSkin())
            delete pOldNode->AsMdlNodeSkin();
        else if (pOldNode->IsMdlNodeTriMesh())
            delete pOldNode->AsMdlNodeTriMesh();
        else if (pOldNode->IsMdlNodeGob())
            delete pOldNode->AsMdlNodeGob();
        else if (pOldNode->IsMdlNodeCollision())
            delete pOldNode->AsMdlNodeCollision();
        else if (pOldNode->IsMdlNodeCollisionSphere())
            delete pOldNode->AsMdlNodeCollisionSphere();
        else if (pOldNode->IsMdlNodeCollisionCapsule())
            delete pOldNode->AsMdlNodeCollisionCapsule();
        else if (pOldNode->IsMdlNodeCollisionLozenge())
            delete pOldNode->AsMdlNodeCollisionLozenge();
        else if (pOldNode->IsMdlNodeCloth())
            delete pOldNode->AsMdlNodeCloth();
        else if (pOldNode->IsMdlNodeDanglyBone())
            delete pOldNode->AsMdlNodeDanglyBone();
        else if (pOldNode->IsMdlNodeAnim())
            delete pOldNode->AsMdlNodeAnim();
        else
            delete pOldNode;
    }
    pNode->m_pModel = pTree;
    g_ModelParsingFlags.m_pNode = pNode;
    strncpy(g_ModelParsingFlags.m_sNodeName, sName, sizeof(g_ModelParsingFlags.m_sNodeName));
    bool bEndNode = false;
    while (!bEndNode)
    {
        char* sLine = AurResGetNextLine();
        if (sLine == NULL)
            bEndNode = true;
        else
        {
            while (*sLine == ' ' || *sLine == '\t')
                sLine++;
            if (strncmp(sLine, "endnode", 7) == 0)
                bEndNode = true;
            else
                pNode->ParseFieldDispatch(sLine);
        }
    }
    g_ModelParsingFlags.m_nSensitive = -1;
    if (pnMaterialID != NULL && *pnMaterialID != (unsigned int)-1)
    {
        *ppMaterial = g_pMaterialLibrary->GetLocalMaterial(*pnMaterialID);
        if (*ppMaterial != NULL)
            *pnMaterialID = (*ppMaterial)->m_nMaterialID;
    }

    if (pNode->m_pModel->AsModel())
    {
        char* sNodeName = new char[strlen(sName) + 1];
        strcpy(sNodeName, sName);
        pNode->m_pModel->AsModel()->m_lNames.Add(sNodeName);
        pNode->m_nIndex = pNode->m_pModel->AsModel()->m_lNames.m_nCount - 1;
    }
    else
    {
        int i = ((Model*)pNode->m_pModel->AsAnimation()->m_pBinaryData)->m_lNames.m_nCount;
        while (i--)
        {
            if (stricmp(((Model*)pNode->m_pModel->AsAnimation()->m_pBinaryData)->m_lNames[i],
                        sName) == 0)
            {
                pNode->m_nIndex = i;
                break;
            }
        }
        if (i == -1)
        {
            char* sNodeName = new char[strlen(sName) + 1];
            strcpy(sNodeName, sName);
            ((Model*)pNode->m_pModel->AsAnimation()->m_pBinaryData)->m_lNames.Add(sNodeName);
            pNode->m_nIndex =
                ((Model*)pNode->m_pModel->AsAnimation()->m_pBinaryData)->m_lNames.m_nCount - 1;
        }
    }

    if (pNode->m_pParentNode == NULL && pTree->m_pRootNode != pNode)
        throw 0;
    pNode->m_nNodeID = (short)pTree->m_nNodeCount;
    pTree->m_nNodeCount++;
    if (disablepostprocessing == false)
        pNode->PostProcessDispatch(0, NULL);
    g_ModelParsingFlags.m_pNode = NULL;
    g_ModelParsingFlags.m_sNodeName[0] = 0;
    return pNode;
}
// PC 0x005BEA10
void MaxTree::InternalParseField(char* sField)
{
    if (strncmp(sField, "node", 4) == 0)
        ParseNode(sField + 4, this);
}
// PC 0x005BEA40
void Model::InternalParseField(char* sField)
{
    if (stricmp("radius", firstword(sField)) == 0)
        Parse(sField + 6, m_fRadius);
    if (stricmp("bmin", firstword(sField)) == 0)
        Parse(sField + 4, m_vBoundingMin);
    if (stricmp("bmax", firstword(sField)) == 0)
        Parse(sField + 4, m_vBoundingMax);
    return MaxTree::InternalParseField(sField);
}
// PC 0x005BEB10
void Animation::InternalParseField(char* sField)
{
    char sName[128];

    if (strncmp("animlength", sField, 10) == 0)
    {
        sscanf(sField + 10, "%s %f", sName, &m_fLength);
    }
    if (strncmp("event", sField, 5) == 0)
    {
        EventKey key;
        int nCharacters;
        if (sscanf(sField + 5, "%f %s%n %d", &key.m_fTime, key.m_sEvent, &nCharacters, &key.m_nFlags) == 2)
            key.m_nFlags = 0;
        int i;
        for (i = 0; i < m_lEvents.m_nCount && key.m_fTime > m_lEvents[i].m_fTime; i++)
        {
        }
        m_lEvents.Insert(key, i);
    }
    if (stricmp("length", firstword(sField)) == 0)
        Parse(sField + 6, m_fLength);
    if (stricmp("transtime", firstword(sField)) == 0)
        Parse(sField + 9, m_fTransitionTime);
    if (stricmp("animroot", firstword(sField)) == 0)
        Parse(sField + 8, m_sAnimRoot);
    if (stricmp("isGobAnimation", firstword(sField)) == 0)
        Parse(sField + 14, m_bGobAnimation);
    if (stricmp("sensitive", firstword(sField)) == 0)
        Parse(sField + 9, m_bSensitive);
    return MaxTree::InternalParseField(sField);
}

void ImportMaxTree(char* sArguments, MaxTree* pTree)
{
    char sAnimRoot[64];

    char* sLine;
    while ((sLine = skipspace(AurResGetNextLine())) != 0)
    {
        if (strncmp(sLine, "done", 4) == 0 || strncmp(sLine, "end", 3) == 0)
            break;
        if (stricmp("sModelAnimationRootName", firstword(sLine)) == 0)
            Parse(sLine + 23, sAnimRoot);
        pTree->m_pfnParseField(pTree, sLine);
    }

    Model* pModel = pTree->AsModel();
    if (pModel != NULL)
    {
        if (pModel->m_pRootNode)
            pModel->m_pRootNode->ReorderChildren();
        pModel->m_pBinaryData = FindMdlNode(pTree, sAnimRoot);
        if (pModel->m_pBinaryData == NULL)
            pModel->m_pBinaryData = pModel->m_pRootNode;
    }
}

void newanim(char* sArguments)
{
    char sName[64];
    char sModel[64];

    sscanf(sArguments, "%s %s", sName, sModel);
    Animation* pAnimation = new Animation(sName);
    g_ModelParsingFlags.m_pModel->m_lAnimations.Add(pAnimation);
    pAnimation->m_pBinaryData = (unsigned char*)g_ModelParsingFlags.m_pModel;

    ModelParsingFlags savedFlags(g_ModelParsingFlags);
    g_ModelParsingFlags.m_pAnimation = pAnimation;
    ImportMaxTree(sArguments, pAnimation);
    pAnimation->PostProcess();
    g_ModelParsingFlags.Copy(savedFlags);
    pAnimation->SynchronizeTree(g_ModelParsingFlags.m_pModel);
}

ModelParsingFlags& ModelParsingFlags::operator=(const ModelParsingFlags& other)
{
    Copy(other);
    return *this;
}

void newtransitionsnap(char* sArguments)
{
    TransitionSnap_PostProcess* pSnap = new TransitionSnap_PostProcess;
    char* sLine;
    while ((sLine = skipspace(AurResGetNextLine())) != 0)
    {
        if (strnicmp(sLine, "endtransitionsnap", 17) == 0)
        {
            g_ModelParsingFlags.m_lTransitionSnaps.Add(pSnap);
            return;
        }
        pSnap->ParseField(sLine);
    }
    delete pSnap;
}

void newmodel(char* sArguments)
{
    g_ModelParsingFlags.m_pModel = new Model(sArguments);
}

void donemodel(char* sArguments)
{
}

void beginmodelgeom(char* sArguments)
{
    if (g_ModelParsingFlags.m_pModel->m_pSupermodel)
    {
        g_ModelParsingFlags.m_pModel->m_nNodeCount = g_ModelParsingFlags.m_pModel->m_pSupermodel->m_nNodeCount + 1;
    }
    ImportMaxTree(sArguments, g_ModelParsingFlags.m_pModel);
    g_ModelParsingFlags.m_pModel->SynchronizeTree(g_ModelParsingFlags.m_pModel->m_pSupermodel);
}

void beginmodelmat(char* sArguments)
{
    char* sLine;
    while ((sLine = skipspace(AurResGetNextLine())) != 0)
    {
        if (strncmp(sLine, "donemodelmat", 12) == 0 || strncmp(sLine, "endmaterial", 11) == 0)
            break;
        g_pMaterialLibrary->InternalParseField(sLine);
    }
}

void classification(char* sType)
{
    if (stricmp(sType, "shockdistortion") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bSceneHitDisabled = 1;
    }
    if (stricmp(sType, "heatdistortion") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bSceneHitExcluded = 1;
    }
    else if (stricmp(sType, "character") == 0 || stricmp(sType, "bob") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bCharacter = 1;
    }
    else if (stricmp(sType, "ambient") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bSkipVisibilityCheck = 1;
    }
    else if (stricmp(sType, "effect") == 0 || stricmp(sType, "effects") == 0 || stricmp(sType, "track") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bEmitterBounds = 1;
    }
    else if (stricmp(sType, "door") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bDoor = 1;
    }
    else if (stricmp(sType, "lightsaber") == 0 || stricmp(sType, "weapontrail") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bRenderEarly = 1;
    }
    else if (stricmp(sType, "item") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bAlternateShadowCaster = 1;
    }
    else if (stricmp(sType, "room") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bAllRooms = 1;
    }
    else if (stricmp(sType, "placeable") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bHitFilterOverride = 1;
    }
    else if (stricmp(sType, "artplaceable") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bNoSceneAmbient = 1;
    }
    else if (stricmp(sType, "shadow") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bShadow = 1;
    }
    else if (stricmp(sType, "mergevertices") == 0)
    {
        g_ModelParsingFlags.m_bMergeAsciiVertices = 1;
    }
    else if (stricmp(sType, "shadowreceiver") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bRenderAsScenery = 1;
    }
    else if (stricmp(sType, "selector") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bSelector = 1;
    }
    else if (stricmp(sType, "renderafteremitters") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bTransparentLast = 1;
    }
}

void secondaryclassification(char* sType)
{
    if (stricmp(sType, "sensitive") == 0)
    {
        g_ModelParsingFlags.m_pModel->m_Classification.m_bNoQuaternionCompression = 1;
    }
}

void TransitionSnap_PostProcess::ParseField(char* sField)
{
    if (stricmp("position", firstword(sField)) == 0)
        Parse(sField + 8, m_vPosition);
    if (stricmp("orientation", firstword(sField)) == 0)
        Parse(sField + 11, m_qOrientation);
    if (stricmp("child", firstword(sField)) == 0)
        Parse(sField + 5, m_sFirstNode);
    if (stricmp("parent", firstword(sField)) == 0)
        Parse(sField + 6, m_sSecondNode);
}

void ignorefog(char* sArguments)
{
    int nIgnore;

    sscanf(sArguments, "%d", &nIgnore);
    if (nIgnore == 1)
    {
        g_ModelParsingFlags.m_pModel->m_bModelOptionEnabled = 0;
    }
}

void castshadows(char* sArguments)
{
    int nShadowMode;

    sscanf(sArguments, "%d", &nShadowMode);
    g_ModelParsingFlags.m_pModel->m_nShadowMode = nShadowMode;
}

// PC 0x005B7DB0
Model* BinarySearchModel(char* sName, int nFirst, int nLast)
{

    while (nLast >= nFirst)
    {
        int nMiddle = (nFirst + nLast) / 2;
        int nCompare = stricmp(sName, Models[nMiddle]->m_sName);
        if (nCompare == 0)
        {
            return Models[nMiddle];
        }
        if (nCompare < 0)
        {
            nLast = nMiddle - 1;
        }
        else
        {
            nFirst = nMiddle + 1;
        }
    }

    return NULL;
}
// PC 0x005B7E10
Model* BinaryFindModel(char* sName)
{
    int nLast = Models.m_nCount - 1;

    return BinarySearchModel(sName, 0, nLast);
}

// PC 0x005BED70
void BinaryInsertModel(Model* pModel, int nFirst, int nLast)
{

    while (nLast >= nFirst)
    {
        int nMiddle = (nFirst + nLast) / 2;
        if (stricmp(pModel->m_sName, Models[nMiddle]->m_sName) < 0)
            nLast = nMiddle - 1;
        else
            nFirst = nMiddle + 1;
    }
    Models.Insert(pModel, nFirst);
}

// PC 0x005B8AE0
void RemoveModel(Model* pModel)
{
    int nIndex = Models.IndexOf(pModel);
    if (nIndex >= 0)
    {
        Models.DelIndex(nIndex);
        if (Models.m_nCount == 0)
            Models.SetSize(0);
    }
}

// PC 0x005BEDD0
void InsertModel(Model* pModel)
{
    BinaryInsertModel(pModel, 0, Models.m_nCount - 1);
}

// PC 0x005BFFD0
Model* FindModel(char* sName)
{
    if (sName == NULL || stricmp(sName, "NULL") == 0 || *sName == 0)
        return NULL;

    int nLast = Models.m_nCount - 1;
    Model* pModel = BinarySearchModel(sName, 0, nLast);
    if (pModel == NULL)
    {
        ModelParsingFlags savedFlags(g_ModelParsingFlags);
        g_ModelParsingFlags.Clear();
        IODispatcher* pDispatcher = IODispatcher::GetRef();
        MaxTree* pTree = pDispatcher->ReadSync(sName);
        if (pTree != NULL)
        {
            pModel = pTree->AsModel();
            if (pModel != NULL)
            {
                if (stricmp(pModel->m_sName, sName) != 0)
                {
                    char sBuffer[512];
                    sprintf(sBuffer, "Model name is different from file name: filename=%s, modelname=%s",
                            sName, pModel->m_sName);
                    pModel = NULL;
                }
                else
                {
                    PostProcessModel(pModel);
                }
            }
        }
        g_ModelParsingFlags.Copy(savedFlags);
    }
    return pModel;
}
// PC 0x005C0110
Model* LoadModel(FILE* pModelFile, FILE* pVertexFile, FILE* pExtraFile)
{
    if (pModelFile == NULL)
        return NULL;

    Model* pModel = 0;
    ModelParsingFlags savedFlags(g_ModelParsingFlags);
    g_ModelParsingFlags.Clear();
    IODispatcher* pDispatcher = IODispatcher::GetRef();
    MaxTree* pTree = pDispatcher->ReadSync(pModelFile, pVertexFile, pExtraFile);
    if (pTree != NULL)
        pModel = pTree->AsModel();
    if (pModel != NULL)
    {
        for (int i = 0; i < Models.m_nCount; i++)
        {
            if (Models[i] != pModel && stricmp(Models[i]->m_sName, pModel->m_sName) == 0)
            {
                delete pModel;
                pModel = Models[i];
                goto Finished;
            }
        }
        PostProcessModel(pModel);
    }
Finished:
    g_ModelParsingFlags.Copy(savedFlags);
    return pModel;
}

char* setsupermodel(char* sArguments)
{
    char sModel[64];
    char sSuperModel[64];

    if (lastsupermodelname == NULL && uselastsupermodelname)
    {
        lastsupermodelname = new char[64];
    }
    sscanf(sArguments, "%s%s", sModel, sSuperModel);
    if (g_ModelParsingFlags.m_pModel->m_pSupermodel)
    {
        g_ModelParsingFlags.m_pModel->m_pSupermodel->DelRef(g_ModelParsingFlags.m_pModel);
    }
    strcpy(g_ModelParsingFlags.m_pModel->m_sSuperModel, sSuperModel);
    Model* pSuperModel = FindModel(sSuperModel);
    if (pSuperModel == NULL && stricmp(sSuperModel, "NULL") != 0)
    {
        char sBuffer[256];
        sprintf(sBuffer, "Supermodel %s could not be found!!\n", sSuperModel);
    }
    if (pSuperModel == g_ModelParsingFlags.m_pModel)
    {
        pSuperModel = NULL;
    }
    g_ModelParsingFlags.m_pModel->m_pSupermodel = pSuperModel;
    if (lastsupermodelname)
    {
        strcpy(lastsupermodelname, sSuperModel);
    }
    if (g_ModelParsingFlags.m_pModel->m_pSupermodel)
    {
        g_ModelParsingFlags.m_pModel->m_pSupermodel->AddRef(g_ModelParsingFlags.m_pModel);
    }
    return "done";
}

char* setskinstump(char* sArguments)
{
    char sModel[64];

    sscanf(sArguments, "%s%s%s%s", sModel, g_ModelParsingFlags.m_sSkinStumpModel,
           g_ModelParsingFlags.m_sSkinStumpNode, g_ModelParsingFlags.m_sSkinStumpAttachNode);
    return "done";
}

char* setanimationscale(char* sArguments)
{
    float fScale = 1.0f;

    sscanf(sArguments, "%f", &fScale);
    g_ModelParsingFlags.m_pModel->m_fAnimationScale = fScale;
    return "done";
}

// PC 0x005BFF70
ModelParsingFlags::ModelParsingFlags(const ModelParsingFlags& other)
{
    Copy(other);
}

// PC 0x005BEDF0
void ModelParsingFlags::Copy(const ModelParsingFlags& other)
{
    Clear();
    m_pModel = other.m_pModel;
    m_pNode = other.m_pNode;
    m_pAnimation = other.m_pAnimation;
    m_bMergeAsciiVertices = other.m_bMergeAsciiVertices;
    m_nSensitive = other.m_nSensitive;
    memcpy(m_sNodeName, other.m_sNodeName, sizeof(m_sNodeName));
    memcpy(m_sSkinStumpModel, other.m_sSkinStumpModel, sizeof(m_sSkinStumpModel));
    memcpy(m_sSkinStumpNode, other.m_sSkinStumpNode, sizeof(m_sSkinStumpNode));
    memcpy(m_sSkinStumpAttachNode, other.m_sSkinStumpAttachNode, sizeof(m_sSkinStumpAttachNode));
    int nCount = other.m_lTransitionSnaps.m_nCount;
    m_lTransitionSnaps.SetSize(nCount);
    for (int i = 0; i < m_lTransitionSnaps.m_nCount; i++)
    {
        m_lTransitionSnaps[i] = new TransitionSnap_PostProcess(*other.m_lTransitionSnaps[i]);
    }
}

// PC 0x005B8B70
void ModelParsingFlags::Clear()
{
    m_pModel = NULL;
    m_pNode = NULL;
    m_pAnimation = NULL;
    m_bMergeAsciiVertices = 0;
    m_nSensitive = -1;
    m_sNodeName[0] = 0;
    m_sSkinStumpModel[0] = 0;
    m_sSkinStumpNode[0] = 0;
    m_sSkinStumpAttachNode[0] = 0;
    for (int i = 0; i < m_lTransitionSnaps.m_nCount; i++)
    {
        if (m_lTransitionSnaps[i] != NULL)
            delete m_lTransitionSnaps[i];
    }
    m_lTransitionSnaps.SetSize(0);
}
