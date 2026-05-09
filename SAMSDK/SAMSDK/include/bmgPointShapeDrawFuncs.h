/* -*- mode: c++ -*- */
#ifndef bmgPointShapeDrawFuncs_h
#define bmgPointShapeDrawFuncs_h

//
// Begin local includes
//
#include <bmgShape.h>

//
// SECTION: Forward declarations
//

void bmgDrawPoint1Nd(
    const bmgShape* gshape,
    unsigned int                     faceIndex,
    unsigned int                     edgeIndex,
    const utiCoordCont3D& Coord,
    const utiCoordCont3D& elemCoord,
    const odiCQuaternion3dDataArray* rotation,
    const int* connect,
    const odiCScalarDataArray* scalar,
    void* supplementData,
    const odiCScalarDataArray* cutScalar,
    const bmgShpUserOptions& userOptions,
    bmgShpRenderBuffer& buffer);


//
// SECTION: Class definition
//

class bmgPointShapeDrawFuncs
{

public:
    bmgPointShapeDrawFuncs();
    ~bmgPointShapeDrawFuncs();

    void SetShapeData(bmgShape& shape);
};


#endif // #ifndef bmgPointShapeDrawFuncs_h