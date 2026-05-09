/* -*- mode: c++ -*- */
#ifndef caxMeshPropUtils_h
#define caxMeshPropUtils_h


// Begin local includes
#include <caxStruct.h>
#include <caxEnum.h>
#include <qglobal.h>
// End local includes

class omiBlkBitVect;
class caxSeedControls;

extern "C"
{

    ///	If the given entity is a face, then just clear the attribute
    ///	on that face. Otherwise, if the entity is a edge then
    ///	clear the attribute on each face around the edge.
    int caxMeshPropUtils_ClearMapCornersProp(caxENTITY* pEnt ///< CAX Entity  
    );

    ///	clear the Sweep type attribute of the body
    int caxMeshPropUtils_ClearSweepPathProp(caxENTITY* pEnt ///< CAX Entity  
    );


    /// Copy the specified kind of property from one GC to the
    /// other. Functions assumes the from_carrier holds that actual
    /// attribute. If it doesn't nothing is done.
    int  caxMeshPropUtils_CopyPropFromTo(caxENTITY* pEnt1, ///< From CAX Entity
        caxENTITY* pEnt2,  ///< To CAX Entity
        caxPropertyKind prop_kind ///< CAX_enum
    );


    /// Clear the Element type attribute of the body
    int caxMeshPropUtils_DeleteElemTypeProp(caxENTITY* pEnt, ///<Input CAX Entity
        uint layerId);   /// layer for reinforcements


///	Clear the EdgeSeed type attribute of the body
    int caxMeshPropUtils_DeleteEdgeSeedProp(caxENTITY* pEnt ///<Input CAX Entity
    );


    /// Retreive the PartSeedProp attribute and delete it
    int  caxMeshPropUtils_DeletePartSeedProp(caxBODY* pBody ///<CAX Body
    );




    ///This function can be indirectly called in gmUtils caxElemControls has three variables
    ///of type caxElemControlsParams Class and we intend to fill caxElemControlsParams through
    ///the below mentioned Cax function

    int caxMeshPropUtils_ElemCtrlParams_GetData(
        const caxENTITY* pEnt, ///<CAX Entity
        uint layerId,    /// Layer for reinforcements; 0 for base mesh
        char pElemType[16],  /// Element type label
        caxGeomOrder* pGeomOrder, ///<CAX Enum returned
        caxElemLibrary* pElemLib,///<CAX Enum returned
        int* pHrGlsStiffnessDefined,
        int* pBendingHrGlsDefined,
        int* pDrillingHrGlsDefined,
        int* pLengthRatioDefined,

        double* pHrGlsStiffness,
        double* pBendingHrGls,
        double* pDrillingHrGls,

        caxKinematicSplit* pKineSplit, ///<CAX Enum returned
        caxHourglassControl* pHrGlsControl,///<CAX Enum returned
        double* pWeightFactor,
        caxSoAccuracy* pSoAccuracy,		///<CAX Enum returned
        caxStressRate* pStressRate,		///<CAX Enum returned

        int* pDisplHrGlsDefined,
        int* pRotHrGlsDefined,
        int* poOPDispHrGlsDefined,

        double* pDisplHrGls,			//returned double values
        double* pRotHrGls,
        double* pOOPDispHrGls,
        double* pLengthRatio,
        caxDistortionControl* pDistortionCtrl,

        int* pMaxDegradationDefined,
        int* pViscosityDefined,
        int* pLinearBulkViskDefined,
        int* pQuadraticBulkViskDefined,

        double* pGetMaxDegradation,
        double* pGetViscosity,
        caxElemDeletion* pGetElemDeletion,
        double* pGetLinearBulkVisk,
        double* pGetQuadraticBulkVisk,

        int type
    );



    /// Checks a MapRegionProperty associated with the given Instance GC.
    int caxMeshPropUtils_GcHasAMapRegionProp(caxENTITY* pEnt, ///<CAX Entity  
        int* pHas_map_rgn_prop ///<returned bool 
    );




    /// Checks a SweepRegionProperty associated with the given Instance GC.
    int caxMeshPropUtils_GcHasASweepRegionProp(caxENTITY* pEnt, ///<CAX Entity
        int* pHas_swp_prop///<returned bool
    );



    /// Checks a SweepRegionProperty associated with the given Instance GC.
    int caxMeshPropUtils_GcHasEdgeSeedProp(const caxENTITY* pEnt, ///<CAX Entity  
        int* pHas_seed_prop  ///< returned bool 
    );


    /// Returns TRUE if the given coedge has a Part Seed property
    int  caxMeshPropUtils_GcHasPartSeedProp(const caxBODY* pBody,///< CAX_Body from bodywrapper
        int* pHas_seed_prop ///< returned bool
    );




    //Returne the GC vertex
    int caxMeshPropUtils_GetMapRgnCorners(caxENTITY* pEnt, ///< CAX Entity
        int* num_corners,
        const void*** vGmlvert ///< actually gml vertices
    );


    //Returne the GC coedge
    int caxMeshPropUtils_GetPartnerChildCoed(const caxENTITY* pEnt, ///< CAX Entity
        void** pPartner_gml_coed ///< actually gml coedge
    );


    ///   Return the mesh order attribute for the given gc
    int  caxMeshPropUtils_GetMeshOrderData(const caxENTITY* pEnt, ///< CAX Entity
        caxGeomOrder* pGeom_order ///< CAX Enum returned 
    );



    /// Get the mesh control data from the attribute of BODY
    int caxMeshPropUtils_GetMeshControlData(const  caxENTITY* pEnt, ///< CAX Entity
        caxMeshTopology* meshTopology,  ///< CAX Enum returned
        caxMeshTechnique* meshTechnique, ///< CAX Enum returned
        caxMeshAlgorithm* meshAlgorithm, ///< CAX Enum returned
        caxMeshTransition* meshTransition, ///< CAX Enum returned
        caxAllowStructAlg* allowStruct, ///< CAX Enum returned
        double* pGrowthRatio ///< Returned growth ratio
    );

    /// Get the data from the attribute of Body
    int  caxMeshPropUtils_GetPartSeedControlData(
        const caxBODY* pBody, ///< CAX Body
        caxSeedControls* seed_ctrls /// Seed Controls
    );

    /// Get the data from the attribute of Body
    int caxMeshPropUtils_GetSeedControlData(
        const caxENTITY* pEnt, ///< CAX Entity
        const caxBODY* pBody, ///< CAX Body
        caxSeedControls* seed_ctrls ///< Seed Controls
    );

    /// Returne the GC coedge
    int  caxMeshPropUtils_GetSweepPathFromProp(caxENTITY* pEnt, ///< CAX Entity
        int* pCoedge_aligned,
        const void** pCoedge ///< Actually gml_Coedgegl
    );

    /// Sets the MeshControls on attributes of Entity
    int caxMeshPropUtils_ResetMeshControlsMeshTech(caxENTITY* pEnt///< CAX Entity
    );


    /// Sets the SeedStatus on attributes of coedges
    int caxMeshPropUtils_ResetSeedStatus(caxENTITY_LIST* pEnt_list, ///< CAX EntityList  
        caxSeedStatus  status ///<CAX Enum
    );


    /// Find all mesh property feature ids that exist on the acis model
    void caxMeshPropUtils_GetMeshPropFeats(const caxBODY* body,
        omiBlkBitVect& feats);

} // end extern c 

#endif
