/*   -*- mode: c++ -*-   */
#ifndef kfdKH5MeshRegionDataIntObj_h
#define kfdKH5MeshRegionDataIntObj_h

// Includes

// Begin local includes
#include <kfdCH5MeshRegionData.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>
#include <omuPrimNumber.h>


// Forward declarations
class omuPrimitive;

basSHORTCUT_DECL(kfdCH5MeshRegionData, kfdKH5MeshRegionDataShortcut);

class kfdKH5MeshRegionDataIntObj : public omuInterfaceObj
{
public:
    kfdKH5MeshRegionDataIntObj();
    kfdKH5MeshRegionDataIntObj(const kfdKH5MeshRegionDataShortcut&);

    ~kfdKH5MeshRegionDataIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions
    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetH5File();
	omuPrimitive* GetStepName();
	omuPrimitive* GetRrameIndex();
	omuPrimitive* GetVariableLabel();

	


    // Helper Functions
    virtual void ReadParameters(kfdCH5MeshRegionData& h5MeshRegionData, omuArguments &args);

    const kfdKH5MeshRegionDataShortcut& Shortcut() const { return shortcut; }
    const omuShortcut &BaseShortcut() const { return shortcut; }
    static const char* TypeName() { return kfdCH5MeshRegionData::constructorCmd(); }

protected:
    kfdKH5MeshRegionDataShortcut shortcut;
};


#endif
