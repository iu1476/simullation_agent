/* -*- mode: c++ -*- */
#ifndef dtmKDatumFragment_h
#define dtmKDatumFragment_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//

#include <ftrPrimaryObjShortcut.h>
#include <ftrPrimaryObjFragment.h>

//
// Forward Declarations
//
class omuPrimitive;
class omuArguments;
class ftrFeatureList;
class ftrFeature;
class ftrPrimaryObject;

//
// Constants
//

//
// Class definition
//

class dtmKDatumFragment : public ftrPrimaryObjFragment
{
public:
    // Constructors, Destructor

    dtmKDatumFragment();
    ~dtmKDatumFragment();

    // Datum Plane Methods
    omuPrimitive* DatumPlaneByPrincipalPlane(omuArguments&);
    omuPrimitive* DatumPlaneByOffset(omuArguments&);
    omuPrimitive* DatumPlaneByThreePoints(omuArguments&);
    omuPrimitive* DatumPlaneByLinePoint(omuArguments&);
    omuPrimitive* DatumPlaneByPointNormal(omuArguments&);
    omuPrimitive* DatumPlaneByTwoPoint(omuArguments&);
    omuPrimitive* DatumPlaneByRotation(omuArguments& args);

    // Datum Axis Methods
    omuPrimitive* DatumAxisByPrincipalAxis(omuArguments&);
    omuPrimitive* DatumAxisByTwoPoint(omuArguments&);
    omuPrimitive* DatumAxisByTwoPlane(omuArguments&);
    omuPrimitive* DatumAxisByThruEdge(omuArguments&);
    omuPrimitive* DatumAxisByCylFace(omuArguments&);
    omuPrimitive* DatumAxisByNormalToPlane(omuArguments&);
    omuPrimitive* DatumAxisByParToEdge(omuArguments&);
    omuPrimitive* DatumAxisByThreePoint(omuArguments&);
    omuPrimitive* DatumAxisByRotation(omuArguments& args);

    // Datum Point Methods
    omuPrimitive* DatumPointByCoordinate(omuArguments&);
    omuPrimitive* DatumPointByOffset(omuArguments&);
    omuPrimitive* DatumPointByMidPoint(omuArguments&);
    omuPrimitive* DatumPointByOnFace(omuArguments&);
    omuPrimitive* DatumPointByEdgeParam(omuArguments&);
    omuPrimitive* DatumPointByProjOnFace(omuArguments&);
    omuPrimitive* DatumPointByProjOnEdge(omuArguments&);

    // Datum CSYS Methods
    omuPrimitive* DatumCsysByDefault(omuArguments&);
    omuPrimitive* DatumCsysByOffset(omuArguments&);
    omuPrimitive* DatumCsysByThreePoints(omuArguments&);
    omuPrimitive* DatumCsysByTwoLines(omuArguments&);

    omuPrimitive* GetDatum();

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;
    QString CommandPath(const QString&, const QString&, omuArguments&) const;

private:

    bool CheckClientData();

    // FeatureList Client etc.
    ftrFeatureList* flist; // 640, 80
    uint pnum; // 648, 162

    ftrPrimaryObjShortcut _primaryObjShortcut; // 656, 82
    ftrPrimaryObject* _primaryObj; // 680, 85
};


#endif  // #ifdef dtmKDatumFragment_h