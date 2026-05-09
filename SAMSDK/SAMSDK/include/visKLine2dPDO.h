#ifndef visKLine2dPDO_h
#define visKLine2dPDO_h

//Begin Local Includes
#include <visKBasePDO.h>

//Forward Declarations
class gdrRenderer;
class bmeFEMElemList;

//Class Definition
class visKLine2dPDO : public visKBasePDO
{
public:

	visKLine2dPDO(const visKPDOHolder& parent,
		const bmeMesh* mesh,
		bool);
	virtual ~visKLine2dPDO();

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
	void UpdateEdges(odpCShpVisibleEdgeEnm edgeDisp,
		odpCShpVisibleEdgeEnm visBelowEdges,
		odpCShpVisibleEdgeEnm visAboveEdges);
	void SetCutEdges(odpCCutModeEnm mode);

	void UpdateFeatureEdges(float featAng);
	void GetFaces(bmeFEMFaceList& faceList) const;
	void GetNodes(bmeFEMNodeList& nodeList) const;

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

	void SetupLists(const bmeFEMElemList* elist, bmeFEMEdgeList* surfList);


private:

	visKLine2dPDO(const visKLine2dPDO& copy);
	visKLine2dPDO& operator=(const visKLine2dPDO& assign);

	visKEdgeLists edgeLists;
	bmeFEMEdgeList* surfEdgeList;

	bool displaySegments;
	bool isSweepable;
};

#endif //visKLine2dPDO_h