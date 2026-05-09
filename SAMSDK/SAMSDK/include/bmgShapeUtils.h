/* -*- mode: c++ -*- */
#ifndef bmgShapeUtils_h
#define bmgShapeUtils_h
//
// Begin local includes
//
#include <odiCTypes.h>


//
// SECTION: Forward declarations
//
class shpShape;
class bmgShape;
class g3dPoint;
class g3dVector;
class utiCoordCont3D;
class bmgShpUserOptions;
class bmgShpRenderBuffer;

//
// SECTION: Class definition
//

class bmgShapeUtils
{

public:

	static void G3dPtMaxMin(
		g3dPoint& bBoxMin,
		g3dPoint& bBoxMax,
		const g3dPoint& curPt);

	static bool  QuadFaceNormal(
		const g3dPoint* pointList,
		g3dVector& quadNormal);

	static bool  QuadFaceNormals(
		float* pts,
		int numQuads,
		unsigned int* faceCon,
		float* nrm);

	static void GenericDrawFilledElem(
		const bmgShape* theGShape,
		unsigned int                     faceIndex,
		unsigned int                     edgeIndex,
		const utiCoordCont3D& orgCoord,
		const utiCoordCont3D& curCoord,
		const odiCQuaternion3dDataArray* rotation,
		const  int* connect,
		const odiCScalarDataArray* scalar,
		void* supplementData,
		const odiCScalarDataArray* cutScalar,
		const bmgShpUserOptions& userOptions,
		bmgShpRenderBuffer& buffer);

	static void GenericDrawWireframe(
		const bmgShape* theGShape,
		unsigned int                     faceIndex,
		unsigned int                     edgeIndex,
		const utiCoordCont3D& orgCoord,
		const utiCoordCont3D& curCoord,
		const odiCQuaternion3dDataArray* rotation,
		const int* connect,
		const odiCScalarDataArray* scalar,
		void* supplementData,
		const odiCScalarDataArray* cutScalar,
		const bmgShpUserOptions& userOptions,
		bmgShpRenderBuffer& buffer);

	static bool CompareVector(
		const g3dPoint& p1,
		const g3dPoint& p2);

};

#endif // #ifndef bmgShapeUtils_h
