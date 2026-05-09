/* -*- mode: c++ -*- */
#ifndef odiCTypes_h
#define odiCTypes_h

//
// SECTION: System Includes
//

//
// Begin local includes
//
#include <BasicConstants.h>
#include <odiCEnums.h>

typedef  int   odiCPin;

typedef  bool    odiCBooleanDataArray;
typedef  int   odiCIntegerDataArray;
typedef  float  odiCScalarDataArray;
typedef  float  odiCVector2dDataArray[2];
typedef  float  odiCVector3dDataArray[3];
typedef  float  odiCTensor2dDataArray[2];
typedef  float  odiCTensor3dDataArray[3];
typedef  float  odiCQuaternion2dDataArray[2]; // value and scalar
typedef  float  odiCQuaternion3dDataArray[4]; // x, y, z and scalar
typedef  float  odiCTensorFullComponentArray[6];
typedef  float  odiCTensorPlanarComponentArray[4];
typedef  float  odiCTensorSurfaceComponentArray[3];

// The following is used to initialize the auto compute dmag & limit variables.
static const float  odiCInitDMagAutoCompute = FLT_MAX;
static const float  odiCInitLimitAutoCompute = FLT_MAX;

// Constants used to initialize the max/min value clamps in ExtrapStation.
static const float  odiCMaxScalarClampValue = FLT_MAX;
static const float  odiCMinScalarClampValue = -FLT_MAX;

#endif