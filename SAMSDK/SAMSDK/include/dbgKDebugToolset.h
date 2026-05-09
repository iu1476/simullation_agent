/* -*- mode: c++ -*- */
#ifndef dbgKDebugToolset_h
#define dbgKDebugToolset_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//

//
// Forward Declarations
//
class dbgKViewFragment;

//
// Class definition
//

class dbgKDebugToolset
{
public:

    // Access, Destructor
    static dbgKDebugToolset* TheToolset();
    // Get the singleton instance of the Toolset
    ~dbgKDebugToolset() {};

    // Set and Get Clients

    static void Finalize();

private:

    static dbgKDebugToolset* TheInstance;   // singleton
    static dbgKViewFragment* viewFragment;
    dbgKDebugToolset();  // Constructor
};

#endif  // #ifdef dbgKDebugToolset_h