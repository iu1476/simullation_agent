/* -*- mode: c++ -*- */
#ifndef ftrToolset_h
#define ftrToolset_h

#ifdef InterfacePragma
#pragma interface
#endif

// Begin local includes

//
// Forward Declarations
//
class ftrCmdClient;

//
// Class definition
//

class ftrToolset
{
public:

    // Access, Destructor
    static ftrToolset* TheToolset();
    // Get the singleton instance of the Toolset
    ~ftrToolset() {};

    // Set and Get Clients
    void SetCmdClient(ftrCmdClient* c) { cmdClient = c; }
    ftrCmdClient* GetCmdClient() { return cmdClient; }
    static void Finalize();

private:

    static ftrToolset* TheInstance;   // singleton
    ftrToolset();                     // Constructor
    ftrCmdClient* cmdClient;     // Toolset cmd client
};

#endif  // #ifdef ftrToolset_h