#ifndef TYPESTRINGMAP_H
#define TYPESTRINGMAP_H

#include "../Shared/BaseClasses/ECMap.h"
#include "../Shared/TlkString.h"

// The display names of the input items, one map for each kind of input; every file that includes this header
// builds its own copies, and the raw input items fill and read theirs.
static ECBase::ECMap<unsigned int, TlkString> s_mStrRefStrings;
static ECBase::ECMap<unsigned int, TlkString> s_mStrRefOverrides;
static ECBase::ECMap<unsigned int, TlkString> s_mStrRefFeminineStrings;
static ECBase::ECMap<unsigned int, TlkString> s_mStrRefFeminineOverrides;

#endif // TYPESTRINGMAP_H
