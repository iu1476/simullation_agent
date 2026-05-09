/* -*- mode: c++ -*- */
#ifndef repKRepairFragment_h
#define repKRepairFragment_h

//
// Begin Local Includes
//

#include <ftrPrimaryObjFragment.h>
#include <gmlInstanceGC.h>
#include <gslDot.h>
#include <gmlIFace.h>
#include <gmlICoedge.h>
#include <gmlICell.h>
#include <gmlIVertex.h>

//
// Forward Declarations
//
class omuArguments;
class ftrPrimaryObject;
class ftrEvaluatedRep;
class ftrFeatureList;
class prtFAddCells;
class prtFAddFaces;
class prtFDeleteCells;
class prtFDeleteEdges;
class prtFDeleteFaces;
class prtFDeleteVertices;
class prtFRemoveRedundantEntities;
class omuPrimitive;
class prtFSliverFaces;
class prtFRemoveSmallEdges;
class prtFSmallFaces;
class prtFMergeEdges;
class prtFDelteWireEdges;
//class prtFReplaceFaces;
class prtFConvertToPrecise;
class prtFConvertToAnalytical;

//
// Class definition
//

class repKRepairFragment : public ftrPrimaryObjFragment
{
public:
    // Constructors, Destructor

    repKRepairFragment();
    ~repKRepairFragment() {}

    omuPrimitive* RemoveVertices(omuArguments&);
    omuPrimitive* RemoveRedundantEntities(omuArguments&);
    omuPrimitive* RemoveEdges(omuArguments&);
    omuPrimitive* RemoveSmallEdges(omuArguments&);
    omuPrimitive* MergeEdges(omuArguments&);
    omuPrimitive* RemoveFaces(omuArguments&);
    omuPrimitive* RemoveFacesAndStitch(omuArguments&);
    omuPrimitive* RemoveCells(omuArguments&);
    omuPrimitive* AddFaces(omuArguments&);
    omuPrimitive* AddCells(omuArguments&);
    omuPrimitive* Stitch(omuArguments&);
    omuPrimitive* RemoveSlivers(omuArguments&);
    omuPrimitive* RemoveSmallFaces(omuArguments&);
    omuPrimitive* RepairFaceNormals(omuArguments&);
    omuPrimitive* RepairInvalidEdges(omuArguments&);
    omuPrimitive* ReplaceFaces(omuArguments&);
    omuPrimitive* ConvertToPrecise(omuArguments&);
    omuPrimitive* ConvertToAnalytical(omuArguments&);
    omuPrimitive* RemoveWireEdges(omuArguments&);
    omuPrimitive* RemoveAttachments(omuArguments&);
    omuPrimitive* AutoRepair(omuArguments&);
    omuPrimitive* AssignMidsurface(omuArguments&);
    omuPrimitive* ExtendFaces(omuArguments&);
    omuPrimitive* OffsetFaces(omuArguments&);
    omuPrimitive* BlendFaces(omuArguments&);

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    QString CommandPath(const QString&,
        const QString&,
        omuArguments&) const;

    bool CheckClientData(bool support_vt = true);

    void PreRegenerate(const gmlListICoedge&, bool addNeighbors) const;
    void PreRegenerate(const gmlListIFace&, bool addNeighbors) const;
    void PreRegenerate(const gmlListICell&, bool addNeighbors) const;
    void PreRegenerate(const gmlListIVertex&, bool addNeighbors) const;
    void PreRegenerate(bool onlyIfVTExists = false) const;
    void PostRegenerate() const;
    void DeleteCellMeshes(const gmlListIFace&)const;
    void DeleteCellMeshes(const gmlListICoedge&)const;
    void DeleteCellMeshes(const gmlListIVertex&)const;
    void DeleteCellMeshes(const gmlListICell&)const;

private:
    ftrEvaluatedRep* _erep;
    ftrFeatureList* _flist;
    bool _deleteEntireMeshForVT;

};

#endif  // #ifdef repKRepairFragment_h