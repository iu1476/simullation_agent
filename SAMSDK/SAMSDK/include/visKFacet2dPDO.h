#ifndef visKFacet2dPDO_h
#define visKFacet2dPDO_h

//Begin Local Includes
#include <visKBasePDO.h>

//Forward Declarations
class gdrRenderer;
class bmeFEMElemList;
class bmeFEMFaceList;
class bmeFEMEdgeList;
class bmgLineStrips;
class bmgFacetStrips;
class bmgShpUserOptions;


//Class Definition
class visKFacet2dPDO : public visKBasePDO
{
public:

	visKFacet2dPDO(const visKPDOHolder& parent,
		const bmeMesh* mesh,
		bool);
	virtual ~visKFacet2dPDO();

	void DrawWire(gdrRenderer&, visKDrawModeEnm);
	void DrawWireShrink(gdrRenderer&, visKDrawModeEnm);
	void DrawFilled(gdrRenderer&);
	void DrawFilledShrink(gdrRenderer&);
	void DrawContour(gdrRenderer&);
	void DrawContourDetail(gdrRenderer&);
	void DrawProbe(gdrRenderer&);
	void DrawProbeShrink(gdrRenderer&);
	void DrawElemResSymbols(gdrRenderer&);
	void DrawOrientations(gdrRenderer&);
	void DrawElemLabels(gdrRenderer&, visKDrawModeEnm);
	void DrawElementNormals(gdrRenderer&);
	void DrawSurfaceNormals(gdrRenderer&);
	void DrawTickmarks(gdrRenderer&);

	void DrawFilledCut(gdrRenderer&,
		const bmgCutField* field,
		float refValue);
	void DrawWireCut(gdrRenderer&, visKDrawModeEnm,
		const bmgCutField* field,
		float refValue);
	void DrawContourCut(gdrRenderer&,
		const bmgCutField* field,
		float refValue);
	void DrawProbeCut(gdrRenderer&);

	void UpdateEdges(odpCShpVisibleEdgeEnm edgeDisp,
		odpCShpVisibleEdgeEnm visBelowEdges,
		odpCShpVisibleEdgeEnm visAboveEdges);
	void SetCutEdges(odpCCutModeEnm mode);
	void UpdateFeatureEdges(float featAng);
	void GetFaces(bmeFEMFaceList& faceList) const;
	void GetNodes(bmeFEMNodeList& nodeList) const;

	void SetupLists(const bmeFEMElemList* elist,
		const bmeFEMEdgeList* surfList);
	void SetElementList(const bmeFEMElemList& mask,
		bmeFEMElemList& elist) const;

private:

	visKFacet2dPDO(const visKFacet2dPDO& copy);
	visKFacet2dPDO& operator = (const visKFacet2dPDO& assign);

	visKFacetLists facetLists; // 88
	visKEdgeLists surfaces; // 192
	bool hasSurf; // 272
	bool hasShrinkSurf; // 273

	bool displaySegments; // 274
	bool isSweepable; // 275

};

#endif //visKFacet2dPDO_h