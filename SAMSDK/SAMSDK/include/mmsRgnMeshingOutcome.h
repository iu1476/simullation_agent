/* -*- mode: c++ -*- */
#ifndef mmsRgnMeshingOutcome_h
#define mmsRgnMeshingOutcome_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// Begin local includes

#include <attAttrib.h>
#include <QString>

//
// Constants
//

//
// Class definition
//



class mmsRgnMeshingOutcome
{

public:

    // Constructors, Destructor

    mmsRgnMeshingOutcome();
    ~mmsRgnMeshingOutcome();

    // Member functions

        // reset all flags and data members
    void Clear();

    void Copy(const mmsRgnMeshingOutcome& outcome);

    // Data enquiry routines


        // Returns TRUE if all GC's were meshed successfully
    bool MeshedOK() const { return _meshed_ok; }
    bool SweepMeshFailure() const { return _sweep_meshing_failed; }
    bool MapMeshFailure() const { return _map_meshing_failed; }
    bool MeshTechFailure() const { return _mesh_tech_failed; }
    bool AutoSubFailure() const { return _auto_subdiv_failed; }
    bool MeshMergingFailure() const { return _mesh_merging_failed; }
    bool TriMesherFailure() const { return _tri_meshing_failed; }
    bool TetMesherFailure() const { return _tet_meshing_failed; }
    bool BoundaryMeshFailure() const { return _boundary_failed; }
    bool LowQualitySourceElem() const { return lowQualitySourceElem; }
    bool LowQualityConnSideElem() const { return lowQualityConnSideElem; }
    bool LowQualityConnVTSideElem() const { return lowQualityConnVTSideElem; }
    bool LowQualitySweptElem() const { return lowQualitySweptElem; }
    bool MeshingFailedDueVT() const { return meshingFailedDueVT; }
    bool SourceSideMeshingFailed() const { return sourceSideMeshingFailed; }
    bool ConnSideMeshingFailed() const { return connSideMeshingFailed; }
    bool MapSourceToTargetFailed() const { return mapSourceToTargetFailed; }
    bool ConnSideNotGrid() const { return connSideNotGrid; }

    // Error message describing failure
    QString GetTriMeshDiagnostic() const;

    // Data change routines

    void SetMeshedOK(bool flag) { _meshed_ok = flag; }
    void SetSweepMeshFailure() { _meshed_ok = false; _sweep_meshing_failed = true; }
    void SetMapMeshFailure() { _meshed_ok = false; _map_meshing_failed = true; }
    void SetMeshTechFailure() { _meshed_ok = false; _mesh_tech_failed = true; }
    void SetAutoSubFailure() { _meshed_ok = false; _auto_subdiv_failed = true; }
    void SetMeshMergingFailure() { _meshed_ok = false;  _mesh_merging_failed = true; }
    void SetTriMeshFailure(QString = "");
    void SetTetMeshFailure(QString = "");
    void SetBoundaryMeshFailure() { _meshed_ok = false; _boundary_failed = true; }
    void SetSourceSideMeshingFailed() { _meshed_ok = false; sourceSideMeshingFailed = true; }
    void SetConnSideMeshingFailed() { _meshed_ok = false; connSideMeshingFailed = true; }
    void SetMapSourceToTargetFailed() { _meshed_ok = false; mapSourceToTargetFailed = true; }
    void SetConnSideNotGrid() { _meshed_ok = false; connSideNotGrid = true; }

    void SetLowQualitySourceElem() { lowQualitySourceElem = true; }
    void UnsetLowQualitySourceElem() { lowQualitySourceElem = false; }
    void SetLowQualityConnSideElem() { lowQualityConnSideElem = true; }
    void UnsetLowQualityConnSideElem() { lowQualityConnSideElem = false; }
    void SetLowQualityConnVTSideElem() { lowQualityConnVTSideElem = true; }
    void UnsetLowQualityConnVTSideElem() { lowQualityConnVTSideElem = false; }
    void SetLowQualitySweptElem() { lowQualitySweptElem = true; }
    void SetMeshingFailedDueVT() { meshingFailedDueVT = true; }

protected:

private:

    // Flags indicating the outcome of current meshing task
    bool _meshed_ok;
    bool _sweep_meshing_failed;
    bool _map_meshing_failed;
    bool _mesh_tech_failed;
    bool _auto_subdiv_failed;
    bool _mesh_merging_failed;
    bool _tri_meshing_failed;
    bool _tet_meshing_failed;
    bool _boundary_failed;

    // flags indicating reasons for poor elements using mesh sweeping
    bool lowQualitySourceElem;
    bool lowQualityConnSideElem;
    bool lowQualityConnVTSideElem;
    bool lowQualitySweptElem;
    bool sourceSideMeshingFailed;
    bool connSideMeshingFailed;

    // support bottom-up meshing
    bool mapSourceToTargetFailed;
    bool connSideNotGrid;

    bool meshingFailedDueVT;

    QString _tri_meshing_msg, _tet_meshing_msg;

    void Initialize();

    // operators - not implemented
    mmsRgnMeshingOutcome& operator=(const mmsRgnMeshingOutcome&);
    bool operator==(const mmsRgnMeshingOutcome&) const;
    bool operator!=(const mmsRgnMeshingOutcome&) const;
};

#endif  // #ifdef mmsRgnMeshingOutcome_h