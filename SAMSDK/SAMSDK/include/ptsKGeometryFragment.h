/* -*- mode: c++ -*- */
#ifndef ptsKGeometryFragment_h
#define ptsKGeometryFragment_h

// File Name: ptsKGeometryFragment.h


//
// Begin Local Includes
//

#include <cowList.h>
#include <ftrPrimaryObjFragment.h>
#include <ftrPrimaryObjShortcut.h>
#include <gmlCompType.h>
#include <prtFUtils.h>
#include <ptsKSymConst.h>
#include <omiIntMultiMapPtr.h>
#include <omuVarrayPtr.h>
//
// Forward Declarations
//
class omuPrimitive;
class omuArguments;
class ftrPrimaryObject;
class gdyCompositeHitSet;
class brpGeomSeqIntObj;
class brpHitRecord;
class mesSeqIntObj;
class rgnKRegionFragment;



//
// Class definition
//

class ptsKGeometryFragment : public ftrPrimaryObjFragment
{
public:
    // Constructors, Destructor

    ptsKGeometryFragment();
    ~ptsKGeometryFragment();

    omuPrimitive* WirePolyLine(omuArguments&);
    omuPrimitive* WireSpline(omuArguments&);
    omuPrimitive* AttachmentPts(omuArguments&);
    omuPrimitive* AttachmentPtsBet2Pts(omuArguments&);
    omuPrimitive* AttachmentPointsOffsetFromEdges(omuArguments&);
    omuPrimitive* AttachmentLines(omuArguments&);
    omuPrimitive* UpdateAttachments(omuArguments&);
    brpGeomSeqIntObj* GetEdges(omuArguments& args)const;
    brpGeomSeqIntObj* GetFaces(omuArguments& args)const;
    brpGeomSeqIntObj* GetCells(omuArguments& args)const;
    brpGeomSeqIntObj* GetVertices(omuArguments& args)const;
    brpGeomSeqIntObj* GetComponents(omuArguments& args,
        gmlCompType t)const;

private:
    omuPrimitive* WireThroughPoints(
        omuArguments& args,
        bool isSpline
    );

    bool CheckProjectionDataErrors(const ftrPrimaryObject* ipPrimObj,
        const brpGeomSeqIntObj* ipGeomFaces,
        const mesSeqIntObj* ipElemFaces,
        omuVarrayPtr& oGeomFaces,
        gdyCompositeHitSet*& opElementFaceHS,
        ptsKPointProjectionEnm iPtProjectionEnm,
        const gslDot* ipStartDot, const gslDot* ipEndDot);

    bool GetProjectionData(const ftrPrimaryObject* ipPrimObj,
        omuArguments& args,
        const QString& iFacesArg,
        const QString& iElemFacesArg,
        omuVarrayPtr& oGeomFaces,
        gdyCompositeHitSet*& opElementFaceHS,
        ptsKPointProjectionEnm& oPtProjectionEnm,
        gslDot*& opStartDot, gslDot*& opEndDot);


    void ClearAttachmentLinesMaps(omuVarrayPtr& iIntAttSets,
        omuVarrayPtr& iIntAttSurfs,
        cowListString& iGeomMeshMapping);

    void RemoveAttachmentDuplicateFaces(ftrFeatureList& fList,
        omuVarrayPtr& iSurfList1,
        omuVarrayPtr& iSurfList2,
        omuVarrayPtr& oUniqueSurfList);

};


#endif  // #ifdef ptsKGeometryFragment_h