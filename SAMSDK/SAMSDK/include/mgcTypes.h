// mgc_Types.h

#ifndef mgcTypes_h
#define mgcTypes_h

// Begin local includes
#include <omiTypes.h>
#include <omuPrimEnum.h>


enum mgcGeoRegionEnm 
{
    mgc_GeoRegionCell = 1,
    mgc_GeoRegionFace,
    mgc_GeoRegionEdge,
    mgc_GeoRegionUnknown
};

enum mgcMassPropertiesErrorEnm 
{
    mgc_UnsupportedEntities = 1, //beams, axisymmetic elements
    mgc_MissingThickness, //thick = -1.0, section not found or type NYI
    mgc_ZeroThickness, //thick == 0.0 solid section assigned, use geometry value 
    mgc_VariableThickness, //thick == -2.0 section uses field thickness or nodal thickness
    mgc_ThicknessNotApplicable, //thick == -3.0 some form of a shell but thickness n/a to this section
    mgc_MissingDensity,    //den = FLT_MAX
    mgc_NoMaterialDefined, //den = -FLT_MAX
    mgc_ZeroDensity, //den = 0.0
    mgc_UnsupportedDensity, //den < 0.0
    mgc_ShellOffsetsIgnored,  //shell offsets were not accounted for in the calculations
    mgc_MissingSectionAssignments, //missing section assignments
    mgc_UnsupportedSectionAssignment, //unsupported section assignment
    mgc_ReinforcementsSkipped, //skins, stringers were skipped
    mgc_SmearedProperties, //composite sections 
    mgc_NSMUnsupportedWires,   //nonstructural mass on wires is not supported
    mgc_IncorrectMIWithNSM,    //incorrect MI for geometry with NSM per volume and centroid at origin
    mgc_MissingBeamOrientations, //beam orientations are missing
    mgc_UnsupportedBeamProfiles, //unsupported beam profiles
    mgc_InternalError
};

enum mgcParametersEnm {
    mgc_UnitThickness = 1, //unit thickness is used
    mgc_UnitDensity //unit density is used
};

typedef omuPrimEnum<mgcMassPropertiesErrorEnm,1> mgcMassPropertiesErrorConst;
typedef omuPrimEnum<mgcParametersEnm,1> mgcParametersConst;

#endif  // #ifdef  mgcTypes_h


