/*   -*- mode: c++ -*-   */
#ifndef inpModelParameterVisitor_h
#define inpModelParameterVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpModelParameterVisitor
//
// Description:  update inpModelParameters object by setting main parameters
//               of the model
//

// Includes

// Forward declarations
class inpModelParameters;
class inpKeyword;

// Begin local includes

#include <inpVisitor.h>

// Class definition

class inpModelParameterVisitor : public inpVisitor
{
public:

    inpModelParameterVisitor(inpModelParameters& modelPars);
    ~inpModelParameterVisitor();

protected:

    virtual void DefaultAction(inpKeyword&); // Do nothing

    // The following keywords might set model parameters

    virtual void VisitAssembly(inpKeyword&);
    virtual void VisitBeamSection(inpKeyword&);
    virtual void VisitDepvar(inpKeyword&);
    virtual void VisitDistributionTable(inpKeyword&);
    virtual void VisitElement(inpKeyword&);
    virtual void VisitImport(inpKeyword&);
    virtual void VisitInstance(inpKeyword&);
    virtual void VisitOrientation(inpKeyword&);
    virtual void VisitPart(inpKeyword&);
    virtual void VisitShellGeneralSection(inpKeyword&);
    virtual void VisitShellSection(inpKeyword&);
    virtual void VisitSymmetricModelGeneration(inpKeyword&);
    virtual void VisitStep(inpKeyword&);
    virtual void VisitStatic(inpKeyword&);
    virtual void VisitUserElement(inpKeyword&);

    void hasImportPartParameters(inpKeyword&);

    // Members

    inpModelParameters& _modelPars;

private:

    bool _perturbation; // flag for step type
};

#endif /* inpModelParameterVisitor_h */