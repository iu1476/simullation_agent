#ifndef odmBaseDefs_h
#define odmBaseDefs_h

#include <odiCTypes.h>
#include <odiCOdmEnum.h>
#include <shpTypes.h>

typedef float odmVector[3];
typedef int odmVectorPos[3];
typedef float odmTensor2d[4];
typedef float odmTensor3d[6];
typedef float odmTensor[6];
typedef float odmQuaternion[4];

const odmVector odmConstUnitVector = { 1.0, 1.0, 1.0 };
const odmVector& odmConstGetUnitVector();

#endif