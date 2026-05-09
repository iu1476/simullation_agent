/*   -*- mode: c++ -*-   */
#ifndef inpSurfaceFixupVisitor_h
#define inpSurfaceFixupVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpSurfaceFixupVisitor
//
// Description:  Correct surface names.  This is an abstract base class.
//               Derived fixup visitors should implement the actual method
//               to fixup the surfaces names.
//

// Includes

// Forward declarations

// Begin local includes

#include <inpVisitor.h>
#include <inpKeyword.h>
#include <inpMSurfaceMap.h>
#include <cowListInt.h>

// Class definition

class inpSurfaceFixupVisitor : public inpVisitor
{
public:

    inpSurfaceFixupVisitor(const inpMSurfaceMap& surfaceMap);
    virtual ~inpSurfaceFixupVisitor();

protected:

    // Pure virtual functions for correcting sets or surfaces.

    virtual void DefaultAction(inpKeyword&); // Nothing in this case
    virtual QString FixupSurfaceName(const QString& data,
        const QString& assemblyName,
        const QString& instanceName,
        const QString& partName) const = 0;

    virtual void ReplaceSurfaceData(
        inpKeyword&,
        const cowListInt& columns,
        int rowIncrement = 1,
        int startRow = 0) const;
    virtual void ReplaceSurfaceAllData(inpKeyword&) const;
    virtual void ReplaceSurfaceParameter(
        inpKeyword&,
        const QString& parameterName) const;

    // The following keywords need to have their surfaces fixed up.

    virtual void VisitCavityDefinition(inpKeyword&);
    virtual void VisitClearance(inpKeyword&);
    virtual void VisitContactClearanceAssignment(inpKeyword&);
    virtual void VisitContactControls(inpKeyword&);
    virtual void VisitContactControlsAssignment(inpKeyword&);
    virtual void VisitContactExclusions(inpKeyword&);
    virtual void VisitContactFile(inpKeyword&);
    virtual void VisitContactFormulation(inpKeyword&);
    virtual void VisitContactInclusions(inpKeyword&);
    virtual void VisitContactInitializationAssignment(inpKeyword&);
    virtual void VisitContactInterference(inpKeyword&);
    virtual void VisitContactOutput(inpKeyword&);
    virtual void VisitContactPair(inpKeyword&);
    virtual void VisitContactPrint(inpKeyword&);
    virtual void VisitContactPropertyAssignment(inpKeyword&);
    virtual void VisitContactResponse(inpKeyword&);
    virtual void VisitContactStabilization(inpKeyword&);
    virtual void VisitCoSimulationRegion(inpKeyword&);
    virtual void VisitCoupling(inpKeyword&);
    virtual void VisitDebond(inpKeyword&);
    virtual void VisitDsecharge(inpKeyword&);
    virtual void VisitDsecurrent(inpKeyword&);
    virtual void VisitDsflow(inpKeyword&);
    virtual void VisitDsflux(inpKeyword&);
    virtual void VisitDsload(inpKeyword&);
    virtual void VisitEulerianBoundary(inpKeyword&);
    virtual void VisitEulerianMeshMotion(inpKeyword&);
    virtual void VisitFastener(inpKeyword&);
    virtual void VisitFluidCavity(inpKeyword&);
    virtual void VisitFluidExchange(inpKeyword&);
    virtual void VisitIncidentWave(inpKeyword&);
    virtual void VisitIncidentWaveInteraction(inpKeyword&);
    virtual void VisitInitialConditions(inpKeyword&);
    virtual void VisitIntegratedOutput(inpKeyword&);
    virtual void VisitIntegratedOutputSection(inpKeyword&);
    virtual void VisitModelChange(inpKeyword&);
    virtual void VisitNonStructuralMass(inpKeyword&);
    virtual void VisitNormal(inpKeyword&);
    virtual void VisitPreTensionSection(inpKeyword&);
    virtual void VisitPressurePenetration(inpKeyword&);
    virtual void VisitRadiationFile(inpKeyword&);
    virtual void VisitRadiationOutput(inpKeyword&);
    virtual void VisitRadiationPrint(inpKeyword&);
    virtual void VisitRadiationViewfactor(inpKeyword&);
    virtual void VisitRigidBody(inpKeyword&);
    virtual void VisitRigidSurface(inpKeyword&);
    virtual void VisitSectionFile(inpKeyword&);
    virtual void VisitSectionPrint(inpKeyword&);
    virtual void VisitSflow(inpKeyword&);
    virtual void VisitSfilm(inpKeyword&);
    virtual void VisitShellToSolidCoupling(inpKeyword&);
    virtual void VisitSimpedance(inpKeyword&);
    virtual void VisitSpotWeld(inpKeyword&);
    virtual void VisitSradiate(inpKeyword&);
    virtual void VisitSubmodel(inpKeyword&);
    virtual void VisitSurface(inpKeyword&);
    virtual void VisitSurfaceSmoothing(inpKeyword&);
    virtual void VisitSurfacePropertyAssignment(inpKeyword&);
    virtual void VisitTie(inpKeyword&);

    inpMSurfaceMap surfaces;
};

#endif /* inpVisitor_h */