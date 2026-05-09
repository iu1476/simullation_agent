#ifndef visKFacet3dPDO_h
#define visKFacet3dPDO_h

//Begin Local Includes
#include <visKBasePDO.h>

//Forward Declarations
class gdrRenderer;
class bmeFEMElemList;
class bmeFEMFaceList;
class bmeFEMEdgeList;
class bmgLineStrips;
class bmgFacetStrips;

//Class Definition
class visKFacet3dPDO : public visKBasePDO
{
public:

	visKFacet3dPDO(const visKPDOHolder& parent,
		const bmeMesh* mesh);
	virtual ~visKFacet3dPDO();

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
	void DrawCriticalPlyLabels(gdrRenderer&, visKDrawModeEnm);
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

	virtual void UpdateEdges(odpCShpVisibleEdgeEnm edgeDisp,
		odpCShpVisibleEdgeEnm visBelowEdges,
		odpCShpVisibleEdgeEnm visAboveEdges);
	virtual void SetCutEdges(odpCCutModeEnm mode);
	virtual void UpdateFeatureEdges(float featAng);
	void GetFaces(bmeFEMFaceList& faceList) const;
	void GetNodes(bmeFEMNodeList& nodeList) const;

	virtual void SetupLists(const bmeFEMElemList* elist,
		bmeFEMFaceList* fclist,
		bmeFEMEdgeList* edlist);
	void SetElementList(const bmeFEMElemList& mask,
		bmeFEMElemList& elist) const;


private:

	visKFacet3dPDO(const visKFacet3dPDO& copy);
	visKFacet3dPDO& operator = (const visKFacet3dPDO& assign);

protected:
	void UpdateDisplaySurfs(bool shrink);

	visKFacetLists facetLists; // 88

	bmeFEMFaceList* surfFacetList; // 192, 24
	bmeFEMEdgeList* surfEdgeList; // 200, 25
	visKEdgeLists edgeLists; // 208, 26

	bool shrinkState; // 288
	odpCShpVisibleEdgeEnm edgeState; // 292, 73
	odpCShpVisibleEdgeEnm belowEdgeState; // 296, 74
	odpCShpVisibleEdgeEnm aboveEdgeState; // 300, 75
};

#endif //visKFacet3dPDO_h