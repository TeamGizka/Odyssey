#ifndef MESHBUILDERGFF_H
#define MESHBUILDERGFF_H

#include "SafePointer.h"

namespace GraphicsStructures
{

class Mesh;

class MeshBuilderGFF
{
public:
    virtual ~MeshBuilderGFF();

private:
    General::SafePointer<Mesh> m_pMesh;     // [INFERRED]
};

}

#endif // MESHBUILDERGFF_H
