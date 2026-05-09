/* -*- mode: c++ -*- */

#ifndef dtuDatumEnums_h
#define dtuDatumEnums_h

//
// Begin Local Includes
//
#include <omuPrimEnum.h>


//
// Static variables
//

enum dtuDatumType
{
    dtu_DATUMINVALID = 0, 
    dtu_DATUMPOINT, 
    dtu_DATUMAXIS, 
    dtu_DATUMPLANE, 
    dtu_DATUMCSYS
};

enum dtuDatumCsysType
{
    dtu_UNKNOWN = 0, 
    dtu_CARTESIAN, 
    dtu_CYLINDRICAL, 
    dtu_SPHERICAL
};

enum dtuCsysAxisType
{
    dtu_CSYSAXISINVALID = 0, 
    dtu_CSYSAXIS1, 
    dtu_CSYSAXIS2, 
    dtu_CSYSAXIS3
};


typedef omuPrimEnum<dtuDatumType,1> dtuDatumTypeConst;
typedef omuPrimEnum<dtuDatumCsysType,1> dtuDatumCsysTypeConst;

#endif  // #ifdef dtuDatumEnums_h
