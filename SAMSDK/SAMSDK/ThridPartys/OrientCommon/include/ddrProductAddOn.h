#ifndef ddrProductAddOn_h
#define ddrProductAddOn_h

// Begin local includes

#include <omuPrimEnum.h>

enum ddrProductAddOnEnum
{
    ddr_AQUA,
    ddr_DESIGN,
    ddr_BIORID,
    ddr_CEL,
    ddr_SOLITER
};

typedef omuPrimEnum<ddrProductAddOnEnum,1> ddrProductAddOnConst;

#endif
