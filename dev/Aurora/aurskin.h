#ifndef AURSKIN_H
#define AURSKIN_H

#include <xmmintrin.h>
#include "aurmodel.h"

//
struct SkinBoneRow
{
    SkinBoneRow() { m_vRow = _mm_set_ps1(0.0f); }

    __m128 m_vRow;
};

//
extern SkinBoneRow g_vbones[SKIN_BONE_CONSTANT_COUNT];

#endif
