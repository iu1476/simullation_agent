/* -*- mode: c++ -*- */
#ifndef skcUtils_h
#define skcUtils_h

//
// Forward Declarations
//

//
// Includes
//

// Begin local includes
#include <gslMatrix.h>
// End local includes

struct caxEDGE;
class gslPoint;
class skcGeom;
class skcVertex;
class skcSketch;

gslMatrix skcConvert2DTransformMatInto3D(double mat[3][3]);

bool skcGetParamFromPoint(
	const caxEDGE* edge,
	const gslPoint& approxPoint,
	bool normalized,
	double& param,
	gslPoint& exactPoint
);

gslPoint skcGetPointFromParam(
	const caxEDGE* edge,
	double param,
	bool normalized
);

bool skcGetNearPointsOnEdges(
	const skcGeom* e1,
	const skcGeom* e2,
	gslPoint& p1,
	gslPoint& p2
);

bool skcGetPointFromArcLengthDistance(
	const skcGeom* e1,
	const gslPoint& start,
	double dist,
	bool is_percent,
	gslPoint& p1
);


const skcVertex* skcGetCommonVertex(const skcGeom* e1, const skcGeom* e2, const skcSketch* sketch);

skcSketch* skcCreateSketchWithXYAxis(const gslMatrix* mat = NULL);

// find if vertex is directly/indirectly connected to single or multiple geoms
bool skcIsVertexConnectedToSingleGeom(const skcVertex* vrt, const skcSketch* sketch);

float skcGetViewportToWorldScale(const g3dPoint&);

#endif // #ifdef skcUtils_h