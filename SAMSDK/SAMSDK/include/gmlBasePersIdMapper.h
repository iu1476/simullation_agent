/* -*- mode: c++ -*- */
#ifndef gmlBasePersIdMapper_h
#define gmlBasePersIdMapper_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Standart Includes
//


//
// Begin Local Includes
//
#include <caxStruct.h>
#include <omuVarrayPtr.h>
#include <cowMap.h>
#include <cowCountedHld.h>
#include <QString>
#include <gmlEntity.h>
#include <gmlBoolMap.h>
#include <gmlBody.h>
#include <gmlCompType.h>
/* todo
#include <aio_FILEfwd.h>
*/
//
// Template Declarations
//
COWCOUNTEDHLD_DECL(omuVarrayPtr, VarrayPtrHld);
COWMAP_ITER_DECL(QString, VarrayPtrHld, MapOfVarrayPtr);

//
// Forward Declarations
//

//
// Class for transferring the persistent id from the original body to the
// new body based on the attribute attached to the topology.
//
class gmlBasePersIdMapper
{
public:
    ///
    // Constructs gmlBasePersIdMapper object.
    //
    // origBody    - in - Original body.
    // newBody     - in - New body.
    //
    gmlBasePersIdMapper(caxBODY& origBody,
        caxBODY& newBody);

    ///
    // Constructs gmlBasePersIdMapper object.
    //
    // origBody         - in - Original body.
    // newBody          - in - New body.
    // scAttrName       - in - Name of the attribute.
    // scParentAttrName - in - Name of the parent attribute.
    //
    gmlBasePersIdMapper(caxBODY& origBody,
        caxBODY& newBody,
        const QString& scAttrName,
        const QString& scParentAttrName);

    ///
    // Destructs gmlBasePersIdMapper object.
    //
    virtual ~gmlBasePersIdMapper();

    ///
    // Maps persistent ids from the base body to the new body using the
    // attribute associated with the topology.
    //
    virtual void MapBodies();

    ///
    // Gets number of cells to map.
    //
    // nBaseCell - out - Number of base cells to map.
    // nNewCell  - out - Number of new cells to map.
    //
    void GetNumberOfCellsToMap(int& nBaseCell,
        int& nNewCell) const
    {
        nBaseCell = m_nBaseCellsToMap;
        nNewCell = m_nNewCellsToMap;

    } // GetNumberOfCellsToMap

    ///
    // Gets mapped cells statistics.
    //
    // nBaseCell - out - Number of mapped base cells.
    // nNewCell  - out - Number of mapped new cells.
    //
    void GetNumberOfCellsMapped(int& nBaseCell,
        int& nNewCell) const
    {
        nBaseCell = m_nBaseCellsMapped;
        nNewCell = m_nNewCellsMapped;

    } // GetNumberOfCellsMapped

    ///
    // Gets number of faces to map.
    //
    // nBaseFace - out - Number of base faces to map.
    // nNewFace  - out - Number of new faces to map.
    //
    void GetNumberOfFacesToMap(int& nBaseFace,
        int& nNewFace) const
    {
        nBaseFace = m_nBaseFacesToMap;
        nNewFace = m_nNewFacesToMap;

    } // GetNumberOfFacesToMap

    ///
    // Gets mapped faces statistics.
    //
    // nBaseFace - out - Number of mapped base faces.
    // nNewFace  - out - Number of mapped new faces.
    //
    void GetNumberOfFacesMapped(int& nBaseFace,
        int& nNewFace) const
    {
        nBaseFace = m_nBaseFacesMapped;
        nNewFace = m_nNewFacesMapped;

    } // GetNumberOfFacesMapped

    ///
    // Gets number of coedges to map.
    //
    // nBaseCoedge - out - Number of base coedges to map.
    // nNewCoedge  - out - Number of new coedges to map.
    //
    void GetNumberOfCoedgesToMap(int& nBaseCoedge,
        int& nNewCoedge) const
    {
        nBaseCoedge = m_nBaseCoedgesToMap;
        nNewCoedge = m_nNewCoedgesToMap;

    } // GetNumberOfCoedgesToMap

    ///
    // Gets mapped coedges statistics.
    //
    // nBaseCoedge - out - Number of mapped base coedges.
    // nNewCoedge  - out - Number of mapped new coedges.
    //
    void GetNumberOfCoedgesMapped(int& nBaseCoedge,
        int& nNewCoedge) const
    {
        nBaseCoedge = m_nBaseCoedgesMapped;
        nNewCoedge = m_nNewCoedgesMapped;

    } // GetNumberOfCoedgesMapped

    ///
    // Gets number of vertices to map.
    //
    // nBaseVtx - out - Number of base vertices to map.
    // nNewVtx  - out - Number of new vertices to map.
    //
    void GetNumberOfVerticesToMap(int& nBaseVtx,
        int& nNewVtx) const
    {
        nBaseVtx = m_nBaseVerticesToMap;
        nNewVtx = m_nNewVerticesToMap;

    } // GetNumberOfVerticesToMap

    ///
    // Gets mapped vertices statistics.
    //
    // nBaseVtx - out - Number of mapped base vertices.
    // nNewVtx  - out - Number of mapped new vertices.
    //
    void GetNumberOfVerticesMapped(int& nBaseVtx,
        int& nNewVtx) const
    {
        nBaseVtx = m_nBaseVerticesMapped;
        nNewVtx = m_nNewVerticesMapped;

    } // GetNumberOfVerticesMapped

    ///
    // Gets mapped cells with parent persistent ids.
    //
    // nBaseCellPPIdMapped - out - Number of base cells whose parent persistent
    //                             id got mapped.
    // nNewCellPPIdMapped  - out - Number of new cells whose parent persistent
    //                             id got mapped from base cell.
    //
    void GetNumberOfCellsPPIdMapped(int& nBaseCellPPId,
        int& nNewCellPPId) const
    {
        nBaseCellPPId = m_nBaseCellPPIdMapped;
        nNewCellPPId = m_nNewCellPPIdMapped;

    } // GetNumberOfCellsPPIdMapped

    ///
    // Gets the cell map between old base cell persistent id and omuVarrayPtr
    // containing new cell entities.
    //
    const MapOfVarrayPtr& GetCellPPIdMap() const
    {
        return m_zMap_CellPPId;

    } // GetCellPPIdMapped

    ///
    // Gets mapped faces with parent persistent ids.
    //
    // nBaseFacePPIdMapped - out - Number of base faces whose parent persistent
    //                             id got mapped.
    // nNewFacePPIdMapped  - out - Number of new faces whose parent persistent
    //                             id got mapped from base face.
    //
    void GetNumberOfFacesPPIdMapped(int& nBaseFacePPId,
        int& nNewFacePPId) const
    {
        nBaseFacePPId = m_nBaseFacePPIdMapped;
        nNewFacePPId = m_nNewFacePPIdMapped;

    } // GetNumberOfFacesPPIdMapped

    ///
    // Gets the face map between old base face persistent id and omuVarrayPtr
    // containing new face entities.
    //
    const MapOfVarrayPtr& GetFacePPIdMap() const
    {
        return m_zMap_FacePPId;

    } // GetFacePPIdMapped

    ///
    // Gets mapped coedges with parent persistent ids.
    //
    // nBaseCoedgePPIdMapped - out - Number of base coedges whose parent
    //                               persistent id got mapped.
    // nNewCoedgePPIdMapped  - out - Number of new coedges whose parent
    //                               persistent id got mapped from base coedge.
    //
    void GetNumberOfCoedgesPPIdMapped(int& nBaseCoedgePPId,
        int& nNewCoedgePPId) const
    {
        nBaseCoedgePPId = m_nBaseCoedgePPIdMapped;
        nNewCoedgePPId = m_nNewCoedgePPIdMapped;

    } // GetNumberOfCoedgesPPIdMapped

    ///
    // Gets the face map between old base coedge persistent id and omuVarrayPtr
    // containing new coedge entities.
    //
    const MapOfVarrayPtr& GetCoedgePPIdMap() const
    {
        return m_zMap_CoedgePPId;

    } // GetCoedgePPIdMapped

    ///
    // Gets bool map from the parent persistent id map.
    //
    // baseBodyInst - in - Reference to the base body instance.
    // newBodyInst  - in - Reference to the new body instance.
    //
    gmlBoolMapHld GetBoolMapFromPPIdMap(
        const gmlBodyInstance& baseBodyInst,
        const gmlBodyInstance& newBodyInst) const;

protected:
    ///
    // Sets the persistent attribute name to be used.
    //
    // scAttrName - in - Name of the attribute.
    //
    void SetAttributeName(const QString& scAttrName)
    {
        m_scAttrName = scAttrName;

    } // SetAttributeName

    ///
    // Gets the attribute associated with the given entity.
    //
    // zEntity - in - Entity whose attribute is to be fetched.
    //
    virtual QString GetAttribute(const gmlEntity& zEntity) const;

    ///
    // Gets the parent attribute associated with the given entity.
    //
    // zEntity - in - Entity whose attribute is to be fetched.
    //
    virtual QString GetParentAttribute(const gmlEntity& zEntity) const;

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
    // Maps persistent ids from the base coedges to the new coedges using the
    // attribute associated with the coedges.
    //
    virtual void MapCoedges();

    ///
    // Maps persistent ids from the base vertices to the new vertices using the
    // attribute associated with the vertices.
    //
    virtual void MapVertices();

    ///
    // Builds the entity map and unmatched entity table from the given
    // list of topological entities.
    //
    // entList     - in  - List of topological entities.
    // qParentAttr - in  - Flag to indicate if parent attribute is to be used
    //                     to build the table. 
    // entMap      - out - Entity map.
    //
    // NOTE:
    // 1. entMap is between the attribute key (attached to the geomety) and
    //    the omuVarrayPtr containing the topology entity.
    //
    void BuildTable(const gmlEntityList& entityList,
        bool                   qParentAttr,
        MapOfVarrayPtr& entMap) const;

    ///
    // Maps persistent id from base entity to the new entity.
    //
    // baseEntity - in - Reference to the base entity.
    // newEntity  - in - Reference to the new entity.
    //
    void MapPersId(caxENTITY& baseEntity,
        caxENTITY& newEntity) const;

    ///
    // Maps parent persistent id from base entity to persid of the new entity.
    //
    // baseEntity - in - Reference to the base entity.
    // newEntity  - in - Reference to the new entity.
    //
    void MapPersIdToParentPersId(caxENTITY& baseEntity,
        caxENTITY& newEntity) const;

    ///
    // Maps persistent id from base entity to parent persid of the new entity.
    //
    // baseEntity - in - Reference to the base entity.
    // newEntity  - in - Reference to the new entity.
    //
    void MapParentPersIdToPersId(caxENTITY& baseEntity,
        caxENTITY& newEntity) const;

    ///
    // Does one to one mapping of persistent ids.
    //
    // mapOfBaseEnt    - in  - Map of base geometric entities.
    // mapOfNewEnt     - in  - Map of new geometric entities.
    // nBaseEntsMapped - out - Number of base geometric entities mapped.
    // nNewEntsMapped  - out - Number of base geometric entities mapped.
    //
    void OneToOneMapping(MapOfVarrayPtr& mapOfBaseEnt,
        MapOfVarrayPtr& mapOfNewEnt,
        int& nBaseEntsMapped,
        int& nNewEntsMapped);

    ///
    // Does one to many mapping of parent persistent ids. Returns number
    // of base entities whose parent pers id got mapped.
    //
    // mapOfBaseEnt - in  - Map of base geometric entities.
    // mapOfNewEnt  - in  - Map of new geometric entities.
    // nNewEntPPId  - out - Number of new entities whose parent pers id got
    //                      mapped from base entity.
    // mapOfEntPPId - out - Map between base entity persistent id and
    //                      omuVarrayPtr containing new entities.
    //
    // NOTE:
    // 1. This method pops the entity from the omuVarrayPtr.
    //
    int OneToManyMapping(MapOfVarrayPtr& mapOfBaseEnt,
        MapOfVarrayPtr& mapOfNewEnt,
        int& nNewEntPPId,
        MapOfVarrayPtr& mapEntPPId);
    ///
    // Does many to one mapping of parent persistent id. Returns number
    // of base entities whose parent pers id got mapped to pers id of the
    // new entity.
    //
    // mapOfBaseEnt - in  - Map of base geometric entities.
    // mapOfNewEnt  - in  - Map of new geometric entities.
    // nNewEnt      - out - Number of new entities whose pers id got
    //                      mapped from the parent pers id of base entity.
    // NOTE:
    // 1. This method pops the entity from the omuVarrayPtr.
    //
    int ManyToOneMapping(MapOfVarrayPtr& mapOfBaseEnt,
        MapOfVarrayPtr& mapOfNewEnt,
        int& nNewEnt);


private:
    ///
    // Maps base entities to the new entities.
    //
    // vBaseEnt           - in  - List of base entities.
    // vNewEnt            - in  - List of new entities.
    // nBaseEntsToMap     - out - Number of base entities to map.
    // nBaseEntsMapped    - out - Number of base geometric entities mapped.
    // nNewEntsMapped     - out - Number of base geometric entities mapped.
    // nBaseEntPPIdMapped - out - Number of base geometirc entities whose
    //                            parent persistent ids got mapped to new.
    // nNewEntPPIdMapped  - out - Number of new geometirc entities whose
    //                            parent persistent ids got mapped from base.
    // mapOfEntPPId       - out - Map between base entity persistent id and
    //                            omuVarrayPtr containing new entities.
    //
    void MapEntities(const gmlEntityList& vBaseEnt,
        const gmlEntityList& vNewEnt,
        int& nBaseEntsToMap,
        int& nBaseEntsMapped,
        int& nNewEntsMapped,
        int& nBaseEntPPIdMapped,
        int& nNewEntPPIdMapped,
        MapOfVarrayPtr& mapEntPPId);


    ///
    // Does one to one mapping of persistent ids.
    //
    // mapOfBaseEnt - in - Map of base geometric entities.
    // mapOfNewEnt  - in - Map of new geometric entities.
    //
    // NOTE:
    // 1. This method pops the entity from the omuVarrayPtr.
    // 2. The matched entities will be removed from the map.
    //
    int OneToOneMapping(MapOfVarrayPtr& mapOfBaseEnt,
        MapOfVarrayPtr& mapOfNewEnt);

    ///
    // Builds boolean map for the given component using the parent persistent
    // id mapping.
    //
    // mapOfVarray - in  - Map between base entity's persistent id vs Varray
    //                     component pointers of new entities.
    // eCompType   - in  - Component type. (Cell, Face, Coedge).
    // boolMap     - out - Map to be populated. 
    //
    void BuildBoolMap(const MapOfVarrayPtr& mapOfVarray,
        gmlCompType           eCompType,
        gmlBoolMap& boolMap) const;

protected:
    ///
    // Original body.
    //
    caxBODY* m_pBaseBody;

    ///
    // New body.
    //
    caxBODY* m_pNewBody;

    ///
    // List of cells in the base body.
    //
    gmlEntityList m_vBaseCell;

    ///
    // List of faces in the base body.
    //
    gmlEntityList m_vBaseFace;

    ///
    // List of coedges in the base body.
    //
    gmlEntityList m_vBaseCoedge;

    ///
    // List of vertices in the base body.
    //
    gmlEntityList m_vBaseVtx;

    ///
    // List of cells in the new body.
    //
    gmlEntityList m_vNewCell;

    ///
    // List of faces in the new body.
    //
    gmlEntityList m_vNewFace;

    ///
    // List of coedges in the new body.
    //
    gmlEntityList m_vNewCoedge;

    ///
    // List of vertices in the new body.
    //
    gmlEntityList m_vNewVtx;

    ///
    // Map between old base persistent id and omuVarrayPtr containing new
    // cells whose parent persistent id got mapped from base cell.
    //
    MapOfVarrayPtr m_zMap_CellPPId;

    ///
    // Map between old base persistent id and omuVarrayPtr containing new
    // faces whose parent persistent id got mapped from base face.
    //
    MapOfVarrayPtr m_zMap_FacePPId;

    ///
    // Map between old base persistent id and omuVarrayPtr containing new
    // coedges whose parent persistent id got mapped from base coedge.
    //
    MapOfVarrayPtr m_zMap_CoedgePPId;

    ///
    // Number of base cells to be mapped.
    //
    int m_nBaseCellsToMap;

    ///
    // Number of base faces to be mapped.
    //
    int m_nBaseFacesToMap;

    ///
    // Number of base coedges to be mapped.
    //
    int m_nBaseCoedgesToMap;

    ///
    // Number of base vertices to be mapped.
    //
    int m_nBaseVerticesToMap;

    ///
    // Number of new cells to be mapped.
    //
    int m_nNewCellsToMap;

    ///
    // Number of new faces to be mapped.
    //
    int m_nNewFacesToMap;

    ///
    // Number of new coedges to be mapped.
    //
    int m_nNewCoedgesToMap;

    ///
    // Number of new vertices to be mapped.
    //
    int m_nNewVerticesToMap;

    ///
    // Number of base cells mapped.
    //
    int m_nBaseCellsMapped;

    ///
    // Number of base faces mapped.
    //
    int m_nBaseFacesMapped;

    ///
    // Number of base coedges mapped.
    //
    int m_nBaseCoedgesMapped;

    ///
    // Number of base vertices mapped.
    //
    int m_nBaseVerticesMapped;

    ///
    // Number of new cells mapped.
    //
    int m_nNewCellsMapped;

    ///
    // Number of new faces mapped.
    //
    int m_nNewFacesMapped;

    ///
    // Number of new coedges mapped.
    //
    int m_nNewCoedgesMapped;

    ///
    // Number of new vertices mapped.
    //
    int m_nNewVerticesMapped;

    ///
    // Number of base cells whose parent pers id got mapped.
    //
    int m_nBaseCellPPIdMapped;

    ///
    // Number of new cells whose parent pers id is mapped from base cell's
    // parent pers id.
    //
    int m_nNewCellPPIdMapped;

    ///
    // Number of base faces whose parent pers id got mapped.
    //
    int m_nBaseFacePPIdMapped;

    ///
    // Number of new faces whose parent pers id is mapped from base face's
    // parent pers id.
    //
    int m_nNewFacePPIdMapped;

    ///
    // Number of base coedgess whose parent pers id got mapped.
    //
    int m_nBaseCoedgePPIdMapped;

    ///
    // Number of new coedges whose parent pers id is mapped from base coedge's
    // parent pers id.
    //
    int m_nNewCoedgePPIdMapped;

    ///
    // Name of the attribute.
    //
    QString m_scAttrName;

    ///
    // Name of the parent attribute.
    //
    QString m_scParentAttrName;

    ///
    // Pointer to the file.
    //
    FILE* m_pFile;

}; // Class gmlBasePersIdMapper

#endif // gmlBasePersIdMapper_h
