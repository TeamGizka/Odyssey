#include "Vector.h"
#include "../BaseClasses/ByteSwap.h"
#include "../Logging.h"
#include <istream>

namespace Math
{

void Color4f::ByteSwap()
{
    ECBase::ByteSwap((int*)this, 4);
}

// PC 0x004EDD00
void ByteSwap(Color4f* a_pValues, unsigned int a_nCount)
{
    for (unsigned int i = 0; i < a_nCount; i++)
    {
        a_pValues[i].ByteSwap();
    }
}

// PC 0x004EDD30
std::wistream& operator>>(std::wistream& sStream, Color4f& cColor)
{
    sStream >> cColor.r;
    sStream >> cColor.g;
    sStream >> cColor.b;
    sStream >> cColor.a;
    return sStream;
}

// PC 0x004EDD70
float WrapDegrees(float fDegrees, float fMinDegrees, float fMaxDegrees)
{
    EC_ASSERT(fMaxDegrees - fMinDegrees >= 360.0, L"min and max degrees must span at least 360 degrees");
    float fResult = fDegrees;
    while (fResult < fMinDegrees)
    {
        fResult += 360.0;
    }
    while (fResult > fMaxDegrees)
    {
        fResult -= 360.0;
    }
    return fResult;
}

} // namespace Math
