#ifndef AURSKIN_H
#define AURSKIN_H

#include <xmmintrin.h>
#include "aurmodel.h"

// One row of a bone's matrix as the vertex programs take it; starts at zero.
struct SkinBoneRow
{
    SkinBoneRow() { m_vRow = _mm_set_ps1(0.0f); }

    __m128 m_vRow;
};

// The rows of the skin being drawn, shared with the shadow projection.
extern SkinBoneRow g_vbones[SKIN_BONE_CONSTANT_COUNT];

#endif
