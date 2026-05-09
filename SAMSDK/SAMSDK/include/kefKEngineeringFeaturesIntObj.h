/* -*- mode: c++ -*- */
#ifndef kefKEngineeringFeaturesIntObj_h
#define kefKEngineeringFeaturesIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <kefKEngineeringFeatureShortcut.h>
#include <ftrPrimaryObjShortcut.h>
#include <rgnCRegionList.h>

//
// Forward Declarations
//
class omuPrimTuple;
class omuArguments;
class omuPrimTuple;
class bas_Mdb;
class ftrPrimaryObject;
class kefCContourIntegral;

//
// Class definition
//

class kefKEngineeringFeaturesIntObj : public omuInterfaceObj
{
public:
    kefKEngineeringFeaturesIntObj(
                                   const kefKEngineeringFeaturesInPrimObjShortcut&,
                                   const ftrPrimaryObjShortcut&);
    omuPrimitive  *Copy () const;
    static const char *TypeName();

    // Methods
    omuPrimitive* PointMassInertia(omuArguments &);
    omuPrimitive* NonstructuralMass(omuArguments &);
    omuPrimitive* HeatCapacitance(omuArguments &);
    omuPrimitive* CopyInertia(omuArguments&);

    omuPrimitive* PointFastener(omuArguments &);
    omuPrimitive* DiscreteFastener(omuArguments &);
    omuPrimitive* CopyFastener(omuArguments&);

    omuPrimitive* ContourIntegral(omuArguments &);
    omuPrimitive* XFEMCrack(omuArguments &);
    omuPrimitive* CopyCrack(omuArguments&);
    omuPrimitive* DeleteSeamCrack(omuArguments&);
    omuPrimitive* AssignSeamCrack(omuArguments&);

    omuPrimitive* SpringDashpotToGround(omuArguments &);
    omuPrimitive* TwoPointSpringDashpot(omuArguments &);
    omuPrimitive* CopySpringDashpots(omuArguments&);

    // Members
    omuPrimitive* GetFasteners() const;
    omuPrimitive* GetInertias() const;
    omuPrimitive* GetCracks() const;
    omuPrimitive* GetSpringDashpots() const;
    omuPrimitive* GetAllSpringDashpots() const;


    // inherited method to modify command path to trigger query
    virtual QString CommandPath(
	const QString &,
	const QString &,
	omuArguments &) const;

private:
    void SetMethodsMembers();
    void BuildContourIntegralData(QString& model_name,
                                  ftrPrimaryObject& po,
                                  const QString& poName,
                                  kefCContourIntegral& contour,
                                  const rgnCRegionList& frontList,
                                  const rgnCRegionList& tipList,
                                  const QString& frontName,
                                  const QString& tipName);

    static omuInterfaceObj::methodTable methods[5];
    static omuInterfaceObj::memberTable members[];

    kefKEngineeringFeaturesInPrimObjShortcut efShortcut;
    ftrPrimaryObjShortcut poShortcut;

};

#endif  // #ifdef kefKEngineeringFeaturesIntObj_h
