/* -*- mode: c++ -*- */
#ifndef ampKAmplitudeToolset_h
#define ampKAmplitudeToolset_h

//
// Forward Declarations
//

class kamKPytModule;

//
// Begin Local Includes
//

#include <kamKModelFragment.h>

//
// Class definition
//

class ampKAmplitudeToolset
{
public:

    // Access, Destructor
    static ampKAmplitudeToolset* TheToolset();
    // Get the singleton instance of the Toolset
    ~ampKAmplitudeToolset() {};

    // Clients unnecessary, no module based flavors

    kamKPytModule* ThePytModule() { return thePytModule; }
    static void Finalize();

private:

    static ampKAmplitudeToolset* TheInstance;

    ampKAmplitudeToolset();

    kamKModelFragment* ampFragment;
    kamKPytModule* thePytModule;

};

# endif //     #ifdef ampKAmplitudeToolset_h