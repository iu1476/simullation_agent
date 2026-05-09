/* -*- mode: c++ -*- */
#ifndef kefKAssemblyFragment_h
#define kefKAssemblyFragment_h

//
// Begin Local Includes
//
#include <ftrPrimaryObjFragment.h>

//
// Forward Declarations
//
class omuPrimTuple;
class omuArguments;
class omuPrimTuple;
class basMdb;

//
// Class definition
//

class kefKAssemblyFragment : public ftrPrimaryObjFragment
{
public:
    kefKAssemblyFragment();
    omuPrimitive* Copy() const;

    omuPrimitive* ContourIntegral(omuArguments&);

    omuPrimitive* GetEngineeringFeatures() const;

    // inherited method to modify command path to trigger query
    virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;

private:
    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kefKAssemblyFragment_h