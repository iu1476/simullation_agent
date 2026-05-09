/* -*- mode: c++ -*- */
#ifndef kcoKModelFragment_h
#define kcoKModelFragment_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kcoKModelFragment.h
//
// Description:  Describe the python command language interface to the
//               Constraint container.
//

// Includes

// Begin Local Includes

#include <basModelFragment.h>
#include <kcoKConstraintContainer.h>


// Forward Declarations

class kcoCConstraint;

// Class definition

class kcoKModelFragment : public basModelFragment
{
public:

    kcoKModelFragment();
    kcoKModelFragment(const kcoKModelFragment&);
    omuPrimitive* Copy() const;

    // Constraint functions attached to the model

    omuPrimitive* Equation(omuArguments&);
    omuPrimitive* Tie(omuArguments&);
    omuPrimitive* DAATie(omuArguments&);
    omuPrimitive* UnjournaledTie(omuArguments&);
    omuPrimitive* RigidBody(omuArguments&);
    omuPrimitive* EmbeddedRegion(omuArguments&);
    omuPrimitive* Coupling(omuArguments&);
    omuPrimitive* DisplayBody(omuArguments&);
    omuPrimitive* ShellSolidCoupling(omuArguments&);
    omuPrimitive* MPC(omuArguments&);

    omuPrimitive* CopyConstraint(omuArguments&);

    omuPrimitive* GetConstraints() const;

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;

private:

    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};
#endif  // #ifdef kcoKModelFragment_h
