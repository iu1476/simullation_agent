#ifndef visKSpecialPDO_h
#define visKSpecialPDO_h

//Begin Local Includes
#include <visKBasePDO.h>

//Forward Declarations
class gdrRenderer;
class bmeFEMElemList;
class visKConnector;

//Class Definition
class visKSpecialPDO : public visKBasePDO
{
public:

	visKSpecialPDO(const visKPDOHolder& parent,
		const bmeMesh* mesh);
	virtual ~visKSpecialPDO();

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

	void SetupLists(const bmeFEMElemList* elist);

	void UpdatePointList();


private:

	visKSpecialPDO(const visKSpecialPDO& copy);
	visKSpecialPDO& operator = (const visKSpecialPDO& assign);

	void ClearLists();
	void DrawConnectors(gdrRenderer&, bool drawWire);

	bmeFEMElemList* connectorList; // 88, 11
	bmeFEMElemList* arsList; // 96, 12
	bmeFEMElemList* caxaList; // 104, 13
	bmeFEMEdgeList* caxaFeatEdges; // 112, 14
	bmeFEMEdgeList* caxaDispEdges; // 120, 15
	bmeFEMElemList* lineList; // 128, 16
	bmeFEMElemList* miscList; // 136, 17 point elements and others
	bmeFEMElemList* origMiscList; // 144, 18

	visKConnector* connectorObj; // 152, 19

};

#endif //visKSpecialPDO_h