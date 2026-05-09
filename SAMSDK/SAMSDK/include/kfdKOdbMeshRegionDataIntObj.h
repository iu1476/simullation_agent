/*   -*- mode: c++ -*-   */
#ifndef kfdKOdbMeshRegionDataIntObj_h
#define kfdKOdbMeshRegionDataIntObj_h

// Includes

// Begin local includes
#include <kfdCOdbMeshRegionData.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>
#include <omuPrimNumber.h>


// Forward declarations
class omuPrimitive;

basSHORTCUT_DECL(kfdCOdbMeshRegionData, kfdKOdbMeshRegionDataShortcut);

class kfdKOdbMeshRegionDataIntObj : public omuInterfaceObj
{
public:
    kfdKOdbMeshRegionDataIntObj();
    kfdKOdbMeshRegionDataIntObj(const kfdKOdbMeshRegionDataShortcut&);

    ~kfdKOdbMeshRegionDataIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions
    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetAverage() ;
    omuPrimitive* GetAverageCriteria() ;
    omuPrimitive* GetAverageDispalyedOnly() ;
    omuPrimitive* GetAverageRegions();
    omuPrimitive* GetComplexAngle();
    omuPrimitive* GetComplexAlgorithm();
    omuPrimitive* GetCoordinateSystem();
    omuPrimitive* GetDataType();
    omuPrimitive* GrtDatumCsys();
    omuPrimitive* GetDisplayDataType();
    omuPrimitive* GetDisplayOutputPosition();
    omuPrimitive* GetFeatureAngle();
    omuPrimitive* GetFile();
    omuPrimitive* GetFrame();
    omuPrimitive* GetIncludeFreatureBounds();
    omuPrimitive* GetNumericForm();
    omuPrimitive* GetOutputPosition();
    omuPrimitive* GetQuantityToPlot();
    omuPrimitive* GetRefinementIndex();
    omuPrimitive* GetRefinementLabel();
    omuPrimitive* GetRefinementType();
    omuPrimitive* GetSectionPoint();
    omuPrimitive* GetStep();
    omuPrimitive* GetStorageType();
    omuPrimitive* GetTransformType();
    omuPrimitive* GetUseRegions();
    omuPrimitive* GetVariable();
    omuPrimitive* GetOdbFile();


    // Helper Functions
    virtual void ReadParameters(kfdCOdbMeshRegionData& odbMeshRegionData, omuArguments &args);

    const kfdKOdbMeshRegionDataShortcut& Shortcut() const { return shortcut; }
    const omuShortcut &BaseShortcut() const { return shortcut; }
    static const char* TypeName() { return kfdCOdbMeshRegionData::constructorCmd(); }

protected:
    kfdKOdbMeshRegionDataShortcut shortcut;
};


#endif
