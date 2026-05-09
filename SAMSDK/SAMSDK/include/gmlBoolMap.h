/* -*- mode: c++ -*- */
#ifndef gmlBoolMap_h
#define gmlBoolMap_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <gmlBody.h>
#include <ftrPersId.h>
#include <cowCountedHld.h>
#include <cowList.h>
#include <caxStruct.h>

//
// Forward declarations
//
class gmlBooleanOp;
class gmlEntityList;

//
// Class for handling map between old and new geometric entities after boolean.
//
class gmlBoolMap
{
public:
    ///
    // Constructs gmlBoolMap object.
    //
    // newBodyInst - in - Reference to the new body created by the boolean.
    // oldBodyInst - in - Reference to the old body which participated in the
    //                    boolean.
    //
    gmlBoolMap( const gmlBodyInstance & newBodyInst,
                 const gmlBodyInstance & oldBodyInst );

    ///
    // Destructs gmlBoolMap object.
    //
    virtual ~gmlBoolMap();

    ///
    // Gets the old body.
    //
    const gmlBodyInstance & GetOldBody() const
    {
        return m_oldBody;

    } // GetOldBody

    ///
    // Gets the new body.
    //
    const gmlBodyInstance & GetNewBody() const
    {
        return m_newBody;

    } // GetNewBody

    ///
    // Gets cell map.
    //
    // NOTE: This call will create the map if it is not already created. It
    //       will use the boolean marks associated with the cells to create
    //       the map.
    //
    const ftrPersIdMap & GetCellMap();

    ///
    // Gets face map.
    //
    // NOTE: This call will create the map if it is not already created. It
    //       will use the boolean marks associated with the faces to create
    //       the map.
    //
    const ftrPersIdMap & GetFaceMap();

    ///
    // Gets edge map.
    //
    // NOTE: This call will create the map if it is not already created. It
    //       will use the boolean marks associated with the edges to create
    //       the map.
    //
    const ftrPersIdMap & GetEdgeMap();

    ///
    // Gets vertex map.
    //
    // NOTE: This call will create the map if it is not already created. It
    //       will use the boolean marks associated with the vertices to create
    //       the map.
    //
    const ftrPersIdMap & GetVertexMap();

    ///
    // Populates face, edge (coedge) and vertex persistent id maps.
    //
    void PopulateMaps();

    ///
    // Adds to cell persistent id map.
    //
    // ftrPersId - in - Persistent id of the original cell.
    // vPersId   - in - Array of persistent ids of the new cells.
    //
    void InsertToCellMap( ftrPersId      & ftrPersId,
                          ftrPersIdArray & vPersId )
    {
        m_Map_CellPersId.Insert( ftrPersId, vPersId );

    } // InsertToCellMap

    ///
    // Adds to face persistent id map.
    //
    // ftrPersId - in - Persistent id of the original face.
    // vPersId   - in - Array of persistent ids of the new faces.
    //
    void InsertToFaceMap( ftrPersId      & ftrPersId,
                          ftrPersIdArray & vPersId )
    {
        m_Map_FacePersId.Insert( ftrPersId, vPersId );

    } // InsertToFaceMap

    ///
    // Adds to edge persistent id map.
    //
    // ftrPersId - in - Persistent id of the original edge.
    // vPersId   - in - Array of persistent ids of the new edges.
    //
    void InsertToEdgeMap( ftrPersId      & ftrPersId,
                          ftrPersIdArray & vPersId )
    {
        m_Map_EdgePersId.Insert( ftrPersId, vPersId );

    } // InserToEdgeMap

    ///
    // Adds to vertex persistent id map.
    //
    // ftrPersId - in - Persistent id of the original vertex.
    // vPersId   - in - Array of persistent ids of the new vertices.
    //
    void InsertToVertexMap( ftrPersId      & ftrPersId,
                            ftrPersIdArray & vPersId )
    {
        m_Map_VertexPersId.Insert( ftrPersId, vPersId );

    } // InserToVertexMap

    ///
    // Sets the populated flag.
    //
    // qPopulated - in - True if the map was populated by the application.
    //
    void SetPopulated( bool qPopulated )
    {
        m_qPopulated = qPopulated;

    } // SetPopulated

    ///
    // Converts cax persistent id to ftr persistent id.
    //
    // caxPersId - in - Reference to the cax persistent id.
    //
    ftrPersId CaxToFtr( const caxPersId & caxPersId ) const
    {
         return ftrPersId(caxPersId.pers_id, caxPersId.feature_id, caxPersId.body_id);

    } // CaxToFtr

    ///
    // Converts ftr persistent id to cax persistent id.
    //
    // ftrPersId - in - Reference to the ftr persistent id.
    //
    caxPersId FtrToCax( const ftrPersId & ftrPersId ) const
    {
        caxPersId caxPersId = {ftrPersId._pers_id, ftrPersId._feature_id, ftrPersId._body_id};
        return caxPersId;

    } // FtrToCax

private:
    ///
    // Populates given persistent id map using the given entities.
    //
    // vEntity     - in - List of geometric entities.
    // zMap_PersId - in - Persistent id map to be populated.
    //
    void PopulateMap( gmlEntityList & vEntity,
                      ftrPersIdMap  & zMap_PersId );

private:
    ///
    // Map between old and new cells.
    //
    // Key:   ftrPersId      - Old persistent id.
    // Value: ftrPersIdArray - Array of new persistent ids. Old cell could
    //                          split into multiple cells.
    //
    ftrPersIdMap m_Map_CellPersId;

    ///
    // Map between old and new faces.
    //
    // Key:   ftrPersId      - Old persistent id.
    // Value: ftrPersIdArray - Array of new persistent ids. Old face could
    //                          split into multiple faces.
    //
    ftrPersIdMap m_Map_FacePersId;

    ///
    // Map between old and new edges.
    //
    // Key:   ftrPersId      - Old persistent id.
    // Value: ftrPersIdArray - Array of new persistent ids. Old edge could
    //                          split into multiple edges.
    //
    ftrPersIdMap m_Map_EdgePersId;

    ///
    // Map between old and new vertices.
    //
    // Key:   ftrPersId      - Old persistent id.
    // Value: ftrPersIdArray - Array of new persistent ids.
    //
    ftrPersIdMap m_Map_VertexPersId;

    //
    // Flag to indicate if the maps got populated or not.
    //
    bool m_qPopulated;

    ///
    // Holder to new body created by boolean.
    //
    gmlBodyInstance m_newBody;

    ///
    // Holder to old body which participated in the boolean operation.
    //
    gmlBodyInstance m_oldBody;

}; // Class gmlBoolMap

//
// Create counted holder for gmlBoolMap.
//
COWCOUNTEDHLD_DECL(gmlBoolMap, gmlBoolMapHld);

//
// Create 1D Array list of gmlBoolMap holder.
//
COWLIST_DECL(gmlBoolMapHld, gmlBoolMapHldList);

#endif // #ifndef gmlBoolMap_h
