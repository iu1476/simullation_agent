/* -*- mode: c++ -*- */
#ifndef bmgShape_h
#define bmgShape_h
//
// Begin local includes
//
#include <gnwTypes.h>
#include <g3dTypes.h>
#include <odiCTypes.h>


//
// SECTION: Forward declarations
//
class shpShape;
class bmgShape;
class g3dPoint;
class utiCoordCont3D;
class bmgShpUserOptions;
class bmgShpRenderBuffer;
class bmgBaseDrawCut;

typedef void (*bmgDrawFunc)(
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

typedef void (*bmgBBoxFunc)(
	const shpShape* theShape,
	g3dPoint& bBoxMin,
	g3dPoint& bBoxMax,
	const utiCoordCont3D& orgCoord,
	const utiCoordCont3D& curCoord,
	const odiCQuaternion3dDataArray* rotation,
	const int* connect,
	void* supplementData,
	const odiCScalarDataArray* cutScalar,
	const bmgShpUserOptions& userOptions);

typedef void (*bmgShrinkFunc)(
	const shpShape* theShape,
	const int* connect,
	const utiCoordCont3D& coord,
	float                  shrinkX,
	float                  shrinkY,
	float                  shrinkZ,
	utiCoordCont3D& shrinkCoord);

typedef void (*bmgSweepExtFunc)(
	const shpShape* theShape,
	const utiCoordCont3D& coord,
	float                  value, // angle in degrees or extrude depth
	int                    numSegments,
	utiCoordCont3D** sweepCoord);

typedef void (*bmgCaxaEdgeDrawFunc)(
	const bmgShape* theGShape,
	bool                             useInterp,
	unsigned int                     edgeIndex,
	const utiCoordCont3D& orgCoord,
	const utiCoordCont3D& curCoord,
	const odiCQuaternion3dDataArray* rotation,
	const int* connect,
	const odiCScalarDataArray* scalar,
	void* supplementData,
	const bmgShpUserOptions& userOptions,
	bmgShpRenderBuffer& buffer);

//
// SECTION: Class definition
//

class bmgShape
{
	friend class bmgARSShapeDrawFuncs;
	friend class bmgCaxaShapeDrawFuncs;
	friend class bmgPointShapeDrawFuncs;
	friend class bmgLineShapeDrawFuncs;
	friend class bmgTriShapeDrawFuncs;
	friend class bmgQuadShapeDrawFuncs;
	friend class bmgTetraShapeDrawFuncs;
	friend class bmgPrismShapeDrawFuncs;
	friend class bmgHexShapeDrawFuncs;

public:
	bmgShape(const shpShape* shp);
	~bmgShape();

	g3dPrimitiveEnum  PrimitiveG3dFaceEnum(unsigned int  faceIndex) const
	{
		return primitiveG3dFace[faceIndex];
	}
	gnwGRPrimitiveEnum  PrimitiveGnwFaceEnum(unsigned int  faceIndex) const
	{
		return primitiveGnwFace[faceIndex];
	}

	g3dPrimitiveEnum  PrimitiveG3dEdgeEnum(unsigned int  faceIndex,
		unsigned int  edgeIndex)  const
	{
		return primitiveG3dEdge[faceIndex][edgeIndex];
	}
	gnwGRPrimitiveEnum  PrimitiveGnwEdgeEnum(unsigned int  faceIndex,
		unsigned int  edgeIndex)  const
	{
		return primitiveGnwEdge[faceIndex][edgeIndex];
	}

	gnwGRPrimitiveEnum GnwPrimitiveShapeEnum() const { return gnwPrimEnum; }

	// Draw the specified edge
	void  DrawEdge(
		unsigned int                     faceIndex,
		unsigned int                     edgeIndex,
		const utiCoordCont3D& orgCoord,
		const utiCoordCont3D& curCoord,
		const odiCQuaternion3dDataArray* rotation,
		const int* connect,
		void* supplementData,
		const odiCScalarDataArray* cutScalar,
		const bmgShpUserOptions& userOptions,
		bmgShpRenderBuffer& buffer) const
	{
		edgeDrawFunc(this, faceIndex, edgeIndex, orgCoord, curCoord, rotation,
			connect, 0, supplementData, cutScalar, userOptions, buffer);
	}

	// Return status indicates whether method is implemented for class
	bool  DrawEdgeImpl() const { return edgeDrawFunc != 0; }

	// Draw all edges for an element
	void  DrawWireframeElement(
		const utiCoordCont3D& orgCoord,
		const utiCoordCont3D& curCoord,
		const odiCQuaternion3dDataArray* rotation,
		const int* connect,
		void* supplementData,
		const odiCScalarDataArray* cutScalar,
		const bmgShpUserOptions& userOptions,
		bmgShpRenderBuffer& buffer) const
	{
		elemWireDrawFunc(this, 0, 0, orgCoord, curCoord, rotation,
			connect, 0, supplementData, cutScalar, userOptions, buffer);
	}

	// Return status indicates whether method is implemented for class
	bool  DrawWireframeElementImpl() const { return elemWireDrawFunc != 0; }

	// Draw specified face.
	virtual  void  DrawFilledFace(
		unsigned int                     faceIndex,
		const utiCoordCont3D& orgCoord,
		const utiCoordCont3D& curCoord,
		const odiCQuaternion3dDataArray* rotation,
		const int* connect,
		const odiCScalarDataArray* scalar,
		void* supplementData,
		const odiCScalarDataArray* cutScalar,
		const bmgShpUserOptions& userOptions,
		bmgShpRenderBuffer& buffer) const
	{
		faceFillDrawFunc(this, faceIndex, 0, orgCoord, curCoord, rotation,
			connect, scalar, supplementData, cutScalar, userOptions, buffer);
	}

	// Return status indicates whether method is implemented for class
	bool  DrawFilledFaceImpl() const { return faceFillDrawFunc != 0; }

	// Draw a filled element.
	void  DrawFilledElement(
		const utiCoordCont3D& orgCoord,
		const utiCoordCont3D& curCoord,
		const odiCQuaternion3dDataArray* rotation,
		const int* connect,
		const odiCScalarDataArray* scalar,
		void* supplementData,
		const odiCScalarDataArray* cutScalar,
		const bmgShpUserOptions& userOptions,
		bmgShpRenderBuffer& buffer) const
	{
		elemFillDrawFunc(this, 0, 0, orgCoord, curCoord, rotation,
			connect, scalar, supplementData, cutScalar, userOptions, buffer);
	}


	// Return status indicates whether method is implemented for class
	bool  DrawFilledElementImpl() const { return elemFillDrawFunc != 0; }

	// Draw a filled exterior surface of the sweepable element.
	void  SweepFilledEdgeExterior(
		const utiCoordCont3D& orgEdgeCoord,
		const utiCoordCont3D& edgeCoord,
		bool                             useInterp,
		unsigned int                     edgeIndex,
		const odiCQuaternion3dDataArray* rotation,
		const int* connect,
		const odiCScalarDataArray* scalar,
		void* supplementData,
		const bmgShpUserOptions& userOptions,
		bmgShpRenderBuffer& buffer) const
	{
		edgeSweepDrawFunc(this, useInterp, edgeIndex, orgEdgeCoord, edgeCoord, rotation,
			connect, scalar, supplementData, userOptions, buffer);
	}

	bool  SweepFilledEdgeExteriorImpl() const { return edgeSweepDrawFunc != 0; }

	void GetBoundingBoxSize(
		g3dPoint& bBoxMin,
		g3dPoint& bBoxMax,
		const utiCoordCont3D& orgCoord,
		const utiCoordCont3D& curCoord,
		const odiCQuaternion3dDataArray* rotation,
		const int* connect,
		void* supplementData,
		const odiCScalarDataArray* cutScalar,
		const bmgShpUserOptions& userOptions) const
	{
		bBoxFunc(theShape, bBoxMin, bBoxMax, orgCoord, curCoord, rotation,
			connect, supplementData, cutScalar, userOptions);
	}
	bool  HasBoundingBoxSize() const { return bBoxFunc != 0; }

	void Shrink(
		const int* connect,
		const utiCoordCont3D& coord,
		float                  shrinkX,
		float                  shrinkY,
		float                  shrinkZ,
		utiCoordCont3D& shrinkCoord) const
	{
		shrinkFunc(theShape, connect, coord, shrinkX, shrinkY, shrinkZ, shrinkCoord);
	}

	bool CanShrink() const { return shrinkFunc != 0; }

	void Sweep(
		const utiCoordCont3D& coord,
		float                  totalAngle, // in degrees
		unsigned int           numSegments,
		utiCoordCont3D** sweepCoord) const
	{
		sweepFunc(theShape, coord, totalAngle, numSegments, sweepCoord);
	}

	bool CanSweep() const { return sweepFunc != 0; }

	void Extrude(
		const utiCoordCont3D& coord,
		float                  depth, // in degrees
		unsigned int           numSegments,
		utiCoordCont3D** extrudeCoord) const
	{
		extrudeFunc(theShape, coord, depth, numSegments, extrudeCoord);
	}

	bool CanExtrude() const { return extrudeFunc != 0; }



	const shpShape* TheShape() const { return theShape; }

	unsigned int NumFaceGeometries() const { return numFaceGeometries; }

	bmgBaseDrawCut* FillCut() const { return fillCut; }
	bmgBaseDrawCut* WireCut() const { return wireCut; }

private:
	const shpShape* theShape; // 8, 1

	gnwGRPrimitiveEnum gnwPrimEnum; // 16, 4
	g3dPrimitiveEnum   primitiveG3dFace[6]; // 20, 5; ...
	g3dPrimitiveEnum   primitiveG3dEdge[6][4]; // 44, 11...
	gnwGRPrimitiveEnum primitiveGnwFace[6]; // 140, 35
	gnwGRPrimitiveEnum primitiveGnwEdge[6][4]; // 164, 41

	unsigned int numFaceGeometries; // 260, 65

	bmgDrawFunc edgeDrawFunc; // 264, 33
	bmgDrawFunc elemWireDrawFunc; // 272, 34
	bmgDrawFunc elemFillDrawFunc; // 280, 35
	bmgDrawFunc faceFillDrawFunc; // 288, 36
	bmgBBoxFunc bBoxFunc; // 296, 37
	bmgShrinkFunc shrinkFunc; // 304, 38
	bmgSweepExtFunc sweepFunc; // 312, 39
	bmgSweepExtFunc extrudeFunc; // 320, 40
	bmgCaxaEdgeDrawFunc edgeSweepDrawFunc; // 328, 41
	bmgBaseDrawCut* fillCut; // 336, 42
	bmgBaseDrawCut* wireCut; // 344, 43
};


#endif // #ifndef bmgShape_h