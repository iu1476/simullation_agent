#ifndef visKLine3dPDO_h
#define visKLine3dPDO_h

//Begin Local Includes
#include <visKBasePDO.h>
#include <bmgBeamGlyph.h>

//Forward Declarations
class gdrRenderer;
class bmeFEMElemList;
class visKBeamFeatureData;

//Class Definition
class visKLine3dPDO : public visKBasePDO
{
public:

	visKLine3dPDO(const visKPDOHolder& parent,
		const bmeMesh* mesh);
	virtual ~visKLine3dPDO();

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

	void SetupLists(const bmeFEMElemList* elist,
		bmeFEMEdgeList* edlist);

private:

	visKLine3dPDO(const visKLine3dPDO& copy);
	visKLine3dPDO& operator = (const visKLine3dPDO& assign);

	visKEdgeLists edgeLists; // 88
	bmeFEMEdgeList* surfEdgeList; // 168, 21
	bmeFEMElemList elementList; // 176
	bmgBeamGlyph m_beamGlyph; // 240
};

#endif //visKLine3dPDO_h