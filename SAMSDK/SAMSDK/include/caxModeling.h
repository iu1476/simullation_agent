/* -*- mode: c++ -*- */
#ifndef caxModeling_h 
#define caxModeling_h

// Begin local includes

#include <caxEnum.h>
#include <caxStruct.h>

class caxSweepOptions;
// End local includes

extern "C" {

    /// Adding cells 
    int	caxModeling_AddCells(caxENTITY_LIST* pFaces,	///< CAX Face List
        const caxIntArray* pSides	///< CAX Integer Array
    );
    /// Blend edges
    int caxModeling_BlendEdges(caxENTITY_LIST* pCedges, ///< Edges to blend 
        double radius,
        caxBlendType blndtyp, //< caxBLEND, caxCHAMFER
        int* chamfer_method_used ///0 if exactmetod used, 1if approx method is used
    );

    /// Wrapper over general boolean operation
    int caxModeling_Boolean(caxBODY* pToolBody,	///< tool body
        caxBODY* pBlankBody,	///< blank body
        caxBoolOp	operation,	///< type of Boolean operation
        int bRegular,		///< flag for whether boolean is regular
        int bRemoveSeams,///< flag for whether remove seams, TRUE by default
        int bCleanBdry, ///< flag for cleaning boundaries, TRUE by default 
        int* pFlag /// 0 if one or more are not good bodies, 
        ///	1 if both bodies are good.
    );

    /// deletes all bodies in the list and then clear the list
    int caxModeling_ClearList(caxENTITY_LIST* pEntList	///< Entity List 
    );

    /// to compress free lists, releasing unallocated memory, use sparingly
    int caxModeling_CompressFreeLists();

    /// stream to disk
    int caxModeling_InitializePageSystem(const char* page_file_name);
    int caxModeling_StreamToDisk(caxBODY* body);

    /// set acis evaluation caching on/off
    int caxModeling_SetEvalCache(int on_off);

    /// Deletes given entity which is actually a body
    int caxModeling_Delete(caxBODY* pBody	///< CAX Body to be deleted
    );

    /// Deletes cells from a given cell list's parent body
    int caxModeling_DeleteCells(caxENTITY_LIST* pCellList	///< CAX Entity List
    );

    /// Deletes edges from a given co-edges list's parent body
    int caxModeling_DeleteEdges(caxENTITY_LIST* pCoedgeList,	///< CAX Entity List
        bool addVertices = false
    );

    /// Deletes faces from a given face list's parent body
    int caxModeling_DeleteFaces(caxENTITY_LIST* pFaceList,	///< CAX Entity List
        int delete_cells
    );

    /// Deletes vertices from a given vertex list's parent body
    int caxModeling_DeleteVertices(caxENTITY_LIST* pVertexList	///< CAX Entity List
    );

    /// Lofts sections to create a body
    int caxModeling_Loft(caxENTITY_LIST* pSectionsArray,	///< Sections in space
        const	caxVector* pTangents,	///< Tangents at section
        const	double* pTanfactors,	///<Tangent Take off Factors
        caxPoint** pMapCurves,///<points defining mapping curves
        int		numMaps,	///< Number of mapping curves
        caxBODY* pOutputBody,	///<Lofted body
        int		isSolid,	///< enum value, which is equal to TRUE always.
        int* pBool	///< bool value returned
    );

    /// creates sheet body from given wire bodies
    int caxModeling_MakeSheetFromWire(caxENTITY* pEntity, ///< CAX Entity
        caxFACE* pFace,	///< CAX Face
        caxTransform* pWireMatrix,	///< wire matrix
        caxBODY* pBody ///< CAX Body
    );

    /// Set which acis version loft command to use
    int caxModeling_SetLoftApiVersion(int	majorVersion,	///< major version
        int	minorVersion	///< minor version
    );

    /// Splits the given cells using given Face
    int caxModeling_SplitCells(
        const	caxFACE* splittingFace,///<	Face used to split cell
        caxENTITY_LIST* pCells,	///<	cells on solid to be split
        caxTransform* pToolMatx,	///<	shell tool's transform
        caxTransform* pSplitMatx,	///< transform of the given body
        bool locate_trimming_cells);

    /// Sweeps a given body along a wire 
    int caxModeling_SweepModel(
        caxCOEDGE* pStartCoedge,		///< coedge at start of SweepPath
        const	caxPoint* pHandle,	///< handle of body to sweep
        caxVector* pLocalXaxis,	///< local X axis used to position body
        caxTransform* pBodyTransform,	///< transform to apply to body
        caxTransform* pPathTransform,	///< transform to apply to SweepPath
        caxBODY* pSweepBody,		///< body to sweep
        const	caxFACE* pSFace		///< sweep options - to face
    );

    /// Sweeps a given body along a wire and this API is used for new features
    int caxModeling_SweepModel1(
        caxCOEDGE* pStartCoedge,	///< coedge at start of SweepPath
        caxBODY* pSweepBody,		///< body to sweep
        const caxSweepOptions& swp_options
    );

    /// creates  a body with covered planar faces for a given wired bodies
    int caxModeling_PlanarWireSheetBody(caxBODY* pWiredBody,	///< CAX Body
        caxBODY* pOutBody	///< CAX body
    );

    /// Fills the lists with  corresponding topological entities in body.
    int caxModeling_FillAcisPointers(caxBODY* pBody,
        caxENTITY_LIST* cell_list, ///< output cell list
        caxENTITY_LIST* face_list, ///< output face list
        caxENTITY_LIST* coedge_list, ///< output coedge list
        caxENTITY_LIST* vertex_list); ///< output vertex list

//Get integer attribute
    int caxModeling_GetIntegerAttribute(caxENTITY* ent,
        const char* attribute_name,
        int* proeid);


    /// Get faces
    int caxModeling_GetFaces(caxBODY* pBody,	///< CAX Body
        caxENTITY_LIST* pFaceList	///< CAX Face List
    );


    //Get all the edges
    int caxModeling_GetEdges(caxBODY* pBody,	///< CAX Body
        caxENTITY_LIST* pEdgeList	///< CAX Edge List
    );

    //Get all the vertcies
    int caxModeling_GetVertices(caxBODY* pBody,	///< CAX Body
        caxENTITY_LIST* pVertexList	///< CAX Edge List
    );

    //Clear Transient cache for Traversal
    int caxModeling_ClearTransientData(caxBODY* caxBdy);

    //Compute Transient cache for Traversal
    int caxModeling_ComputeTransientData(caxBODY* caxBdy);

    /// Attaches cell data to the body. 
    int caxModeling_AttachCells(caxBODY* pBody);

    ///validate cell data
    int caxModeling_ValidateCells(caxBODY* pBody);

    int caxModeling_PushFeatureIds(caxBODY* pBody, int id);

    /// Applies the given transforms to the geometry of body
    int caxModeling_PositionBody(caxBODY* pBody,
        caxTransform* pM1, caxTransform* pM2);


    /// Gets the common coedge of given vertices
    int caxModeling_CommonCoedge(const caxVERTEX* pFromV,
        const caxVERTEX* pToV,
        caxCOEDGE* pCoedge);

    /// Adds Persistent ids to the body
    int caxModeling_AddPersIds(caxBODY* pBody, ///< CAX Body
        int operation,
        bool loseSketchEntIdAttr = false);

    /// Computes Loft default tangent
    int caxModeling_ComputeLoftDefaultTangent(caxENTITY_LIST* pStartList,
        caxENTITY_LIST* pEndList,
        caxTangentCondition startcon,
        double* pStart_angle,
        double* pStart_mag,
        caxTangentCondition endcon,
        double* pEnd_angle,
        double* pEnd_mag);

    /// Checks for the validity of given Loft Path
    int  caxModeling_CheckValidLoftPath(int numSections,
        caxENTITY_LIST* pSections,
        caxENTITY_LIST* pPath, int* check);

    /// Combines the list of bodies into a single body
    int caxModeling_MergeBodies(caxBODY* pBody, ///< output body
        caxENTITY_LIST* pBodylist, ///< list of bodies
        caxTransform* pTrans,
        int size_trans,
        int regular,
        caxIntArray* nonMergedBodies);

    /// Substracts the list of given bodies from base input body and
    /// returns final body
    int caxModeling_SubtractBodies(
        caxBODY* pBody, ///< final body
        caxBODY* pBaseBody, ///< base input body
        caxTransform* pTransBase,
        caxENTITY_LIST* pBodylist, ///< list of bodies to be subtracted
        caxTransform* pTransArray,
        int size_trans,
        caxIntArray* nonSubtractedBodies,
        bool keepIntersections);

    /// Lofts sections to create a body 
    int caxModeling_NewLoft(int numSections,
        caxENTITY_LIST* pCsections,
        caxBODY* pBody,
        int cIsSolid,
        caxTangentCondition startcon,
        double start_angle,
        double start_mag,
        caxTangentCondition endcon,
        double end_angle,
        double end_mag,
        int preview);

    /// Lofts sections to create a body using given path entities
    int caxModeling_NewLoftUsingEntities(int numSections,
        caxENTITY_LIST* pCsections,
        caxBODY* pBody,
        int cIsSolid,
        int numPaths,
        caxENTITY_LIST* pPaths,
        int virtualGuides,
        int preview);

    /// Removes the cell data from the body 
    int caxModeling_RemoveCells(caxBODY* pBody);

    /// Sets the given body as shell
    int caxModeling_SetBodyAsShell(caxBODY* pBody);

    /// Performs scaling on given body
    int caxModeling_Scale(caxBODY* pBody, double scale);

    /// Checks the Integrity of the given entity
    int caxModeling_Integrity(caxBODY* pEnt, int fullflag, int* pReturnflag);

    /// Mirrors the body using given point and vector
    int caxModeling_Mirror(caxBODY* pBody, caxPoint* pPoint, caxVector* pNormal);

    /// split edges by a cutting plane
    int caxModeling_SplitEdgeByShell(const caxBODY* cutting_shell,
        const caxTransform* shell_transform,
        caxBODY* coedgeBody,
        caxENTITY_LIST* target_coedges,
        const caxTransform* coedge_transform);

    /// Removes the Small Edges from the parent body
    int caxModeling_RemoveSmallEdges(
        caxENTITY_LIST* pCoedgeList,	///< CAX Entity List
        bool toleranceChecks,
        int& notRemoved, double& returnedTol);

    /// Create an Interpolated Edge from a set of connected Edges
    int caxModeling_MergeEdges(caxENTITY_LIST* pCoedgeList,	///< CAX Entity List
        bool extendSelection = true);

    /// Removes small faces from the body
    int caxModeling_RemoveSmallFaces(caxENTITY_LIST* pFaceList,
        bool toleranceChecks,
        int& notRemoved, double& returnedTol);

    int caxModeling_RemoveSlivers(caxENTITY_LIST* pFaceList, bool toleranceChecks, double& returnedTol);

    ///
    // Combines the list of bodies into a single body.
    //
    // pBodyList    - in  - List of bodies to be merged.
    // pXForms      - in  - Array of transforms. One to one with body list.
    // qRegular     - in  - Flag to perform regularized boolean.
    // pNonMerged   - out - Array of non merged body indices.
    // pResultBody  - out - Resultant body.
    //
    int caxModeling_NewMergeBodies(caxENTITY_LIST* pBodyList,
        caxTransform* pXForms,
        bool              qRegular,
        caxBODY* pResultBody,
        caxIntArray* nonMerged);

    ///
    // Subtracts the list of given bodies from base input body.
    //
    // pBaseBody        - in  - Base body to be subtracted.
    // pBaseXForm       - in  - Transform associated with the base body.
    // pBodyList        - in  - List of bodies to be subtracted.
    // pXForms          - in  - Array of transforms. One to one with body list.
    // qCleanBoundaries - in  - Flag to clean boundaries.
    // pNonSubtracted   - out - Array of non merged body indices.
    // pResultBody      - out - Resultant body.
    //
    int caxModeling_NewSubtractBodies(caxBODY* pBaseBody,
        caxTransform* pBaseXForm,
        caxENTITY_LIST* pBodylist,
        caxTransform* pTransArray,
        bool              qCleanBoundaries,
        caxBODY* pResultBody,
        caxIntArray* nonSubtracted);

    ///
    // Deletes all the HKS attributes except the given aci_BoolMark's
    // type 2 mark.
    //
    // pCaxBody     - in - Pointer to the body.
    // iExceptType  - in - Bool mark type 2 attribute to be skipped.
    //
    int caxModeling_DeleteHKSAttrsExceptBoolMarkType(caxBODY* pCaxBody,
        int        iExceptType);

    ///
    // Creates boolean marks with persistent id and the given type.
    //
    // pCaxBody - in - Pointer to the body.
    // iType    - in - Bool mark type.
    //
    // This method will attach aci_BoolMark( persId, featureId, iType ) to
    // the faces, edges and vertices.
    //
    int caxModeling_CreateBoolMarksWithPersId(caxBODY* pCaxBody,
        int        iType);

    ///
    // Deletes all the bool marks on faces, edges and vertices.
    //
    // pCaxBody - in - Pointer to the body.
    //
    int caxModeling_DeleteBoolMarks(caxBODY* pCaxBody);

    int caxModeling_MergeCellsToBody(caxENTITY_LIST* cells, caxBODY* pCaxBody);

    ///
    // Extend faces 
    int caxModeling_ExtendFaces(caxENTITY_LIST* pCoedges, caxENTITY_LIST* pFaces,
        caxENTITY_LIST* pUptoFaces, double distance,
        bool& extendUptoFacesFailed,
        caxBODY* activeBody, caxBODY* referenceBody);

    //
    // Offsets all faces by distance
    int caxModeling_OffsetFaces(caxENTITY_LIST* pFaceList, double distance,
        bool trimToRef, caxBODY* activeBody, caxBODY* referenceBody,
        caxENTITY_LIST& retOffsetFaces,
        bool& extendInTrimFailed, bool& trimInOffsetFailed);

    ///
    // Blemd faces 
    int caxModeling_BlendFaces(caxENTITY_LIST* pCoedges1, caxENTITY_LIST* pCoedges2,
        int btype, caxENTITY_LIST* pPathEdges,
        bool isPreview, caxBODY* caxLoftBody);

    int caxModeling_DeleteIsolatedVerticesFromBody(caxBODY* iCaxBody);

} // end of extern C 

#endif // #ifdef caxModeling_h