/* -*- mode: c++ -*- */
#ifndef gmlVirtualCompIntegrator_h
#define gmlVirtualCompIntegrator_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes

#include <gmlListComponent.h>
#include <gmlCompType.h>
#include <caxStruct.h>
#include <cowListInt.h>
#include <omiIntTable.h>
#include <omuTableInt.h>

//
// Constants
//

//
// Class definition
//
class gmlGeometricModel;
class gmlCoedgeGI;
class gmlVertexGI;

class gmlVirtualCompIntegrator
{

public:

    // Constructors, Destructor

    gmlVirtualCompIntegrator();
    virtual gmlVirtualCompIntegrator* Copy() const = 0;
    virtual ~gmlVirtualCompIntegrator();
    void Init();

protected:

    // Member functions

    void ClearLists();
    void DeleteSoftCoedgeToEdgeTables();

public:

    void SetGM(gmlGeometricModel* gm) { _owning_gm = gm; }

    void BuildArraysOfVirtualComponents();

    void IntegrateVirtualComponents(bool update_dg_map = false);

    void IntegrateVirtualComponents(const cowListInt& child_face_ids,
        const cowListInt& soft_child_coed_ids,
        const cowListInt& soft_child_vx_ids);

    bool HasVirtualComps() const;

    bool IsDormant() const { return _virtual_comps_are_dormant; }

    bool VirtualTopologyChanged() const;

    void SetHasVirtualComps(bool tf) { _gm_has_virtual_components = tf; }

    bool AddSoftAndChildComps(gmlGeometricComponent* const);

    // Masked indices are 1 based, not zero based
    const gmlGeometricComponent* GetChildVx(int i) const { return _child_vertex_list[i - 1]; }
    const gmlGeometricComponent* GetChildCoedge(int i) const { return _child_coedge_list[i - 1]; }
    const gmlGeometricComponent* GetChildFace(int i) const { return _child_face_list[i - 1]; }
    const gmlGeometricComponent* GetChildCell(int i) const { return _child_cell_list[i - 1]; }

    const gmlGeometricComponent* GetSoftCoedge(int i) const { return _soft_coedge_list[i - 1]; }
    const gmlGeometricComponent* GetSoftVertex(int i) const { return _soft_vertex_list[i - 1]; }

    void GetGmlComponentStats(int& nv, int& nc, int& nf, int& ncells) const;

    void GenSoftCoedgeToEdgeTable();
    uint SoftCoedgeToEdge(uint id) const { return _soft_coedge_to_edge[id]; }
    uint SoftEdgeToCoedge(uint id) const;
    uint SoftEdgeToFace(uint id) const;

    // Get virtual edge that hosts a soft vertex
    // if it exists, i.e. connected edges are not soft.
    bool GetHostVirtualEdge(uint soft_vertex_id, uint& virtual_edge_id) const;
    bool GetHostVirtualCoedge(uint soft_vertex_id, uint& virtual_coedge_id) const;
    bool GetHostVirtualFace(uint soft_vertex_id, uint& virtual_edge_id) const;

    int NumSoftVertices() const { return _soft_vertex_list.Length(); }
    int NumSoftCoedges() const { return _soft_coedge_list.Length(); }
    int NumSoftEdges() const { return _soft_edge_to_coedge.Length(); }

    int NumChildVertices() const { return _child_vertex_list.Length(); }
    int NumChildCoedges() const { return _child_coedge_list.Length(); }
    int NumChildFaces() const { return _child_face_list.Length(); }
    int NumChildCells() const { return _child_cell_list.Length(); }

    const gmlListComponent& GetSoftCoedges()const { return _soft_coedge_list; }
    const gmlListComponent& GetSoftVertices()const { return _soft_vertex_list; }

    // Functions to support geometry change
    void DeleteVirtualTopology();
    void DeleteChildAndSoftEntities();
    void ResetOriginalGCs();
    virtual void ReleaseVirtualEntities() = 0;
    virtual void RecaptureVirtualEntities() = 0;
    virtual void RegisterChangedAndDeletedEntities(gmlListComponent&) = 0;
    virtual void UpdateComponents(gmlListComponent&) = 0;
    virtual void CheckIntegrityOfCopy(const gmlGeometricModel*) = 0;
    void FillSoftComponents(gmlCompType, gmlListComponent&);
    void FillChildComponents(gmlCompType, gmlListComponent&);
    void SynchSoftChildOriginalGCIndex();
    void FullyRebuildDuringUpdate() { _full_rebuild_on_update = true; }
    bool GetFullyRebuildDuringUpdate() { return _full_rebuild_on_update; }

    virtual void ResetGMLVirtualChildBPA() = 0;

    // functions to support persistency
    const gmlCoedgeGI* GetSoftCoedgeByPersId(const caxPersId entity_id) const;
    const gmlVertexGI* GetSoftVertexByPersId(const caxPersId entity_id) const;

private:

    void AddToChildList(gmlGeometricComponent*);

    void AddToSoftList(gmlGeometricComponent*);

    void AddToGmlCompList(gmlGeometricComponent*, bool);

    void QualifyChildren() const;

protected:

    bool _gm_has_virtual_components;
    bool _virtual_comps_are_dormant;
    bool _full_rebuild_on_update;
    gmlGeometricModel* _owning_gm;
    gmlListComponent _virtual_vertex_list;
    gmlListComponent _virtual_coedge_list;
    gmlListComponent _virtual_face_list;
    gmlListComponent _virtual_cell_list;

    gmlListComponent _soft_vertex_list;
    gmlListComponent _soft_coedge_list;

private:

    gmlListComponent _child_vertex_list;
    gmlListComponent _child_coedge_list;
    gmlListComponent _child_face_list;
    gmlListComponent _child_cell_list;


    omuTableInt  _soft_coedge_to_edge;   // Coedge to edge map - typically 2-to-1
    omuVarrayPtr  _soft_edge_to_coedge;

    void FillAcisPointers(caxENTITY_LIST& caxCellList,
        caxENTITY_LIST& caxFaceList,
        caxENTITY_LIST& caxCoedgeList,
        caxENTITY_LIST& caxVertexList) const;

    void AppendEnityList(const caxENTITY_LIST& in_ent_list,
        caxENTITY_LIST& out_ent_list,
        int& num_out_ents) const;

    // Operators ... not supported
    gmlVirtualCompIntegrator& operator=(const gmlVirtualCompIntegrator&);
    bool operator==(const gmlVirtualCompIntegrator&) const;
    bool operator!=(const gmlVirtualCompIntegrator&) const;

};

#endif  // #ifdef gmlVirtualCompIntegrator_h