/* -*- mode: c++ -*- */
#ifndef korKModelFragment_h
#define korKModelFragment_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korKModelFragment.h
//
// Description:  Describe the python command language interface to the
//               step module functionality.
//
// Includes
// Begin Local Includes
#include <basModelFragment.h>

// Forward Declarations
class korCFieldOutput;
class korCFieldOutputState;
class korKFieldOutputIntObj;
class korCHistoryOutput;
class korCHistoryOutputState;
class korKHistoryOutputIntObj;
class korCIntegratedOutputSection;
class korKIntegratedOutputSectionIntObj;
class omuArguments;


// Class definition
class korKModelFragment : public basModelFragment
{
public:

    korKModelFragment();
    omuPrimitive *Copy() const;

    // Methods

    omuPrimitive* CopyOutput(omuArguments&);

    omuPrimitive* FieldOutput(omuArguments&);
    omuPrimitive* HistoryOutput(omuArguments&);
    omuPrimitive* IntegratedOutputSection(omuArguments&);

    // Members
    omuPrimitive* GetFieldOutputs() const;
    omuPrimitive* GetHistoryOutputs() const;
    omuPrimitive* GetIntegratedOutputSections() const;

    // inherited method to modify command path to trigger query
    virtual QString CommandPath(
                    const QString &, 
		    const QString &,
		    omuArguments &) const;

private:
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
    // todo 
    //static omuInterfaceObj::deprecatedMemberTable dmembers[];
};

#endif  // #ifdef korKModelFragment_h
