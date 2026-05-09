/* -*- mode: c++ -*- */
#ifndef dtmFDatumEnums_h
#define dtmFDatumEnums_h

//
// Begin Local Includes
//

enum dtmFCoordinateSysTypeEnm 
{
    dtmF_UnknownCsys = 0,
    dtmF_Cartesian = 1,
    dtmF_Cylindrical,
    dtmF_Spherical 
};

enum dtmFPrincipalPlaneEnm 
{
    dtmF_UnknownPlane = 0,
    dtmF_XYPlane = 1,
    dtmF_YZPlane,
    dtmF_XZPlane 
};

enum dtmFPrincipalAxisEnm 
{
    dtmF_UnknownAxis = 0,
    dtmF_XAxis = 1,
    dtmF_YAxis,
    dtmF_ZAxis
};

#endif  // #ifdef dtmFDatumEnums_h