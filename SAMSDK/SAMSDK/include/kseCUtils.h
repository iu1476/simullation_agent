#ifndef kseCUtils_h
#define kseCUtils_h

// Begin local includes
#include <mdlRepository.h>
#include <kseCTypeTable.h>
#include <omiIntTablePtr.h>
#include <cowMapInt2ListInt.h>
#include <utlBtreeString2Ptr.h>

// Forward Declarations
class kbpCBeamProfile;
class kseCConnectorSection;
class kseCSection;
class gslPersistentVector;
class bmeTrussOrBeamData;

class kseCUtils
{
public:
    kseCUtils() {};
    ~kseCUtils() {};

    enum DimensionEnm
    {
        ZERO_DIM,
        ONE_DIM,
        TWO_DIM,
        THREE_DIM,
        ANY_DIM
    };

    //Exact copy of enum bdoSpace
    enum ModelSpaceEnm 
    {
        THREED_SPACE = 2000,
        TWOD_SPACE,
        AXISYMMETRIC_SPACE,
        UNKNOWN_SPACE
    };

    //Exact copy of enum bdoAnalysis
    enum AnalysisEnm 
    {
        UNKNOWN_ANALYSIS = 4000,
        DEFORMABLEBODY_ANALYSIS,
        DISCRETERIGIDSURFACE_ANALYSIS,
        ANALYTICRIGIDSURFACE_ANALYSIS,
        EULERIAN_ANALYSIS
    };

    // Error codes in the return values......
    // if den == -FLTMAX No Material was defined/found
    // if den == FLTMAX No density was defined
    // if den < 0.0 value comes from temperature/field dependent density, OR
    //              missing material value for one or more plies in the composite Section

    // if thick == 0.0 solid section assigned, use geometry value
    // if thick == -1.0 section not found or type NYI
    // if thick == -2.0 section uses field thickness or nodal thickness
    // if thick == -3.0 some form of a shell but thickness n/a to this section
    // if thick == -4.0 Continuum Shell, use the geometry thickness
    static void GetSectionInformation(
        const kseCSection& section,
        const mdlRepository& matCntr,
        const mdlRepository& prCntr,
        bool isGeomCellHit,
        double& thick, double& den, double& aDen,
        bmeTrussOrBeamData*& trussBeamData,
        bool& oSupportedSection,
        bool& oHasCompositeSection,
        bool& oHasEulerianSection,
        bool& oHasBeamOrTrussSection,
        bool& oHasGasketBehavior,
        bool negativeError = false
    );

    static void GetBeamSectionData(
        const kbpCBeamProfile& profile,
        bmeTrussOrBeamData*& trussBeamData,
        double den
    );

    static DimensionEnm Dimension(typTypeTag secttype);

    static bool IsValidType(
        int modelSpace,
        DimensionEnm regionDim,
        int deformableAnalysis,
        typTypeTag secttype
    );

    static bool IsConnectorSectionEmpty(const kseCConnectorSection&);
    static bool IsConnectorConstitutiveReferencesSetDefault(const kseCConnectorSection&);
};

#endif