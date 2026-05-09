/* -*- mode: c++ -*- */
#ifndef rgnKRegionToolset_h
#define rgnKRegionToolset_h

//
// Forward Declarations
//
class rgnKPytModule;
class rgnKRegionFragment;

//
// Begin Local Includes
//

#include <rgnKModeFactory.h>
#include <omiSingleton.h>
//
// Constants
//

//
// Forward Declarations
//
class ftrCmdClient;

//
// Class definition
//

class rgnKRegionToolset : public omiSingleton<rgnKRegionToolset>
{
    friend class omiSingleton<rgnKRegionToolset>;
    rgnKRegionToolset();

public:
    ~rgnKRegionToolset();
    //
    // Get Python module of the toolset
    //
    rgnKPytModule* PytModule()const { return pytModule; }
    rgnKRegionFragment* RegionFragment() const { return  regionFragment; }

private:
    rgnKPytModule* pytModule;      // python module
    rgnKRegionFragment* regionFragment; // Toolset fragment
    rgnKModeFactory  factory;
};

#endif  // #ifdef rgnKRegionToolset_h