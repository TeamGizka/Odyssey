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

    // PC 0x005F5700
    SSEVector4(float f0, float f1, float f2, float f3)
    {
        vec = _mm_set_ps(f3, f2, f1, f0);
    }

    float Sum() const
    {
        return (*this)[0] + (*this)[1] + (*this)[2] + (*this)[3];
    }
};

#endif
