#ifndef SSEVECTOR_H
#define SSEVECTOR_H
#include <fvec.h>

// Four floats given in memory order: a matrix row, a vertex component with its w, two texture coordinate pairs
class SSEVector4 : public F32vec4
{
public:
    SSEVector4(const F32vec4& vOther)
        : F32vec4(vOther)
    {
    }

    SSEVector4& operator=(const SSEVector4& vOther)
    {
        vec = vOther.vec;
        return *this;
    }

    // PC 0x005F5700
    SSEVector4(float f0, float f1, float f2, float f3)
    {
        F32vec4 vValue(f3, f2, f1, f0);
        *this = vValue;
    }

    float operator[](int nIndex) const
    {
        float fValue = F32vec4::operator[](nIndex);
        return fValue;
    }

    float GetX() const { return (*this)[0]; }
    float GetY() const { return (*this)[1]; }
    float GetZ() const { return (*this)[2]; }
    float GetW() const { return (*this)[3]; }

    float Sum() const
    {
        float fX = GetX();
        float fY = GetY();
        float fZ = GetZ();
        float fW = GetW();
        float fSum = fX + fY + fZ + fW;
        return fSum;
    }
};

#endif
