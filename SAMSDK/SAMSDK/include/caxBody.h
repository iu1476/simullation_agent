/* -*- mode: c++ -*- */
#ifndef caxBody_h 
#define caxBody_h

// Begin local includes
#include <caxEnum.h>
#include <caxStruct.h>

// End local includes

extern "C" {

	/// Verifying whether cells are valid or not
	int caxBody_AreCellsValid(caxBODY* pBody,///< CAX Entity
		int* pBool	   ///< bool value returned
	);

	/// To carry out a sanity check for the parent body of the given entity
	int caxBody_CheckBody(const caxBODY* pEntity,	///< 
		int abort_if_problem,	///< option to abort if any problem	
		int check_level,	///< 20, 30,.. 0 is default
		int* result
	);

	/**
	*  Carries out a sanity check for the parent body of the given entity and
	*	 returns problem entity list
	*/
	int caxBody_CheckBodyGetList(const caxBODY* pEntity,	///< CAX Entity
		caxENTITY_LIST* pProblemEntites,	///< Problem Entities
		int		abort_if_problem,	///< option to abort if any problem	
		int		check_level,	///< 20, 30, ...0 is default
		int		ifVirtualModel,	///< if virtual model
		int* result
	);

	///Checks if the body has overlapping vertsor ovrelapping tolerant verts
	int caxBody_CheckOverlappingVertices(const caxBODY* pEnt,
		int* result);

	/// Check if the faces in the body intersect each other or self-intersect, 
	int	caxBody_CheckFaceFaceIntersections(
		caxBODY* pBody,	///< Body to be checked
		int* pIfIntersect	///< bool value returned
	);

	/// Gets count of entities (i.e., of faces, coedges,cells, vertices) from given body
	int caxBody_CountEntities(caxBODY* pBody,	///< CAX Body
		int* pVertexCount,	///< Vertex count
		int* pCoedgeCount,	///< Coedge count
		int* pFaceCount,		///< Face count
		int* pCellCount		///< Cell count
	);
	/// Gets count of lumps in a given body
	int caxBody_CountLumps(const caxBODY* pBody,	///< CAX Body
		int* lump_count		///< LUMP count
	);

	/// Deletes BackPointer Attributes of a given BODY
	int caxBody_DeleteBackPointerAttr(caxBODY* pBody	///<	CAX Body
	);

	/// Deletes Mesh Attributes of a given BODY
	int caxBody_DeleteMeshAttr(caxBODY* pBody	///<	CAX Body
	);

	/// Deletes Imported Attributes of a given BODY
	int caxBody_DeleteImportedAttr(caxENTITY_LIST* pEntityList	///<	CAX Body
	);

	/// Deletes eye-refinement attributes on a given BODY
	int caxBody_DeleteRefinementAttr(caxBODY* pBody	///<	CAX Body
	);

	/// Returns the discretized representation of all edges in the given BODY
	int	caxBody_DiscretizeEdges(const caxBODY* pBody,	///< CAX Body
		int* pNumEdges,	///< no. of Edges returned
		int* pNumPoints,	///< no. of Points returned
		caxENTITY_LIST* pCoedgeArray,	///< CoedgeArray
		caxIntArray* pNumPointsInEachEdge,///< no, of Points in each edge
		caxDoubleArray* pPointCoordsArray///< Points Array
	);

	/// Gets cell count in a given lump of a body
	int caxBody_GetCellCountInLump(const caxBODY* pBody, ///< CAX Body
		const int lump_id, ///< given LUMP id
		int* cell_count	///< returned cell count
	);

	/// Gets cell list from a given body
	int caxBody_GetCellList(const caxBODY* pBody,	///< CAX Body
		caxENTITY_LIST* pCellList	///< CAX CellList
	);

	/// Get Coedges on solid faces of a given body
	int caxBody_GetCoedgesOnSolids(const	caxBODY* pBody,	///< CAX Body
		caxENTITY_LIST* pSolidCoedgeList	///< CAX Coedge List
	);

	int caxBody_GetFaceFaceIntersectionWireBody(caxFACE* ipToolFace, ///tool face to intersect 
		caxFACE* ipBlankFace, ///blank face to intersect
		caxBODY* opWireBody); ///intersected wire body                                    

/// Gets the dimension type of a given body
	int caxBody_GetDimensionType(const caxBODY* pBody,	///< CAX Body
		int* pDimensionType	///< dimension type
	);

	/// Get Edge List from a given body
	int caxBody_GetEdgeList(const caxBODY* pBody,	///< CAX Body
		caxENTITY_LIST* pEdgeList	///< CAX Edge List
	);

	/// Get Edges on Shell faces of a given body
	int caxBody_GetEdgesOnShells(const caxBODY* pBody,	///< CAX Body
		caxENTITY_LIST* pShellEdgeList	///< CAX Shell Edge List
	);
	/// Get first cell in a given lump of a body
	int caxBody_GetFirstCellInLump(const caxBODY* pBody, ///< CAX Body
		const int lump_id, ///< given LUMP id
		caxCELL* pCell ///< returned CAX cell
	);

	/// Get Free EdgeList from a given body
	int caxBody_GetFreeEdgeList(const caxBODY* pBody,	///< CAX Body
		caxENTITY_LIST* pFreeEdgeList	///< CAX Free Edge List
	);

	/// Get max value of tolerant for all Tedges and Tvertices
	int	caxBody_GetMaxGapValue(const caxBODY* pBody,	///< CAX Body
		double* pMaxGapValue	///< Max. Gap value
	);

	/// Get shell face list from a given body
	int caxBody_GetShellFaces(const caxBODY* pBody,	///< CAX Body
		caxENTITY_LIST* pShellFaceList	///< CAX Shell Face List
	);

	/// Get Short edges from given coedge list
	int caxBody_GetShortEdgeEntityList(
		const caxENTITY_LIST* pCaxCoedList, ///< CoedgeList
		double minLength,  ///< minimum length
		caxENTITY_LIST* pCaxShortCoedList ///< Short Coedge List
	);

	/// Get solid face list from a given body
	int caxBody_GetSolidFaces(const caxBODY* pBody,	///< CAX Body
		caxENTITY_LIST* pSolidFaceList	///< CAX Solid Face List
	);

	/// Gets all tolerant entities in a given body 
	int caxBody_GetTolerantEntityList(const caxBODY* pBody,	///< CAX Body
		caxENTITY_LIST* pTolEntityList	///< CAX Entity List
	);

	/// Gets all entities with tolerant values more than input tolerant value
	/// from given body 
	int caxBody_GetTolerantToValueEntityList(const caxBODY* pBody,	///< CAX Body
		double		minValue,		///< minimum value
		caxENTITY_LIST* pEntityList,	///< CAX Entity List
		int		isVirtualModel		///< if virtual model
	);

	/// Transforms given gsl matrix to corresponding geometric kernel transform
	int	caxBody_GetTransform(caxTransform* pGslMatrix,	///< CAX matrix
		caxTransform* pAcisMatrix	///< CAX matrix
	);

	/// Get wire coedge list from a given body
	int	caxBody_GetWireCoedges(const caxBODY* pBody,	///< CAX Body
		caxENTITY_LIST* pWireCoedgeList	///< CAX Wire Coedge List
	);

	int caxBody_GetConnectedWireCoedgesFromEndPt(const caxBODY* pBody, ///< CAX Body
		const caxPoint* ipPt, ///from point
		caxENTITY_LIST* opWireCoedgeList);
	///< CAX connected wire coedge list

/// Initializes given edges 
	int caxBody_InitEdgeParams(caxENTITY_LIST* pEntList ///< CAX EntityList
	);

	/// removes the scale associated with the body transform
	int	caxBody_RemoveBodyScaling(caxENTITY_LIST* pEList	///< CAX EntityList
	);

	/// sets face containment of a given body
	int	caxBody_SetContainment(caxBODY* pBody	///< CAX Body
	);

	/// Applies the given transformation matrix to the given body.
	int caxBody_Transform(caxBODY* pBody,	///< CAX Body
		caxTransform* transMatrix	///< Transform matrix
	);

	/// return the body type  
	int caxBody_GetBodyType(const caxBODY* body,
		caxGMType* pBodyType);

	/// Returns the type of the body referred to by the input identifier
	int caxBody_ValidateType(int	identifier,	/// identifier
		caxGMType* pBodyType	/// type of body
	);

	/// Gives one Co-edge of a given body
	int caxBody_AnyCoedge(const caxBODY* pBody, ///< CAX Body
		caxCOEDGE* pCoedge);


	/// Get copied body from input body after cleaning Back Pointer Attributes 
	//  and cells as requested.
	int caxBody_CopyBodyAndClean(caxBODY* pBody,
		int make_copy,
		int remove_cells,
		int remove_bpas,
		int remove_mesh_attrib,
		caxBODY* pRetBody);

	/// Deletes HKS TYPE attribs in a given body
	int caxBody_DeleteHKSAttrs(caxBODY* pBody, int aType);

	/// Deletes GSSL TYPE attribs in a given body
	int caxBody_DeleteGSSLAttrs(caxBODY* pBody);

	/// Finds whether the input body is planar or not  
	int caxBody_IsPlanar(caxBODY* pBody, double tol, int* check);


	/// Gets the mass properties of a given body
	int caxBody_MassProps(const caxBODY* pBody, caxPoint* pCofg,
		caxTransform* pInertia,
		double* volume, double accuracy);

	/// Gets the input Body bounding box
	int caxBody_GetBodyBox(caxBODY* pBody,
		int  originally_good_body,
		caxBodyPrecision tolerant,
		caxBBox* box
	);

	/// Gives one Face of a given body
	int caxBody_AnyFace(const caxBODY* pBody, caxFACE* pFace);

	/// Traverses through given body and gets face list, codege list, vertex list 
	/// from input body.
	int caxBody_Traverse(const caxBODY* pBody,
		caxENTITY_LIST* pIn_face_list,
		caxENTITY_LIST* pIn_coedge_list,
		caxENTITY_LIST* pVertex_list);

	/// Get the vertices in a body
	int caxBody_GetVertices(const caxBODY* pBody,
		caxENTITY_LIST* pVertex_list);

	/// Overwrites ModOp Ids of a input body
	int caxBody_OverwriteModOpIds(caxBODY* pBody, unsigned int operation);

	/// Finds the valid closed loop from given cax entity list
	int caxBody_FindValidLoop(caxENTITY_LIST* pCinputEdges, caxENTITY_LIST* pEdges,
		int* check_edge);

	/// Finds the number of loops associated with input edges
	int caxBody_FindNumLoops(caxENTITY_LIST* pCinputEdges,
		int* numLoops);

	/// Finds whether cIn_edgs contains cLoop_edges or not
	int caxBody_EntityListLookup(caxENTITY_LIST* pInEdges, caxENTITY_LIST* pLoopEdges);

	/// Finds the number of vertices in a given body
	int caxBody_GetNumberOfVertices(const caxBODY* pBody, int* numvert);

	/// Finds the number of cells in a given body
	int caxBody_GetNumberOfCells(const caxBODY* pBody, int* numCells);

	// Separates the given body into a list of bodies each representing a 
	/// single lump or wire 
	int caxBody_SeparateBody(caxBODY* pBody, //< Input CAX Body
		int* numBodies,
		caxENTITY_LIST* caxBodiesList
	);

	/// Creates an empty CAX body. 
	int  caxBody_CreateBody(caxBODY* pBody);

	/// Copies the input body into output body
	int caxBody_Copy(const caxBODY* pBody, int cremove_cells,
		int cremove_bpas,
		int cremove_mesh_attrib, caxBODY* pRetBody);

	/// Substitutes the given transform for the existing transform of the body. 
	int caxBody_Change_Transform(caxBODY* pBody);

	/// Combines two given bodies into one body that contains all the 
	/// lumps and wires from the original bodies.
	int caxBody_Combine(caxBODY* pTool, caxBODY* pBlank);

	/// Creates cuboid of given width, depth and height
	int caxBody_Make_Cuboid(double x_len, double y_len, double z_len, caxBODY* pBody);
	/// Applies flip normal
	int caxBody_Reverse(caxBODY* pBody    ///CAX Body
	);
	/// Repairs invalid edges
	int caxBody_ResetPcurves(caxBODY* pBody,    ///CAX Body
		int& invalidBefore, int& invalidAfter);
	/// Get entities that have a certain color attrib
	int caxGetColorAttrib(caxENTITY* ent, double rgb[3]);

	/// Set color attrib on entities
	void caxSetColorAttrib(caxENTITY_LIST* entList,
		double rgb[3]); ///< removes attrib if NULL

/// Creates an elliptical cone or cylinder of given height and radii. 
	int caxBody_Make_Frustum(double height, double r_x, double r_y,
		double r_x_top, caxBODY* pBody);

	/// Removes (discards) the transformation of a body. 
	int caxBody_Remove_Transform(caxBODY* pBody);


	///
	// Retrieve color of the body as a string. Returned string will be
	// in the format "#E5FF00". If there is no color, it will return an
	// empty string.
	int caxBody_GetColor(const caxBODY* pBody, char aColor[8]);

	///Find if the given bodies/entities touch each other
	int caxBody_EntityEntityTouch(caxENTITY* ent1,
		caxENTITY* ent2,
		int* res);

	int caxBody_EntityEntityDistance(const caxENTITY* ent1,
		const caxENTITY* ent2,
		caxPoint* pnt1,
		caxPoint* pnt2,
		double* res);

	int caxBody_AttachIndexedFacets(caxBODY* body);
	int caxBody_DeleteFacets(caxBODY* body);

	///
	// Gets the scale factor associated with the given body.
	// 
	// pBody   - in  - Pointer to the body.
	// pdScale - out - Scale factor associated with the body.
	//
	int caxBody_GetScaleFactor(const caxBODY* pBody,
		double* pdScale);

	int caxBody_RemoveAttachments(caxBODY* pBody);

	int caxBody_GetBodyIdFromAttrib(caxBODY* pBody, int* bodyId);
	int caxBody_SetBodyId(caxBODY* pBody, int bodyId);
	int caxBody_SetSketchEntIdOnFaces(caxBODY* caxBdyTool);

} // end of extern C 

#endif // #ifdef caxBody_h
