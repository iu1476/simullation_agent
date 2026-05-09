/* -*- mode: c++ -*- */
#ifndef mgcSeedingController_h
#define mgcSeedingController_h

//
// Forward declerations
//

class gmlCoedgeGI;
class gmlVertexGI;
class gmlGeometricComponent;
class gmlGeometricModel;
class asoFPartInstance;
class ftrPrimaryObject;
class gmlInstanceGC;
class mgtMeshPart;
class mgtMeshPartArray;
class ftrFeatureList;

//
// Includes
//

// Begin local includes

#include <gmlInstanceGC.h>
#include <gmlICoedge.h>
#include <caxMeshPropData.h>
#include <caxEnum.h>
#include <cmdCWIP.h>
/* todo
#include <odiKModelShortcut.h>
*/
/////////////////////////////////////////////////////////////////////
//
// ####################### ENQUIRY FUNCTIONS #####################
//
//    THESE FUNCTIONS ARE PURELY QUERY AND DO NOT CHANGE THE MODEL
//
/////////////////////////////////////////////////////////////////////

//
//   Query methods for the seeds along a given edge
//

extern bool mgcGetEdgeSeedingMethod(const gmlICoedge& coedge, caxSeedType& seed_type, double& deviationFactor);

extern int mgcGetEdgeSeedNumElem(const gmlICoedge& coedge);

extern double mgcGetEdgeSeedAverageSize(const gmlICoedge& coedge);

extern double mgcGetEdgeSeedBias(const gmlICoedge& coedge);

extern caxSeedStatus mgcGetEdgeSeedConstraint(const gmlICoedge& coedge);

extern int mgcGetEdgeSeedVertexAdjToSmallestElem(const gmlICoedge& coedge);

extern bool mgcGetEdgeSeedBiasMethod(const gmlICoedge& coedge, caxSeedBiasMethod& bias_method);

extern bool mgcGetSmallestElementLocation(const gmlICoedge& coedge, bool& smallest_elem_at_ends);

extern double mgcGetEdgeSeedDeviationFactor(const gmlICoedge& coedge);

extern double mgcGetEdgeSeedMinSizeFactor(const gmlICoedge& coedge);

extern double mgcGetEdgeSeedBiasMinSize(const gmlICoedge& coedge);

extern double mgcGetEdgeSeedBiasMaxSize(const gmlICoedge& coedge);

//
//   Query methods for part seeds for a given part/instance
//

extern double mgcGetPartSeedSize(const mgtMeshPart& part);

extern caxSeedStatus mgcGetPartSeedConstraint(const mgtMeshPart& this_part);

extern double mgcGetPartSeedDeviationFactor(const mgtMeshPart& this_part);

extern double mgcGetPartSeedMinSizeFactor(const mgtMeshPart& this_part);


extern bool mgcEdgeHasUserSeeds(const gmlListInstanceGC&);

extern void mgcEdgeSeedsDefaultElemSize(
    const gmlListInstanceGC& coedgesOnInstance,
    double& max_edge_length_rnd,  // rounded-off max edge len.
    double& elem_size);

extern bool mgcGetPartsSeedsElemLength(
    const mgtMeshPartArray& part_array,
    double& length);

void mgcGetPartSeedCurvatureControls(
    const mgtMeshPartArray& part_array,
    int& apply_curv_control,
    double& deviation_factor,
    int& apply_min_size,
    double& min_size_factor);

extern bool mgcSamePartSeedsConstraint(const mgtMeshPartArray& part_array,
    caxSeedStatus new_seed_constraints);

extern bool mgcConsistentPartSeedsConstraint(const mgtMeshPartArray& part_array);

extern bool mgcSameSeedsConstraint(const gmlListInstanceGC& coedge_igc_list, caxSeedStatus new_seed_constraints);

extern caxSeedStatus mgcGetFirstSeedConstraint(const gmlListInstanceGC& coedge_igc_list);

extern bool mgcSomeEdgesSeededWithEdgeTool(const gmlListInstanceGC&);

extern void mgcGetAllEdgesToBeSeeded(const gmlListInstanceGC& input_ce, gmlListInstanceGC& out_ce);

//   Find the sense of the bias with respect to the coedge
extern bool mgcGetBiasSense(
    const gmlCoedgeGI* coedge,
    const double sample_x,
    const double sample_y,
    const double sample_z);


// If a coedge bounding the given region is seeded then return TRUE
// Otherwise check that the coedge is path connected to an edge
// with seeds.

extern bool mgcIsRegionSeeded(const gmlGeometricComponent* gc);

//     test whether at least one of the coedges that bound the given regions
//     is seeded. In this case method returns TRUE.
extern bool mgcAreRegionsSeeded(gmlListInstanceGC&);


extern void mgcSetSeededRegions(gmlListInstanceGC& regions, gmlListInstanceGC& seeded_regions);

extern bool mgcAreRegionsSeeded(const gmlGeometricComponent**, int);

//     Test whether at least one of the coedges that bound a GM in any
//     of the parts is seeded.
//     If all given GMs are seeded then method returns true.
extern bool mgcIsGMSeeded(const gmlGeometricModel*);



//     Test whether at least one of the coedges that bound a GM in any
//     of the parts is seeded.
//     If all given GM are seeded then method returns true.
extern bool mgcArePartsSeeded(const mgtMeshPartArray& parts);

extern  void mgcSetSeededParts(mgtMeshPartArray& parts);


extern bool mgcPartSeedsViolatesMesh(const mgtMeshPartArray& parts, bool ignore_bottom_up = true);

extern bool mgcPOHasPrtSeeds(const ftrPrimaryObject&);

extern bool mgcPartHasPrtSeeds(const mgtMeshPart& this_part);

extern bool mgcPartsHavePrtSeeds(const mgtMeshPartArray& this_parts);




////////////////////////////////////////////////////////////////
//
//  THESE FUNCTIONS ARE JUST CALLED WITHIN THE CONTROLLER CODE
//
////////////////////////////////////////////////////////////////


//     This functions returns true if at least one of the edges is seeded
//     and if all seeded edges have the same last to first ratio.
//     In this case, the ratio is returned
extern bool mgcConsistentSeedsLFRatio(
    const gmlCoedgeGI** coedges,
    const int num_ce,        // number of coedges
    double& ratio);


extern const gmlVertexGI* LocateStartVertex(const gmlCoedgeGI*,
    const double x,
    const double y,
    const double z);


//   Reverse the seeding bias of an edge.
extern void mgcReverseBias(
    const gmlCoedgeGI** coedges,
    const int num_ce);               // number of coedges


// this function returns true if the coedges passed to it are seeded

extern bool mgcAreCoedgesSeeded(const gmlCoedgeGI** coedges, const int num_ce);

extern bool mgcIsPartSeeded(const mgtMeshPart& this_part);

////////////////////////////////////////////////////////////////
//
//  ##################  ASSIGNMENT FUNCTIONS ###################
//
//                 THESE FUNCTIONS CHANGE THE MODEL
//
////////////////////////////////////////////////////////////////



//   Set edge seeds on all given edges. Uniform distribution by number is
//   applied
extern void mgcSetEdgeSeeds(
    const gmlListInstanceGC& coedge_igc_list,
    const int num_elem,
    const caxSeedStatus constraints,
    bool num_elem_asis,
    bool constraints_asis,
    ftrFeatureList* fl);


//   Set edge seeds on all given edges. Uniform distribution by size is
//   applied
extern void mgcSetEdgeSeeds(
    const gmlListInstanceGC& coedge_igc_list,
    const double elem_length,
    const double max_relative_sag,
    const double min_elem_sz_factor,
    const caxSeedStatus constraints,
    bool elem_length_asis,
    bool max_relative_sag_asis,
    bool min_elem_sz_factor_asis,
    bool constraints_asis,
    ftrFeatureList* fl);


//   Set seed constraints on all given edges. Edges must be seeded locally.
extern void mgcSetSeedConstraints(
    const gmlListInstanceGC& coedge_igc_list,
    const caxSeedStatus constraints,
    ftrFeatureList* fl);


//   Set edge seeds on all given edges. Method sets biased seeds by Number
//   The senses indicate on what side of edge to put the smallest element.
//   If true the smallest element will be next to the size with lower parameters
extern void mgcSetEdgeSeeds(
    const gmlListInstanceGC& coedge_igc_list,
    const bool* senses,
    double bias,
    const int num_elem,
    const caxSeedStatus constraints,
    const caxSeedBiasMethod biasMethod,
    bool bias_asis,
    bool num_elem_asis,
    bool constraints_asis,
    ftrFeatureList* fl);



//   Set edge seeds on all given edges. Method sets biased seeds by Sizes
//   The senses indicate on what side of edge to put the smallest element.
//   If true the smallest element will be next to the size with lower parameters
extern void mgcSetEdgeSeeds(
    const gmlListInstanceGC& coedge_igc_list,
    const bool* senses,
    double minSize,
    double maxSize,
    const caxSeedStatus constraints,
    const caxSeedBiasMethod biasMethod,
    bool minSize_asis,
    bool maxSize_asis,
    bool constraints_asis,
    ftrFeatureList* fl);


//   Apply edge seeds to all given edges. Method sets biased seeds by both
//   Number and Sizes sizes after SeedControls are constructed.
//   (this is a common part of both SetEdgeSeeds (by Number and by Sizes) to avoid copy-paste)
extern void mgcApplyBiasSeedsToEdges(
    const gmlListInstanceGC& coedge_igc_list,
    const bool* senses,
    ftrFeatureList* fl,
    const caxSeedControls& fwd_seed_ctrls,
    const caxSeedControls& rev_seed_ctrls);


//     Set Edge seeds in all unseeded edges of given GMs
extern void mgcSetPartSeedsInGM(
    const gmlGeometricModel* this_gm,
    int inst_id,
    const double elem_length,
    const double max_relative_sag,
    const double min_elem_sz,
    const caxSeedStatus constraints,
    ftrFeatureList* fl);

//     Set Edge seeds in all unseeded edges of given part
extern void mgcSetPartSeedsInPart(
    mgtMeshPart& this_part,
    const double elem_length,
    const double max_relative_sag,
    const double min_elem_sz,
    const caxSeedStatus constraints);

//     Set Edge seeds in all unseeded edges in a given array of parts
extern void mgcSetPartSeedsInParts(
    mgtMeshPartArray& parts,
    const double elem_length,
    const double max_relative_sag,
    const double min_elem_sz,
    const caxSeedStatus constraints);

/* todo
//     Set Edge seeds in all edges of given part
//     based on local edge curvature and field variables
extern void mgcSetPartSeedsBySolutionInPart(
    mgtMeshPart& this_part,
    const double elem_length,
    const double lowTemp,
    const double hiTemp,
    const double hiTempFactor,
    const caxSeedStatus constraints,
    const ftrPrimaryObject& assy,
    const odiKModelShortcut& modelSC);

//     Set Edge seeds in all edges in a given array of parts
//     based on local edge curvature and field variables
extern void mgcSetPartSeedsBySolutionInParts(
    mgtMeshPartArray& parts,
    const double elem_length,
    const double lowTemp,
    const double hiTemp,
    const double hiTempFactor,
    const caxSeedStatus constraints,
    const ftrPrimaryObject& assy,
    const odiKModelShortcut& modelSC);

*/

extern void mgcRemovePartSeeds(const mgtMeshPartArray& the_parts);


// Remove the edge seeds from the Coedge and all its partners
extern void mgcRemoveEdgeSeeds(
    const gmlListInstanceGC&,
    ftrFeatureList* fl);



extern void mgcGetNodalSeedPosMismatch(
    const mgtMeshPart& part,
    int& num_edge_nodes,
    int& num_mismatched_nodes,
    double& aver_mismatch,
    double& worst_mismatch);

extern void mgcAlignInitialSingleBiasSenses(
    const gmlListInstanceGC& coedge_igc_list,
    bool* senses);

extern void mgcAlignInitialDoubleBiasSenses(
    const gmlListInstanceGC& coedge_igc_list,
    bool* senses);

#endif  // #ifdef mgcSeedingController_h