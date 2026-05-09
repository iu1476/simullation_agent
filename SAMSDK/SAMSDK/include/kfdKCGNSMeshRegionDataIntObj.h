/*   -*- mode: c++ -*-   */
#ifndef kfdKCGNSMeshRegionDataIntObj_h
#define kfdKCGNSMeshRegionDataIntObj_h

// Includes

// Begin local includes
#include <kfdCCGNSMeshRegionData.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>
#include <omuPrimNumber.h>


// Forward declarations
class omuPrimitive;

basSHORTCUT_DECL(kfdCCGNSMeshRegionData, kfdKCGNSMeshRegionDataShortcut);

class kfdKCGNSMeshRegionDataIntObj : public omuInterfaceObj
{
public:
    kfdKCGNSMeshRegionDataIntObj();
    kfdKCGNSMeshRegionDataIntObj(const kfdKCGNSMeshRegionDataShortcut&);

    ~kfdKCGNSMeshRegionDataIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions
    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetCGNSFile();


    // Helper Functions
    virtual void ReadParameters(kfdCCGNSMeshRegionData& cngsMeshRegionData, omuArguments &args);

    const kfdKCGNSMeshRegionDataShortcut& Shortcut() const { return shortcut; }
    const omuShortcut &BaseShortcut() const { return shortcut; }
    static const char* TypeName() { return "CGNSMeshRegionData"; }

protected:
    kfdKCGNSMeshRegionDataShortcut shortcut;
};


#endif
