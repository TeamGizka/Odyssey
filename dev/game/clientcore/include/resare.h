#ifndef RESARE_H
#define RESARE_H

#include "resgff.h"

#define RESTYPE_ARE 2012

class CResARE : public CResGFF
{
public:
    CResARE(const CResRef& cResRef);
};

#endif // RESARE_H
