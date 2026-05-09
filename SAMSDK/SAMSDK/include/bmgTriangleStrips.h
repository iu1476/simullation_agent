/* -*- mode: c++ -*- */
#ifndef bmgTriangleStrips_h
#define bmgTriangleStrips_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <g3dTypes.h>
#include <bmgStrips.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//
class gdrRenderer;
class bmeFEMElemList;
class bmeFEMFaceList;

class bmgTriangleStrips : public bmgStrips
{
public:

	bmgTriangleStrips() : bmgStrips()
	{
		stripType = g3d_Tris;
	}

	bmgTriangleStrips(
		const bmeFEMFaceList* fList,
		const bmeElementClass* cls,
		bool checkOrient
	);

	virtual ~bmgTriangleStrips();
	virtual void BuildStrip(bool checkOrient, bool isLayerStrip = false);


protected:
	virtual void Draw1OrderStrips(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool shade,
		bool twoSided,
		bool cullFace,
		const g3dElemAttr* const* elemClassAttr,
		const g3dColorArray& colorArray,
		const g3dColor& currentColor,
		g3dElemAttrIndex colorTypeIndex,
		bool isCut
	) const;
	virtual void Draw1OrderSingles(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool shade,
		bool twoSided,
		bool cullFace,
		const g3dElemAttr* const* elemClassAttr,
		const g3dColorArray& colorArray,
		const g3dColor& currentColor,
		g3dElemAttrIndex colorTypeIndex,
		int nStrips,
		int numSingles
	) const;
	virtual void Draw2OrderStrips(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool shade,
		bool twoSided,
		bool cullFace,
		const g3dElemAttr* const* elemClassAttr,
		const g3dColorArray& colorArray,
		const g3dColor& currentColor,
		g3dElemAttrIndex colorTypeIndex,
		bool isCut
	) const;
	virtual void Draw2OrderSingles(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool shade,
		bool twoSided,
		bool cullFace,
		const g3dElemAttr* const* elemClassAttr,
		const g3dColorArray& colorArray,
		const g3dColor& currentColor,
		g3dElemAttrIndex colorTypeIndex,
		int nStrips,
		int numSingles
	) const;
	virtual void DrawHOrderSingles(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool shade,
		bool twoSided,
		bool cullFace,
		const g3dElemAttr* const* elemClassAttr,
		const g3dColorArray& colorArray,
		const g3dColor& currentColor,
		g3dElemAttrIndex colorTypeIndex,
		int numPoints[6],
		int numFacets[6],
		float* coeff[6],
		int* HOConnect[6],
		int nStrips,
		int numSingles
	) const;

	virtual void Draw1OStripsNdContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		bool isComplete,
		bool isCut,
		const float* botElev,
		const float* topElev,
		bool suppressDoubleSidedShell = false
	) const;
	virtual void Draw1OSinglesNdContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		bool isComplete,
		bool softTexture,
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev,
		bool suppressDoubleSidedShell = false
	) const;
	virtual void Draw2OStripsNdContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		bool isComplete,
		bool isCut,
		const float* botElev,
		const float* topElev,
		bool suppressDoubleSidedShell = false
	) const;
	virtual void Draw2OSinglesNdContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		bool isComplete,
		bool softTexture,
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev,
		bool suppressDoubleSidedShell = false
	) const;
	virtual void DrawHOSinglesNdContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		bool isComplete,
		bool softTexture,
		int numPoints[6],
		int numFacets[6],
		float* coeff[6],
		int* HOConnect[6],
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev
	) const;

	virtual void Draw1OStripsQuiltContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		bool isCut,
		const float* botElev,
		const float* topElev,
		bool suppressDoubleSidedShell = false
	) const;
	virtual void Draw1OSinglesQuiltContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev,
		bool suppressDoubleSidedShell = false
	) const;
	virtual void Draw2OStripsQuiltContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		bool isCut,
		const float* botElev,
		const float* topElev,
		bool suppressDoubleSidedShell = false
	) const;
	virtual void Draw2OSinglesQuiltContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev,
		bool suppressDoubleSidedShell = false
	) const;
	virtual void DrawHOSinglesQuiltContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		int numPoints[6],
		int numFacets[6],
		float* coeff[6],
		int* HOConnect[6],
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev
	) const;

	virtual void Draw1OStripsProbe(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool cullFace,
		int partMapId,
		bool isCut,
		const float* botElev,
		const float* topElev
	) const;
	virtual void Draw1OSinglesProbe(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool cullFace,
		int partMapId,
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev
	) const;
	virtual void Draw2OStripsProbe(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool cullFace,
		int partMapId,
		bool isCut,
		const float* botElev,
		const float* topElev
	) const;
	virtual void Draw2OSinglesProbe(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool cullFace,
		int partMapId,
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev
	) const;
	virtual void DrawHOSinglesProbe(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool cullFace,
		int partMapId,
		int numPoints[6],
		int numFacets[6],
		float* coeff[6],
		int* HOConnect[6],
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev
	) const;

	virtual void Draw1OrderWithVertexNormals(gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		const float* vertexNormals,
		float dsfx,
		float dsfy,
		float dsfz,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool shade,
		bool twoSided,
		bool cullFace,
		const g3dElemAttr* const* elemClassAttr,
		const g3dColorArray& colorArray,
		const g3dColor& currentColor,
		g3dElemAttrIndex colorTypeIndex
	) const;

	/// Draws triangle faces on one side -
	/// above,below, or traversing according to cutMode enum
	/// of a cut for first order faces not included in strips 
	/// in fill mode  
	virtual void DrawCut1OSingles(gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		const bmgCutField* field,
		const bmeFEMElemList* stat_set,
		float refValue,
		bool triangulate,
		odpCCutModeEnm cutMode,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool shade,
		bool twoSided,
		bool cullFace,
		const g3dElemAttr* const* elemClassAttr,
		const g3dColorArray& colorArray,
		const g3dColor& currentColor,
		g3dElemAttrIndex colorTypeIndex,
		int nStrips,
		int numSingles
	) const;


	/// Draws triangle faces on one side -
	/// above,below, or traversing according to cutMode enum
	/// of a cut for second order faces not included in strips 
	/// in fill mode  
	virtual void DrawCut2OSingles(gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		const bmgCutField* field,
		const bmeFEMElemList* stat_set,
		float refValue,
		bool triangulate,
		odpCCutModeEnm cutMode,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool shade,
		bool twoSided,
		bool cullFace,
		const g3dElemAttr* const* elemClassAttr,
		const g3dColorArray& colorArray,
		const g3dColor& currentColor,
		g3dElemAttrIndex colorTypeIndex,
		int nStrips,
		int numSingles
	) const;

	/// Draws triangle faces on one side -
	/// above,below, or traversing according to cutMode enum
	/// of a cut for first order faces not included in strips 
	/// in Node Contour mode  
	virtual void DrawCut1OSinglesNdContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		const bmgCutField* field,
		const bmeFEMElemList* stat_set,
		float refValue,
		odpCCutModeEnm cutMode,
		odpCShpRefinementLevelEnm  refLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		bool isComplete,
		bool softTexture,
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev,
		bool suppressDoubleSidedShell = false
	) const;

	/// Draws triangle faces on one side -
	/// above,below, or traversing according to cutMode enum
	/// of a cut for second order faces not included in strips 
	/// in Node Contour mode - empty base class method
	virtual void DrawCut2OSinglesNdContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		const bmgCutField* field,
		const bmeFEMElemList* stat_set,
		float refValue,
		odpCCutModeEnm cutMode,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		bool isComplete,
		bool softTexture,
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev,
		bool suppressDoubleSidedShell = false
	) const;

	/// Draws triangle faces on one side -
	/// above,below, or traversing according to cutMode enum
	/// of a cut for first order faces not included in strips 
	/// in Quilt Contour mode - empty base class method
	virtual void DrawCut1OSinglesQuiltContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		const bmgCutField* field,
		const bmeFEMElemList* stat_set,
		float refValue,
		odpCCutModeEnm cutMode,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev,
		bool suppressDoubleSidedShell = false
	) const;

	/// Draws triangle faces on one side -
	/// above,below, or traversing according to cutMode enum
	/// of a cut for second order faces not included in strips 
	/// in Quilt Contour mode - empty base class method
	virtual void DrawCut2OSinglesQuiltContour(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		const bmgCutField* field,
		const bmeFEMElemList* stat_set,
		float refValue,
		odpCCutModeEnm cutMode,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		const odmDataSet* scalarSet,
		const bmgContourColor* contourMap,
		bool shade,
		bool twoSided,
		bool cullFace,
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev,
		bool suppressDoubleSidedShell = false
	) const;

	/// Draws triangle faces on one side -
	/// above,below, or traversing according to cutMode enum
	/// of a cut for first order faces not included in strips 
	/// in probe mode - empty base class method
	virtual void DrawCut1OSinglesProbe(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		const bmgCutField* field,
		const bmeFEMElemList* stat_set,
		float refValue,
		bool triangulate,
		odpCCutModeEnm cutMode,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool cullFace,
		int partMapId,
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev
	) const;

	/// Draws triangle faces on one side -
	/// above,below, or traversing according to cutMode enum
	/// of a cut for second order faces not included in strips 
	/// in probe mode - empty base class method
	virtual void DrawCut2OSinglesProbe(
		gdrRenderer& renderer,
		const utiCoordArray3D* coord,
		const utiCoordArray3D* deform,
		float dsfx,
		float dsfy,
		float dsfz,
		const bmgCutField* field,
		const bmeFEMElemList* stat_set,
		float refValue,
		bool triangulate,
		odpCCutModeEnm cutMode,
		odpCShpRefinementLevelEnm  refinementLevel,
		bool reverseFace,
		bool cullFace,
		int partMapId,
		int nStrips,
		int numSingles,
		const float* botElev,
		const float* topElev
	) const;


private:

	void FlipNormalIfNeeded(bool twoSided,
		bool perspective,
		int i,
		float eyeX,
		float eyeY,
		float eyeZ)const;

};

#endif