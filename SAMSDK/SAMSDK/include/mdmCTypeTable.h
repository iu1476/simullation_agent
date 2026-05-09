/* -*- mode: c++ -*- */
#ifndef mdmCTypeTable_h
#define mdmCTypeTable_h


// Begin local includes

#include <mdmCFacilityTag.h>
#include <typArchitecture.h>
#include <typTypeTables.h>


extern typArchCompEntry mdmCArchEntry();


#define TYP_TIX_mdmCMouseInfo            ((TYP_FAC_mdmC << 16) | 0x1)
#define TYP_TIX_mdmCDirectManipInfo      ((TYP_FAC_mdmC << 16) | 0x2)
#define TYP_TIX_mdmCDirectManipReplyData ((TYP_FAC_mdmC << 16) | 0x3)

#endif
