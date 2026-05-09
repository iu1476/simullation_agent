/* -*- mode: c++ -*- */
#ifndef gmlPersIdMapper_h
#define gmlPersIdMapper_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <caxStruct.h>
#include <omiIntTablePtr.h>
#include <omuVarrayPtr.h>
#include <cow2DArrayFloat.h>
#include <cowMapString2String.h>
#include <gmlBasePersIdMapper.h>

//
// Forward Declarations
//

//
// Class for transferring the persistent id from the original body to the
// new body based on the attribute attached to the topology.
//
class gmlPersIdMapper : public gmlBasePersIdMapper
{
public:
    ///
    // Constructs gmlPersIdMapper object.
    //
    // origBody   - in - Original body.
    // newBody    - in - New body.
    // scAttrName - in - Name of the attribute to be used.
    //
    gmlPersIdMapper( caxBODY         & origBody,
                      caxBODY         & newBody,
                      const QString & scAttrName );

    ///
    // Destructs gmlPersIdMapper object.
    //
    virtual ~gmlPersIdMapper();

protected:
    ///
    // Maps persistent ids from the base cells to the new cells using the
    // attribute associated with the cells.
    //
    virtual void MapCells();

    ///
    // Maps persistent ids from the base faces to the new faces using the
    // attribute associated with the faces.
    //
    virtual void MapFaces();

    ///
    // Maps persistent ids from the base edges to the new edges using the
    // attribute associated with the edges.
    //
    virtual void MapCoedges();

    ///
    // Maps persistent ids from the base vertices to the new vertices.
    //
    virtual void MapVertices();

    ///
    // Maps persistent ids from the base vertices to the new vertices.
    //
    // vBaseVtx - in - Array of pointers to the base vertices.
    // vNewVtx  - in - Array of pointers to the new vertices.
    //
    void MapVerticesUsingEdges( gmlEntityList & vBaseVtx,
                                gmlEntityList & vNewVtx );

    ///
    // Maps persistent ids from the base faces to the new faces.
    //
    // vBaseFace - in - Array of pointers to the base faces.
    // vNewFace  - in - Array of pointers to the new faces.
    //
    void MapFacesInternal( gmlEntityList & vBaseFace,
                           gmlEntityList & vNewFace );

    ///
    // Maps persistent ids from the base edges to the new edges.
    //
    // vBaseEdge - in - Array of pointers to the base edges.
    // vNewEdge  - in - Array of pointers to the new edges.
    //
    void MapEdgesInternal( gmlEntityList & vBaseEdge,
                           gmlEntityList & vNewEdge );

    ///
    // Maps the coedges associated with the given edges.
    //
    // zBaseEdge  - in - Base edge.
    // zNewEdge   - in - New edge.
    // qMapPersId - in - Flag to indicate if the persistent id can be mapped
    //                   to the new coedge.
    //
    // NOTE: 
    // 1. This method pops the entity from the omuVarrayPtr.
    // 2. The mapped edges will be removed from the unmatch table.
    //
    int MapCoedgesFromEdge( caxEDGE & zBaseEdge,
                            caxEDGE & zNewEdge,
                            bool       qMapPersId );

    ///
    // Maps any unmapped edges using the bounding surfaces.
    //
    // mapOfBaseEdge  - in - Map of base edges.
    // mapOfNewEdge   - in - Map of new edges.
    //
    // NOTE:
    // This method loops through the map of unmatched base edges and tries to
    // map base edge to a new edges if the score is greater than the specified
    // threshold value.
    //
    void MapUnmappedEdges( MapOfVarrayPtr & mapOfBaseEdge,
                           MapOfVarrayPtr & mapOfNewEdge );

    ///
    // Populates the given list with the entries from the table.
    //
    // tblOfEnt - in  - Table containing entries. 
    // vEnt     - out - List to be populated.
    //
    void PopulateList( const omiIntTablePtr & tblOfEnt,
                       gmlEntityList        & vEnt ) const;

    ///
    // Does one to one mapping of persistent ids. Returns number of
    // entities mapped.
    //
    // tblOfBaseEnt- in - Table of base entities.
    // tblOfNewEnt - in - Table of new entities.
    //
    // NOTE:
    // 1. The matched entities will be removed from the map.
    //
    int OneToOneMappingWithID( omiIntTablePtr & tblOfBaseEnt,
                               omiIntTablePtr & tblOfNewEnt );

private:
    ///
    // Deletes the omuVarrayPtr objects in the table.
    //
    void Delete( omiIntTablePtr & zTable_Ent );

    ///
    // Does many to many mapping of persistent ids.
    //
    // vBaseCell - in - Array of pointers to the base cells.
    // vNewCell  - in - Array of pointers to the new cells.
    //
    void ManyToManyCellMapping( gmlEntityList & vBaseCell,
                                gmlEntityList & vNewCell );

    ///
    // Does many to many mapping of persistent ids.
    //
    // mapOfBaseFace - in - Map of base faces.
    // mapOfNewFace  - in - Map of new faces.
    //
    void ManyToManyFaceMapping( MapOfVarrayPtr & mapOfBaseEdge,
                                MapOfVarrayPtr & mapOfNewEdge );
    ///
    // Does many to many mapping of persistent ids.
    //
    // apVoidBase - in - Array of pointers to the base faces.
    // apVoidNew  - in - Array of pointers to the new faces.
    //
    // NOTE:
    // 1. This method clears the input array at the end.
    //
    bool ManyToManyFaceMapping( omuVarrayPtr   & apVoidBase,
                                omuVarrayPtr   & apVoidNew );

    ///
    // Does one to one mapping of persistent ids.
    //
    // mapOfBaseEdge  - in - Map of base edges.
    // mapOfNewEdge   - in - Map of new edges.
    //
    void OneToOneEdgeMapping( MapOfVarrayPtr & mapOfBaseEdge,
                              MapOfVarrayPtr & mapOfNewEdge );

    ///
    // Does one to many mapping of persistent ids.
    //
    // mapOfBaseEdge  - in - Map of base edges.
    // mapOfNewEdge   - in - Map of new edges.
    //
    void OneToManyEdgeMapping( MapOfVarrayPtr & mapOfBaseEdge,
                               MapOfVarrayPtr & mapOfNewEdge );

    ///
    // Does many to many mapping of persistent ids.
    //
    // mapOfBaseEdge  - in - Map of base edges.
    // mapOfNewEdge   - in - Map of new edges.
    //
    void ManyToManyEdgeMapping( MapOfVarrayPtr & mapOfBaseEdge,
                                MapOfVarrayPtr & mapOfNewEdge );

    ///
    // Does many to many mapping of persistent ids.
    //
    // apVoidBase - in - Array of pointers to the base edges.
    // apVoidNew  - in - Array of pointers to the new edges.
    //
    // NOTE:
    // 1. This method clears the input array at the end.
    //
    bool ManyToManyEdgeMapping( omuVarrayPtr   & apVoidBase,
                                omuVarrayPtr   & apVoidNew );

    ///
    // Gets the cell score by matching given two cells with the bounding
    // cells.
    //
    // zBaseCell - in - Base cell.
    // zNewCell  - in - New cell.
    //
    float GetScore( caxCELL & zBaseCell,
                    caxCELL & zNewCell ) const;

    ///
    // Gets the face score by matching given two faces with the bounding
    // edges/faces.
    //
    // zBaseFace - in - Base face.
    // zNewFace  - in - New face.
    //
    float GetScore( caxFACE & zBaseFace,
                    caxFACE & zNewFace ) const;

    ///
    // Gets the edge score by matching given two edges with the bounding
    // edges/faces.
    //
    // zBaseEdge - in - Base edge.
    // zNewEdge  - in - New edge.
    //
    float GetScore( caxEDGE & zBaseEdge,
                    caxEDGE & zNewEdge ) const;

    ///
    // Gets the vertex score by matching given two vertices with the bounding
    // edges/faces.
    //
    // zBaseVtx - in - Base vertex.
    // zNewVtx  - in - New vertex.
    //
    float GetScore( caxVERTEX & zBaseVtx,
                    caxVERTEX & zNewVtx ) const;

    ///
    // Gets all the edges incident at the given vertices.
    //
    // vertices - in  - List of vertices.
    // apVoid   - out - Array to be filled in with edges. 
    //
    void GetEdgesFromVertices( const gmlEntityList & vertices,
                               omuVarrayPtr        & apVoid ) const;

    ///
    // Finds number of matching faces from the given list.
    //
    // baseFaces - List of base faces.
    // newFaces  - List of new faces.
    //
    int HowManyFacesMatched( const gmlEntityList & baseFaces,
                             const gmlEntityList & newFaces ) const;

    ///
    // Finds number of matching edges from the given list.
    //
    // baseEdges - List of base edges.
    // newEdges  - List of new edges.
    //
    int HowManyEdgesMatched( const gmlEntityList & baseEdges,
                             const gmlEntityList & newEdges ) const;

    ///
    // Finds number of matching edges from the given array.
    //
    // apVoidBase - Array of base edges.
    // apVoidNew  - Array of new edges.
    //
    int HowManyEdgesMatched( const omuVarrayPtr & baseEdges,
                             const omuVarrayPtr & newEdges ) const;

    ///
    // Finds number of entries in the given with score greater than in
    // the threshold value.
    //
    // scoreTable - in  - Score table.
    // iRow       - in  - Row to be traversed in the table.
    // rThreshold - in  - Threshold value.
    // rHighes    - out - Highest score found in the given row.
    //
    int HowManyGreaterThanThreshold(
                                 const cow2DArrayFloat & scoreTable,
                                 const int                iRow,
                                 const float              rThreshold,
                                 float                  & rHighest ) const;

    ///
    // Update the row and column of the table with the given value.
    //
    // scoreTable - in - Score table.
    // iRow       - in - Row to be updated. If -1 the row will be skipped.
    // iCol       - in - Column to be updated. If -1 the col will be skipped.
    // rVal       - in - Value to be used to update the entries.
    //
    void UpdateRowColumn( cow2DArrayFloat & scoreTable,
                          int                iRow,
                          int                iCol,
                          float              rVal ) const;

    ///
    // Finds the highest score in the table greater than the given threshold.
    //
    // scoreTable - in  - Score table.
    // rThreshold - in  - Threshold value. 
    // iRow       - out - Index to the row.
    // iCol       - out - Index to the column.
    //
    float FindHighest( const cow2DArrayFloat & scoreTable,
                       float                    rThreshold,
                       int                    & iRow,
                       int                    & iCol );

    ///
    // Gets the attribute associated with the face of the given edge.
    //
    // zCoedge - in - Reference to the coedge.
    //
    QString GetAttributeOfFace( const caxCOEDGE & zCoege ) const;

    ///
    // Gets the attribute associated with the face.
    //
    // zEntity - in - Reference to the face entity.
    //
    QString GetFaceAttribute( const gmlEntity & zEntity ) const;

    ///
    // Gets the attribute associated with the edge of the given edge.
    //
    // zEntity - in - Reference to the edge entity.
    //
    QString GetEdgeAttribute( const gmlEntity & zEntity ) const;

    ///
    // Gets the attribute associated with the entity as an int.
    //
    // zEntity - in - Reference to the entity.
    //
    int GetAttributeAsInt( const gmlEntity & zEntity ) const;

    ///
    // Updates one to many coedge data.
    //
    void UpdateOneToManyCoedgeData();

protected:
    ///
    // Number of base edges to be mapped.
    //
    int m_nBaseEdgesToMap;

    ///
    // Number of new edges to be mapped.
    //
    int m_nNewEdgesToMap;

    ///
    // Number of base edges mapped.
    //
    int m_nBaseEdgesMapped;

    ///
    // Number of new edges mapped.
    //
    int m_nNewEdgesMapped;

    ///
    // Map of base faces.
    //
    // Key   - String          - Persistent name of the face.
    // Value - omuVArrayPtr * - Pointer to omuVarrayPtr;
    //
    MapOfVarrayPtr m_zMap_BaseFace;

    ///
    // Map of new faces.
    //
    // Key   - String          - Persistent name of the face.
    // Value - omuVArrayPtr * - Pointer to omuVarrayPtr;
    //
    MapOfVarrayPtr m_zMap_NewFace;

    ///
    // Map of base edges.
    //
    // Key   - String          - Persistent name of the edge.
    // Value - omuVArrayPtr * - Pointer to omuVarrayPtr;
    //
    MapOfVarrayPtr m_zMap_BaseEdge;

    ///
    // Map of new edges.
    //
    // Key   - String          - Persistent name of the edge.
    // Value - omuVArrayPtr * - Pointer to omuVarrayPtr;
    //
    MapOfVarrayPtr m_zMap_NewEdge;

    ///
    // Map of face alias names.
    //
    // Key   - QString - Original persistent name of the face.
    // Value - QString - Current persistent name of the face.
    //
    cowMapString2String m_zMap_FaceAlias;

    ///
    // Map of edge alias names.
    //
    // Key   - QString - Original persistent name of the edge.
    // Value - QString - Current persistent name of the edge.
    //
    cowMapString2String m_zMap_EdgeAlias;

private:
    ///
    // Map of one to many coedge associations.
    //
    // Key   - QString    - Base coedge's entity id.
    // Value - omuVarrayPtr - Varray pointer holder. 
    //
    MapOfVarrayPtr m_zMap_One2ManyCoedge;

}; // Class gmlPersIdMapper

#endif // gmlPersIdMapper_h
