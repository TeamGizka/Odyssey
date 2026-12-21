///////////////////////////////////////////////////////////////////////////////
//  cobjectid.cpp
//
//  The fields of an object id: object type, area, flags, wrap count and index.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cobjectid.h"

const unsigned long CObjectId::INVALID_ID = 0xFFFFFFFF;
const unsigned long CObjectId::MINOBJECTID = 0;
const unsigned long CObjectId::MAXOBJECTID = 0xFFFFFFFE;
const unsigned long CObjectId::MASK_OBJECTTYPE = 0xF8000000;
const unsigned long CObjectId::SHIFT_OBJECTTYPE = 27;
const unsigned long CObjectId::MASK_AREA = 0x07F80000;
const unsigned long CObjectId::SHIFT_AREA = 19;
const unsigned long CObjectId::MASK_DELETED = 0x00040000;
const unsigned long CObjectId::SHIFT_DELETED = 18;
const unsigned long CObjectId::MASK_PERSISTANT = 0x00020000;
const unsigned long CObjectId::SHIFT_PERSISTANT = 17;
const unsigned long CObjectId::MASK_NP_WRAP = 0x0001C000;
const unsigned long CObjectId::SHIFT_NP_WRAP = 14;
const unsigned long CObjectId::MASK_NP_INDEX = 0x00003FFF;
const unsigned long CObjectId::SHIFT_NP_INDEX = 0;
const unsigned long CObjectId::MASK_P_INDEX = 0x0001FFFF;
const unsigned long CObjectId::SHIFT_P_INDEX = 0;

const CObjectId CObjectId::INVALID_OID;
