/* -*- mode: c++ -*- */
#ifndef bmgMeshDO_h
#define bmgMeshDO_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes

#include <bmgAdoMesh.h>
#include <g3dXForm.h>
#include <gslMatrix.h>
#include <gslPoint.h>

// Forward Declarations
class bmgEdgeList;
class bmgFaceList;
class g3dPoint;
class bmgLineStrips;
class bmgFacetStrips;
class bmgDraftGC;
class bmeElementClass;
class bmeFEMEdgeList;
class bmeFEMElemList;
class bmeFEMFaceList;
class bmeFEMList;
class bmgElemColorTable;
class bmgDisplayMeshDelta;
//
// Constants
//

//
// Class definition
//

class bmgMeshDO
{
public:
    
    // Constructors, Destuctor    
    bmgMeshDO(const bmgAdoMeshHld& m, // Mesh Pointer
        const gslMatrix& xform);

    virtual ~bmgMeshDO();

    // Get Mesh object
    virtual const bmeMesh* MeshObj() const;
    const g3dXForm& Transform() const { return xform; }
    const gslMatrix& GslTransform() const { return gslxform; }
    void SetTransform(const gslMatrix&);

    // May be computed on demand
    virtual const bmgEdgeList* EdgeList() const;
    virtual const bmgFaceList* FaceList() const;

    //  Methods to retrieve strips from the lists
    virtual const bmgLineStrips* EdgeStrips(const bmgDraftGC&,
        const bmgElemColorTable* = 0);
    virtual const bmgFacetStrips* FacetFacetStrips();
    virtual const bmgFacetStrips* SolidFacetStrips();
    virtual const bmgLineStrips* LineStrips();
    virtual const bmeFEMElemList* SpecialElems();

    // The following three methods assume that the correct element types are passed in
    // to get the strips.  If you are not sure, then use the SplitOutLists method to
    // get the correct elements and pass them in
    uint DisplayTS() { return displayTS; }
    virtual const bmgLineStrips* EdgeStrips(uint disp, const bmeFEMEdgeList*,
        const bmgDraftGC&, const bmgElemColorTable* = 0);
    virtual const bmgFacetStrips* FacetFacetStrips(uint ts, const bmeFEMElemList*, const bmeFEMFaceList*);
    virtual const bmgFacetStrips* SolidFacetStrips(uint ts, const bmeFEMElemList*);
    virtual const bmgLineStrips* LineStrips(uint ts, const bmeFEMEdgeList*);
    virtual const bmeFEMElemList* SpecialElems(uint ts, const bmeFEMElemList*);

    // Set Nodal coords (this method is here since visualizer may want to 
    // use deformed coordinates and so on which are not necessarily 
    // available at bmeMesh/odi_Part level
    virtual void SetNodalCoordinates(uint index, g3dPoint& p) const;

    // Visible (Is the member visible)
    virtual bool IsVisible(bmeCType, uint id) const;

    // Compute edge list (This creates an edge list if needed)
    // The edge list on the mesh class is not altered.
    void ComputeEdgeList(float angle);
    void ComputeFaceList();
    void DeleteFaceList();

private:

    // set up various element type lists
    void SplitOutLists();

    void CleanupLists();
    void CleanupDGLists();
    static void SetClassElements(bmeFEMList& list, const bmeElementClass* cls);

    // angle used to compute edge list
    float edgeListFeatureAngle; // 8, 2

    // Mesh object
    bmgAdoMeshHld mesh; // 16, 2; 24, 3
    bmgEdgeList* edgeList;  // 32, 4
    bmgFaceList* faceList; // 40, 5

    // element lists split by type
    bmeFEMElemList* lineElems;// 48, 6
    bmeFEMElemList* facetElems; // 56, 7
    bmeFEMElemList* solidElems; // 64, 8
    bmeFEMElemList* specialElems; // 72, 9


    // Lists and strips used for wireframe renedering
    bmgLineStrips* edgeStripsOrphan; // 80, 10
    bmgLineStrips* edgeStripsFeature; // 88, 11
    bmgLineStrips* edgeStripsExterior; // 96, 12
    bmgLineStrips* edgeStripsAll; // 104, 13
    bmgLineStrips* edgeStripsDefault; // 112, 14
    bmeFEMEdgeList* edgeListOrphan; // 120, 15
    bmeFEMEdgeList* edgeListFeature; // 128, 16
    bmeFEMEdgeList* edgeListExterior; // 136, 17
    bmeFEMEdgeList* edgeListDefault; // 144, 18
    bmeFEMEdgeList* edgeListAll; // 152, 19


    // strips and lists used for painting
    bmeFEMFaceList* facetList;// 160, 20
    bmeFEMFaceList* solidList;// 168, 21
    bmeFEMEdgeList* lineList;// 176, 22
    bmgFacetStrips* facetFacetStrips;// 184, 23
    bmgFacetStrips* solidFacetStrips;// 192, 24
    bmgLineStrips* lineStrips;// 200, 25

    // strips and lists used for painting with display groups
    uint displayTS;// 208, 52
    bmeFEMFaceList* dgFacetList; // 216, 27
    bmeFEMFaceList* dgSolidList;// 224, 28
    bmeFEMEdgeList* dgLineList;// 232, 29
    bmgFacetStrips* dgFacetFacetStrips; // 240, 30
    bmgFacetStrips* dgSolidFacetStrips; // 248, 31
    bmgLineStrips* dgLineStrips; // 256, 32

    // display group special elements
    bmeFEMElemList* dgSpecialElems; // 264, 33

    // Lists and strips used for wireframe renedering with dg
    bmgLineStrips* dgEdgeStripsAll; // 272, 34
    bmeFEMEdgeList* dgEdgeListAll; // 280, 35
    bmgDisplayMeshDelta* dispMeshDelta; // 288, 36
    gslMatrix gslxform; // 296
    g3dXForm xform; // 432

    // Operators
    bmgMeshDO(const bmgMeshDO&);
    bmgMeshDO& operator=(const bmgMeshDO&);
    bool operator==(const bmgMeshDO&) const;
    bool operator!=(const bmgMeshDO&) const;
};

#endif  // #ifdef bmgMeshDO_h