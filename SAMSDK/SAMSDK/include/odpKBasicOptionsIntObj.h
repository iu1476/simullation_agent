/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odpKBasicOptionsIntObj.h
// 
// Description:
//
//      +------+  +---------+  +--------+  *************  +------------+
//      |      |  | Basic   |  |        |  * BasicOpts *  |            |
//      | Mode |--| Options |--| Python |--* Interface *--| ?????????? |
//      |      |  | CMD     |  |        |  * Object    *  |            |
//      +------+  +---------+  +--------+  *************  +------------+
//     
//

#ifndef odpKBasicOptionsIntObj_h
#define odpKBasicOptionsIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <odpCBasicOptionsCTX.h>

//
// SECTION: Forward declarations 
//
class smgScene;

//
// SECTION: Class definition
//

class odpKBasicOptionsIntObj : public omuInterfaceObj
{
public:
    odpKBasicOptionsIntObj( const omuShortcut&, const int  _odbToolsetClientId,
			     smgScene *scene );
    odpKBasicOptionsIntObj( const odpKBasicOptionsIntObj& copy );
    ~odpKBasicOptionsIntObj();

    // used for dynamic typing.
    static const char *TypeName();

    ////////////////////
    // Methods on object

    // This really takes the set of odbDisplayCTX 
    omuPrimitive*  SetAttributes( omuArguments &args );

    /* todo 
    // This really takes an interface object.
    omuPrimitive*  CopyAttributes( omuArguments &args );

    //
    // Get methods
    //
    omuPrimitive*  GetRefinementLevel();
    omuPrimitive*  GetFeatureAngle();
    omuPrimitive*  GetNoResultsColor();
    omuPrimitive*  GetUseTranslSort();

    omuPrimitive*  GetBcSymbolUse();
    omuPrimitive*  GetCouplingSymbolUse();
    omuPrimitive*  GetConnectorSymbolUse();
    omuPrimitive*  GetHighlightConnectorPts();
    omuPrimitive*  GetShowConnectorAxes();
    omuPrimitive*  GetShowConnectorType();
    omuPrimitive*  GetCoordSystemSymbolUse();
    omuPrimitive*  GetScratchCoordSystemSymbolUse();

    omuPrimitive*  GetRenderBeamProfiles();
    omuPrimitive*  GetBeamScaleFactor();
    omuPrimitive*  GetRenderShellThickness();
    omuPrimitive*  GetShellScaleFactor();

    omuPrimitive*  GetShowPointElems();
    omuPrimitive*  GetShowRefPoints();
    omuPrimitive*  GetShowMassElems();
    omuPrimitive*  GetShowSpringElems();
    omuPrimitive*  GetShowSpotWelds();
    omuPrimitive*  GetShowParticles();

    omuPrimitive*  GetAccountForExcludedElems();

    omuPrimitive*  GetSweepModelType();
    omuPrimitive*  GetSweepUse(); 
    omuPrimitive*  GetSweepStartAngle();
    omuPrimitive*  GetSweepEndAngle();
    omuPrimitive*  GetSweepNumSegment();

    omuPrimitive*  GetSweepUseArs();
    omuPrimitive*  GetSweepStartAngleArs();
    omuPrimitive*  GetSweepEndAngleArs();
    omuPrimitive*  GetSweepNumSegmentArs();
    omuPrimitive*  GetSweepUseElem();
    omuPrimitive*  GetSweepStartAngleElem();
    omuPrimitive*  GetSweepEndAngleElem();
    omuPrimitive*  GetSweepNumSegmentElem();

    omuPrimitive*  GetSectorSweepUse();
    omuPrimitive*  GetSectorSelectionType();
    omuPrimitive*  GetActiveSectors();
    omuPrimitive*  GetSectorSweepStartAngle();
    omuPrimitive*  GetSectorSweepEndAngle();
    omuPrimitive*  GetSectorAngle();
    omuPrimitive*  GetNumSectors();
    
    omuPrimitive*  GetModelCanExtrude();
    omuPrimitive*  GetExtrudeUse();
    omuPrimitive*  GetExtrudeDepth();
    //omuPrimitive*  GetExtrudeFraction();

    omuPrimitive*  GetExtrudeUseArs();
    omuPrimitive*  GetExtrudeDepthArs();
    omuPrimitive*  GetExtrudeAutoDepthArs();
    omuPrimitive*  GetAutomaticExtrudeDepth();
    omuPrimitive*  GetExtrudeUseElem();
    omuPrimitive*  GetExtrudeDepthElem();

    omuPrimitive*  GetSectionResults();
    omuPrimitive*  GetEnvelopeOperator();
    omuPrimitive*  GetEnvelopeDataLocation();
    omuPrimitive*  GetPlyResultLocation();
    omuPrimitive*  GetSectionPointScheme();
    omuPrimitive*  GetImageRepeatMode();
    omuPrimitive*  GetMirrorCsysName();
    omuPrimitive*  GetMirrorAtCsysXYPlane();
    omuPrimitive*  GetMirrorAtCsysXZPlane();
    omuPrimitive*  GetMirrorAtCsysYZPlane();
    omuPrimitive*  GetMirrorDisplayBody();
    omuPrimitive*  GetUnitCellCsysName();
    omuPrimitive*  GetUnitCellCircCsysName();
    omuPrimitive*  GetUnitCellNumX();
    omuPrimitive*  GetUnitCellNumY();
    omuPrimitive*  GetUnitCellNumZ();
    omuPrimitive*  GetUnitCellDeltaX();
    omuPrimitive*  GetUnitCellDeltaY();
    omuPrimitive*  GetUnitCellDeltaZ();
    omuPrimitive*  GetUnitCellAxis();
    omuPrimitive*  GetUnitCellAngle();
    omuPrimitive*  GetUnitCellNumTheta();
    omuPrimitive*  GetCameraMovesWithCsys();
    omuPrimitive*  GetCameraCsysName();
    omuPrimitive*  GetCameraFollowsRotation();
    omuPrimitive*  GetCullSolidBackFaces();
    omuPrimitive*  GetOtherSymbolSize();

    // Result Options tab
    omuPrimitive*  GetAverage();
    omuPrimitive*  GetAveragingRegions();
    omuPrimitive*  GetAverageDisplayedOnly();
    omuPrimitive*  GetAverageCriteria();
    omuPrimitive*  GetQuantityToPlot();
    omuPrimitive*  GetComputationMethod();
    omuPrimitive*  GetUseRegions();
    omuPrimitive*  GetIncludeFeatureBounds();
    omuPrimitive*  GetUserRegionList();

    // Complex Form tab
    omuPrimitive*  GetNumericForm();
    omuPrimitive*  GetComplexAngle();

    // Transformation tab
    omuPrimitive*  GetTransformType();
    omuPrimitive*  GetDatumCsys();
    omuPrimitive*  GetDatumName();
    omuPrimitive*  GetRigidXformPrimary();
    omuPrimitive*  GetRigidXformDeformed();
    omuPrimitive*  GetXformOnDeformed();
    */
    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const;

private:
    const int odbToolsetClientId;  //146
    smgScene *scene; //74

    /*  todo 
    // helper functions
    const odpCBasicOptionsCTX&  ConstBasicOptionsCTX();

    //
    // Set methods
    //
    static omuPrimitive*  SetOptions( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetRefinementLevel( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetFeatureAngle( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetNoResultsColor( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetUseTranslSort( omuArguments&, odpCBasicOptionsCTX& );

    static omuPrimitive*  SetBcSymbolUse( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetCouplingSymbolUse( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetConnectorSymbolUse( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetHighlightConnectorPts( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetShowConnectorAxes( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetShowConnectorType( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetCoordSystemSymbolUse( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetScratchCoordSystemSymbolUse( omuArguments&, odpCBasicOptionsCTX& );

    static omuPrimitive* SetRenderBeamProfiles(omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive* SetBeamScaleFactor(omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive* SetRenderShellThickness(omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive* SetShellScaleFactor(omuArguments&, odpCBasicOptionsCTX& );

    static omuPrimitive*  SetShowPointElems( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetShowRefPoints( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetShowMassElems( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetShowSpringElems( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetShowSpotWelds( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetShowParticles( omuArguments&, odpCBasicOptionsCTX& );

    static omuPrimitive*  SetAccountForExcludedElems( omuArguments&, odpCBasicOptionsCTX& );

    static omuPrimitive*  SetSweepUse( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSweepStartAngle( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSweepEndAngle( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSweepNumSegment( omuArguments&, odpCBasicOptionsCTX& );

    static omuPrimitive*  SetSweepUseArs( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSweepStartAngleArs( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSweepEndAngleArs( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSweepNumSegmentArs( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSweepUseElem( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSweepStartAngleElem( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSweepEndAngleElem( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSweepNumSegmentElem( omuArguments&, odpCBasicOptionsCTX& );

    static omuPrimitive*  SetSectorSweepUse( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSectorSelectionType( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetActiveSectors( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSectorSweepStartAngle( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetSectorSweepEndAngle( omuArguments&, odpCBasicOptionsCTX& );

    static omuPrimitive*  SetExtrudeUse( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetExtrudeDepth( omuArguments&, odpCBasicOptionsCTX& );
    // static omuPrimitive*  SetExtrudeFraction( omuArguments&, odpCBasicOptionsCTX& );

    static omuPrimitive*  SetExtrudeUseArs( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetExtrudeDepthArs( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetExtrudeAutoDepthArs( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetExtrudeUseElem( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetExtrudeDepthElem( omuArguments&, odpCBasicOptionsCTX& );
    
    static omuPrimitive*  SetCameraMovesWithCsys( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetCameraCsysName( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetCameraFollowsRotation( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetCullSolidBackFaces( omuArguments&, odpCBasicOptionsCTX& );
    static omuPrimitive*  SetOtherSymbolSize( omuArguments&, odpCBasicOptionsCTX& );

    static omuPrimitive*  SetResultOptionsCTX( omuArguments  &args, odpCBasicOptionsCTX  &context );
    static omuPrimitive*  SetMirrorOptionsCTX( omuArguments  &args, odpCBasicOptionsCTX  &context );

    static omuPrimitive*  SetDeprecatedArgs( omuArguments &, odpCBasicOptionsCTX & );
    */
};

#endif  // #ifdef odpKBasicOptionsIntObj_h
