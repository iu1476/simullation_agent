#ifndef visKBasePDO_h
#define visKBasePDO_h

//Begin Local Includes
#include <odpCEnums.h>
#include <g3dColorArray.h>
#include <g3dXForm.h>
#include <visKDrawGlyphs.h>

//Forward Declarations
class visKPDOHolder;
class visKBasePDO;
class bmeMesh;
class bmeFEMElemList;
class bmeFEMNodeList;
class bmeFEMFaceList;
class bmeFEMEdgeList;
class gdrRenderer;
class g3dColor;
class bmgLineStrips;
class bmgFacetStrips;
class bmgShpUserOptions;


class visKEdgeLists
{
public:
	visKEdgeLists(const bmeMesh* mesh);
	~visKEdgeLists();
	void SetupLists(const bmeFEMElemList* elemList);
	void SetFromEdgeList(const bmeFEMEdgeList* edgeList);
	void ClearLists();
	void CleanupLists();
	void SetDisplayEdges(odpCShpVisibleEdgeEnm visEdges,
		odpCShpVisibleEdgeEnm visBelowEdges,
		odpCShpVisibleEdgeEnm visAboveEdges,
		const bmeFEMElemList* refElems,
		const bmeFEMFaceList* refFaces,
		const visKBasePDO* basePDO,
		bool checkOrient = false);
	void SetCutEdges(odpCCutModeEnm visEdges);
	void SetForLineElems();
	void SetupStatusEdges(const bmeFEMElemList* dgElems,
		const bmeFEMElemList* statusElems,
		bool checkOrient = false);
	void SetStatusFeatureEdges(const bmeFEMFaceList* refFaces,
		const bmeFEMFaceList* statusFaces,
		float featureAngle,
		const visKPDOHolder& holder,
		bool checkOrient = false);

	bmeFEMEdgeList* displayEdges; // 0, 0
	bmgLineStrips* displayLS; // 8, 1
	bmeFEMEdgeList* featureEdges; // 16, 2
	bmgLineStrips* featureLS; // 24, 3
	bmeFEMEdgeList* belowEdges; // 32, 4
	bmgLineStrips* belowLS; // 40, 5
	bmeFEMEdgeList* aboveEdges; // 48, 6
	bmgLineStrips* aboveLS; // 56, 7
	bmeFEMEdgeList* noCutEdges; // 64, 8
	bmgLineStrips* noCutLS; // 72, 9
};

class visKFacetLists
{
public:
	visKFacetLists(const bmeMesh* mesh);
	~visKFacetLists();

	void SetupLists(const bmeFEMElemList* elemList);
	void SetFromFaceList(const bmeFEMFaceList* faceList,
		bool isLayerStrip = false);
	void SetDisplayEdges(odpCShpVisibleEdgeEnm visEdges,
		odpCShpVisibleEdgeEnm visBelowEdges,
		odpCShpVisibleEdgeEnm visAboveEdges,
		const bmeFEMElemList* refElems,
		const visKBasePDO* basePDO,
		bool checkOrient = false);
	void SetCutEdges(odpCCutModeEnm visEdges);
	void SetupStatusFaces(const bmeFEMElemList* dgList,
		const bmeFEMElemList* statusList);
	void SetStatusFeatureEdges(const bmeFEMFaceList* refFaces,
		float featureAngle,
		const visKPDOHolder& holder,
		bool checkOrient = false);
	bmeFEMFaceList* faceList; // 0
	bmgFacetStrips* facetStrips; // 8, 1
	bmeFEMFaceList* diagFaceList; // 16, 2
	visKEdgeLists edgeLists; // 24
};


//Class Definition
class visKBasePDO
{
public:
	visKBasePDO(const visKPDOHolder& parent,
		const bmeMesh* mesh);
	virtual ~visKBasePDO();

	virtual void DrawWire(gdrRenderer&, visKDrawModeEnm) = 0;
	virtual void DrawWireShrink(gdrRenderer&, visKDrawModeEnm) = 0;
	virtual void DrawFilled(gdrRenderer&) = 0;
	virtual void DrawFilledShrink(gdrRenderer&) = 0;
	virtual void DrawContour(gdrRenderer&) = 0;
	virtual void DrawContourDetail(gdrRenderer&) = 0;
	virtual void DrawProbe(gdrRenderer&) = 0;
	virtual void DrawProbeShrink(gdrRenderer&) = 0;
	virtual void DrawElemResSymbols(gdrRenderer&) = 0;
	virtual void DrawOrientations(gdrRenderer&) = 0;
	virtual void DrawElemLabels(gdrRenderer&, visKDrawModeEnm) = 0;
	virtual void SetElementsForPlyBased(const bmeFEMElemList*);
	virtual void UnsetElementsForPlyBased();
	virtual void DrawCriticalPlyLabels(gdrRenderer&, visKDrawModeEnm);
	virtual void DrawElementNormals(gdrRenderer&) = 0;
	virtual void DrawSurfaceNormals(gdrRenderer&) = 0;
	virtual void DrawTickmarks(gdrRenderer&) = 0;
	virtual void UpdateEdges(odpCShpVisibleEdgeEnm edgeDisp,
		odpCShpVisibleEdgeEnm visBelowEdges,
		odpCShpVisibleEdgeEnm visAboveEdges) = 0;
	virtual void SetCutEdges(odpCCutModeEnm mode) = 0;
	virtual void UpdateFeatureEdges(float featAng) = 0;
	virtual void GetFaces(bmeFEMFaceList& faceList) const = 0;
	virtual void GetNodes(bmeFEMNodeList& nodeList) const = 0;

	void SetFreeEdges(const bmeFEMFaceList* refFaces,
		bmeFEMEdgeList* displayEdges) const;

	/// Cut methods for drawing the cap not const since internal lists
	// are created when needed
	virtual void DrawFilledCut(gdrRenderer&,
		const bmgCutField* field,
		float refValue) = 0;
	virtual void DrawWireCut(gdrRenderer&, visKDrawModeEnm,
		const bmgCutField* field,
		float refValue) = 0;
	virtual void DrawContourCut(gdrRenderer&,
		const bmgCutField* field,
		float refValue) = 0;
	virtual void DrawProbeCut(gdrRenderer&) = 0;

	virtual void FinalizeDisplay(gdrRenderer&);

	virtual void SetStatusFeatureEdges(visKFacetLists* statusFaces,
		float featureAngle) const;

	virtual void SetElementList(const bmeFEMElemList& mask,
		bmeFEMElemList& elist) const;

protected:

	void SetFeatureEdges(visKFacetLists& entityLists,
		float featAng,
		bool checkOrient = false) const;

	void GetSweepExtElems(const bmeFEMElemList* elemList,
		bmeFEMElemList& extList,
		bmeFEMElemList& swpList);

	//Strip draw methods
	void DrawWireLS(gdrRenderer& renderer,
		const bmgLineStrips& lineStrips,
		odpCShpRefinementLevelEnm refineLevel,
		const g3dColor& currentColor,
		g3dElemAttrIndex elemAttrIndex,
		int numLoops = 1,
		int region = 0);
	void DrawFillFS(gdrRenderer& renderer,
		const bmgFacetStrips& facetStrips,
		bool reverseNormals,
		bool useShaded,
		bool twoSided,
		bool cullBF,
		g3dColor* curColor,
		int numLoops = 1,
		int region = 0);

	void DrawContourFS(gdrRenderer& renderer,
		const bmgFacetStrips& facetStrips,
		bool reverseNormals,
		bool useShaded,
		bool twoSided,
		bool cullBF,
		int numLoops = 1,
		int region = 0);
	void DrawContourLS(gdrRenderer& renderer,
		const bmgLineStrips& LineStrips);
	void DrawProbeFS(gdrRenderer& renderer,
		const bmgFacetStrips& facetStrips,
		bool reverseNormals,
		bool cullBF);
	void DrawProbeLS(gdrRenderer& renderer,
		const bmgLineStrips& lineStrips);

	//sweep and extrude methods for edges
	void SaveModelXForm(gdrRenderer& renderer);
	void SetExtrudeXForm(gdrRenderer& renderer,
		const bmgShpUserOptions& opts);
	void SetSweepXForm(gdrRenderer& renderer,
		const bmgShpUserOptions& opts,
		int segment);
	void RestoreModelXForm(gdrRenderer& renderer);
	void SweepWireLS(gdrRenderer& renderer,
		const bmgLineStrips& lineStrips,
		const bmeFEMElemList* statSet,
		odpCShpRefinementLevelEnm refineLevel,
		const g3dColor& currentColor,
		g3dElemAttrIndex elemAttrIndex,
		const bmgShpUserOptions& opts,
		bool useSweep,
		int numCoordSetsToUse = 1,
		int region = 0);
	void SweepFillLS(gdrRenderer& renderer,
		const bmgLineStrips& lineStrips,
		const bmeFEMElemList* statSet,
		bool useShaded,
		bool twoSided,
		bool cullBF,
		const bmgShpUserOptions& opts,
		bool useSweep,
		int numCoordSetsToUse = 1,
		int region = 0);
	void SweepContourLS(gdrRenderer& renderer,
		const bmgLineStrips& lineStrips,
		const bmeFEMElemList* statSet,
		bool useShaded,
		bool twoSided,
		bool cullBF,
		const bmgShpUserOptions& opts,
		bool useSweep,
		int numCoordSetsToUse = 1,
		int region = 0);
	void SweepProbeLS(gdrRenderer& renderer,
		const bmgLineStrips& lineStrips,
		const bmeFEMElemList* statSet,
		bool cullBF,
		const bmgShpUserOptions& opts,
		bool useSweep);
	void DrawExtrudableLS(gdrRenderer& renderer,
		bmgLineStrips* detailLines,
		bmgLineStrips* featureLines,
		const bmeFEMElemList* statSet,
		odpCShpRefinementLevelEnm refinementLevel,
		const g3dColor& currentColor,
		g3dElemAttrIndex elemAttrIndex,
		const bmgShpUserOptions& opts);
	void DrawSweepableLS(gdrRenderer& renderer,
		bmgLineStrips* detailLines,
		bmgLineStrips* featureLines,
		const bmeFEMElemList* statSet,
		odpCShpRefinementLevelEnm refinementLevel,
		const g3dColor& currentColor,
		g3dElemAttrIndex elemAttrIndex,
		const bmgShpUserOptions& opts,
		bool displaySegments);
	static void SetFaceElementList(const bmeFEMElemList& mask,
		const bmeFEMFaceList& faces,
		bmeFEMElemList& elist);
	static void SetElemElementList(const bmeFEMElemList& mask,
		const bmeFEMElemList& elems,
		bmeFEMElemList& elist);


	//cut methods for faces
	void DrawFaceCap(gdrRenderer& renderer,
		const bmeFEMFaceList* cutFaceList,
		const bmeFEMFaceList* extFaceList,
		const bmeFEMFaceList* diagFaceList,
		bool drawFullFaces,
		g3dElemAttrIndex elemAttrIndex,
		const g3dColor& curColor,
		const bmgCutField* field,
		float refValue,
		int numLoops = 1,
		int region = 0,
		bool doSymbols = false);

	const visKPDOHolder& parentHolder; // 8, 1
	const bmeMesh* partMesh; // 16, 2
	g3dXForm modelXForm; // 24

};



#endif //visKBasePDO_h