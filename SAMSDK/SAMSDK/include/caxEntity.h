/* -*- mode: c++ -*- */
#ifndef caxEntity_h
#define caxEntity_h

// Begin local includes
#include <caxEnum.h>
#include <caxStruct.h>

// End local includes

extern "C" {

    /// Get the Area of Given Entity
    int caxEntity_GetArea(caxENTITY* pEntity,	///< CAX Entity
        double* area,		///< Area of the Entity
        double			accuracy	///< accuracy
    );

    /// Get body that owns given GC
    int caxEntity_GetOwningBody(caxENTITY* pEntity,	///< CAX Entity
        caxBODY* pBody		///< CAX Body
    );

    /// Get the ids of the set marks on a particular entity
    int caxEntity_GetSetIds(caxENTITY* pEntity,	///< CAX Entity 
        caxIntArray* intArray	///< CAX Integer Array
    );
    ///Return the vertices associated with each face
    int caxEntity_GetVertices(caxENTITY* pEnt,
        caxENTITY_LIST* vertexList);


    ///Return the edges associated with the given entity
    int caxEntity_GetEdges(caxENTITY* pEnt,
        caxENTITY_LIST* edgeList);

    ///Return the faces associated with teh given entity
    int caxEntity_GetFaces(caxENTITY* pEnt,
        caxENTITY_LIST* faceList);

    //return faces assocaited with given entity list
    int caxEntity_GetFacesFromEntityList(caxENTITY_LIST* pEnts,
        caxENTITY_LIST* faceList);


    /// Checks the given entity. Outputs the problem entities, save the data in the given file
    int caxEntity_Check_Entity(caxENTITY* pEntity,///< CAX Entity
        caxENTITY_LIST* pChkList,///< list for problem entities
        char** pFileName ///< Given file name
    );


    /// Identifies the given entity, at the given level and returns the type accordingly 
    int caxEntity_Identity(caxENTITY* ent, ///< Input CAX entity 
        caxObjectLevel level,///< Input level
        caxObjectType* obj/// Type of entity
    );

    /// Uses ACIS entity list internally for copying purpose
    int caxEntitylist_Copy(caxENTITY_LIST* incaxlist, ///< Input List
        caxENTITY_LIST* outcaxlist ///< Output List
    );

    /// transforms a given entity 
    int caxEntity_Transform(caxENTITY* ent, caxTransform* m);

    /// finds the closest distance between two entities
    int caxEntity_FindClosestDistance(caxENTITY* ent1,
        caxENTITY* ent2,
        caxPoint& pnt1,
        caxPoint& pnt2,
        double& distance);

    int caxEntity_FindClosestPoint(caxENTITY* ent,
        const caxPoint* in,
        caxPoint* out);


    ///
    // Marks the given entity with boolean mark.
    //
    // pEnt  - in - Pointer to the entity.
    // iId1  - in - First id.
    // iId2  - in - Second id.
    // iType - in - Type of mark.
    //
    int caxEntity_CreateBoolMark(caxENTITY* pEnt,
        int          iId1,
        int          iId2,
        int          iId3);

    ///
    // Deletes the mark of given type on the given entity.
    //
    // pEnt  - in - Pointer to the entity.
    // iType - in - Type of mark.
    //
    int caxEntity_DeleteBoolMarks(caxENTITY* pEnt,
        int          iType);

    ///
    // Gets persistent id from the bool mark.
    //
    // pEnt    - in  - Pointer to the entity.
    // iType   - in  - Type of mark.
    // pPersId - out - Persitent id associated with the bool mark.
    //
    int caxEntity_GetPersIdFromBoolMark(caxENTITY* pEnt,
        int            iType,
        caxPersId* pPersId);

    ///
    // Set string attribute on the given entity.
    //
    // pEnt    - in - Pointer to the entity.
    // pcName  - in - Name of the string attribute.
    // pcValue - in - Value of the string attribute.
    //
    int caxEntity_SetStringAttribute(caxENTITY* pEnt,
        const char* pcName,
        const char* pcValue);

    ///
    // Gets the string attribute attached to the given entity.
    //
    // pEnt    - in  - Pointer to the entity.
    // pcName  - in  - Name of the string attribute.
    // pcValue - out - Value of the string attribute. NULL if not found.
    //
    int caxEntity_GetStringAttribute(caxENTITY* pEnt,
        const char* pcName,
        const char** pcValue);

    ///
    // Gets the string attribute attached to the given entity.
    //
    // pEnt    - in  - Pointer to the entity.
    // pcName  - in  - Name of the string attribute.
    // values  - out - String attribute values - if more than one
    //
    // NOTE: It is callers responsibility to pass enough buffer to hold
    //       the value.
    //
    int caxEntity_GetStringAttributes(caxENTITY* pEnt,
        const char* pcName,
        caxVoidArray* values);
    ///
    // Deletes the string attribute attached to the given entity.
    //
    // pEnt    - in  - Pointer to the entity.
    // pcName  - in  - Name of the string attribute.
    //
    int caxEntity_DeleteStringAttribute(caxENTITY* pEnt,
        const char* pcName);

    ///
    // Gets the named attribute attached to the given entity with given prefix.
    //
    // pEnt     - in  - Pointer to the entity.
    // pcPrefix - in  - Prefix used for the named attribute. NULL if there
    //                  is no prefix.
    //
    // NOTE: This routine will return the first named attribute it encounters.
    //
    int caxEntity_GetNamedAttribute(caxENTITY* pEnt,
        const char* pcPrefix,
        const char** pcValue);
    ///
    // Set persistent id as string attribute on the given entities.
    //
    // pvEntity          - in - Pointer to the list of entities.
    // pcAttrName        - in - Name of the attribute.
    // pcParentAttrName  - in - Name of the parent attribute.
    // iBodyId           - in - Body id to be used for attribute creation.
    //
    // NOTE: This method will delete any existing string attribute with the
    //       given attribute names attached to the entity. This method is
    //       mainly intended for assembly boolean feature. The parent attribute
    //       will be set only if the parent persistent id is different from the
    //       entity persistent id.
    //
    int caxEntity_SetPersIdAsStringAttribute(
        caxENTITY_LIST* pvEntity,
        const char* pcAttrName,
        const char* pcParentAttrName,
        int               iBodyId);

    // wrapper for api_tolerize_entity
    int caxEntity_Tolerize(caxENTITY*);
} // end of extern C 

#endif //  #ifdef caxEntity_h