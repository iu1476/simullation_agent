#ifndef visKSolidPDO_h
#define visKSolidPDO_h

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
class visKSolidPDO : public visKBasePDO
{
public:
    visKSolidPDO(const visKPDOHolder& parent,
        const bmeMesh* mesh);
    virtual ~visKSolidPDO();

    virtual void DrawWire(gdrRenderer&, visKDrawModeEnm);
    virtual void DrawWireShrink(gdrRenderer&, visKDrawModeEnm);
    void DrawFilled(gdrRenderer&);
    void DrawFilledShrink(gdrRenderer&);
    virtual void DrawContour(gdrRenderer&);
    virtual void DrawContourDetail(gdrRenderer&);
    void DrawProbe(gdrRenderer&);
    void DrawProbeShrink(gdrRenderer&);
    void DrawElemResSymbols(gdrRenderer&);
    void DrawOrientations(gdrRenderer&);
    void DrawElemLabels(gdrRenderer&, visKDrawModeEnm);
    void DrawElementNormals(gdrRenderer&);
    void DrawSurfaceNormals(gdrRenderer&);
    void DrawTickmarks(gdrRenderer&);
    void UpdateEdges(odpCShpVisibleEdgeEnm edgeDisp,
        odpCShpVisibleEdgeEnm belowEdgeDisp,
        odpCShpVisibleEdgeEnm aboveEdgeDisp);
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
    virtual void DrawContourCut(gdrRenderer&,
        const bmgCutField* field,
        float refValue);
    void DrawProbeCut(gdrRenderer&);

    virtual void SetupLists(bmeFEMElemList* elist,
        bmeFEMFaceList* surflist,
        bmeFEMEdgeList* edgeList); //adopt lists
    void SetElementList(const bmeFEMElemList& mask,
        bmeFEMElemList& elist) const;

    void SetStatusFeatureEdges(visKFacetLists* statusFaces,
        float featureAngle) const;

private:
    visKSolidPDO(const visKSolidPDO& copy);
    visKSolidPDO& operator = (const visKSolidPDO& assign);

protected:
    void UpdateDisplaySurfs(bool shrink);

    bmeFEMElemList* elemList; // 88, 11
    visKFacetLists facetLists; // 96
    bmeFEMFaceList* uniqueFaceList; // 200, 25

    bool shrinkState; // 208
    odpCShpVisibleEdgeEnm edgeState; // 212, 53
    odpCShpVisibleEdgeEnm belowEdgeState; // 216, 54
    odpCShpVisibleEdgeEnm aboveEdgeState; // 220, 55
    float featAngState; // 224, 56
    bmeFEMFaceList* surfFaces; // 232, 29
    bmeFEMEdgeList* surfEdges; // 240, 30
    bool hasSurfaces; // 248
    visKFacetLists surfLists; // 256
    visKEdgeLists edgeLists; // 360
};

#endif //visKSolidPDO_h