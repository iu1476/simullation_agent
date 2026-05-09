/* -*- mode: c++ -*- */
#ifndef asoKModelFragment_h
#define asoKModelFragment_h

//
// Begin Local Includes
//
#include <basModelFragment.h>

//
// Forward Declarations
//

//
// Class definition
//
class asoKModelFragment : public basModelFragment
{
public:
    ///
    // Constructs asoKModelFragment object.
    //
    asoKModelFragment();

    ///
    // Copy constructor.
    //
    asoKModelFragment(const asoKModelFragment&);

    ///
    // Destructs asoKModelFragment object.
    //
    ~asoKModelFragment();

    ///
    // Gets the assembly interface object.
    //
    omuPrimitive* GetAssembly();

    ///
    // Checks if the assembly is loaded.
    //
    omuPrimitive* IsAssemblyLoaded();

    ///
    // Converts all the sketches to new sketch.
    //
    // NOTE: Why this is in the assembly code.
    //
    omuPrimitive* ConvertAllSketches(omuArguments& args);

    ///
    // Creates an Instance using an Instance from another Model
    ///
    omuPrimitive* Instance(omuArguments& args);

    // Set Acis version on all gmu_features

    omuPrimitive* SetAcisVersion(omuArguments& args);

    // Get linked instances
    omuPrimitive* GetLinkedInstances(void);

    // Get linked parts
    omuPrimitive* GetLinkedParts(void);

    // Link for co-simulation
    omuPrimitive* LinkInstances(omuArguments& args);

    //
    // Overridden virtual copy constructor
    //
    omuPrimitive* Copy() const;

}; // Class asoKModelFragment

#endif  // #ifdef asoK_ModelFragment_h