/* -*- mode: c++ -*- */
#ifndef mutMeshOutcome_h
#define mutMeshOutcome_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// Begin local includes

#include <attAttrib.h>
#include <cowListString.h>
#include <omuVarrayInt.h>
#include <omiSingleton.h>
#include <gmlListComponent.h>


class gmlFaceGI;
class gmlCellGI;
class gmlGeometricComponent;

//
// Constants
//

//
// Class definition
//



class mutMeshOutcome : public omiSingleton<mutMeshOutcome>
{

    friend class omiSingleton<mutMeshOutcome>;

public:

    // Constructors, Destructor

    mutMeshOutcome();

    ~mutMeshOutcome();

    // Member functions

        // reset all flags and data members
    void Clear();
    void ClearSeedConflict();
    void ClearMeshingFlags();
    void ClearConflictFailure();

    // Data enquiry routines


        // Returns TRUE if all GC's were meshed successfully
    bool MeshedOK() const;
    void SetMeshedOK(bool flag) { _meshed_ok = flag; }

    // Returns TRUE if fixed seeding conflicts caused meshing to fail.
    bool SeedConflictFailure() const;
    bool SeedConflictFailure(const uint pid) const;
    bool InternalSeedConflict() const;
    bool InterfaceSeedConflict() const;
    bool InterfaceSeedConflictBU() const;

    bool IntProSolverFailure() const;

    // Returns TRUE if failed to propagate densities to unseeded edges.
    bool SeedPropFailure() const;

    bool SweepMeshFailure() const;
    bool SweepMeshFailureDueVT() const;

    bool MapMeshFailure() const;

    // Returns TRUE if a GC failed to mesh.
    // The MeshParamAttrib of non-meshable faces are marked.
    bool MeshTechFailure() const;
    bool MeshMergingFailure() const;
    bool AutoSubFailure() const;
    bool TriMesherFailure() const;
    bool TetMesherFailure() const;
    bool AFMesherFailure() const;
    bool GKSkinHostFailure() const;
    bool BoundaryMeshFailure() const;
    bool MixHexTet() const;
    bool MixShape() const;
    bool ResumeMeshing() const { return resume_meshing; }
    bool ApplyIntPro() const { return applyIntPro; }
    bool MemoryFailure() const { return _memory_failure; }

    bool Interrupted() const { return _interrupted; }

    const gmlFaceGI** GetNonMeshableFaces(int&) const;

    const gmlCellGI** GetNonMeshableCells(int&) const;

    const cowListString& FailedParts() const { return _failedParts; }

    // Data change routines

    void SetConflictFailure();
    void SetConflictFailure(const uint pid);

    void SetInternalSeedConflict();
    void SetInterfaceSeedConflict();
    void SetInterfaceSeedConflictBU();

    void SetSolverFailure();
    void SetSeedPropFailure();
    void SetMixHexTet();
    void SetMixShape();
    void SetMemoryFailure() { _memory_failure = true; }
    void SetResumeMeshing() { resume_meshing = true; }
    void UnsetResumeMeshing();
    void SetApplyIntPro(bool flag) { applyIntPro = flag; }

    void SetSweepMeshFailure(const gmlGeometricComponent* = 0);
    void SetSweepMeshFailureDueVT(const gmlGeometricComponent* = 0);
    void SetMapMeshFailure(const gmlGeometricComponent* = 0);
    void SetMeshTechFailure(const gmlGeometricComponent* = 0);
    void SetMeshMergeFailure(const gmlGeometricComponent* = 0);
    void SetAutoSubFailure(const gmlGeometricComponent* = 0);
    void SetBoundaryMeshFailure(const gmlGeometricComponent* = 0);
    void SetTriMeshFailure(const gmlGeometricComponent* = 0);
    void SetTetMeshFailure(const gmlGeometricComponent* = 0);
    void SetAFMeshFailure(const gmlGeometricComponent* = 0);
    void SetGkSkinHostFailure(const gmlGeometricComponent* = 0);

    void SetInterrupted();

    void AppendFailedPart(const QString& partName) {
        _failedParts.AppendUnlessMember(partName);
    }

protected:

private:


    bool _meshed_ok;       // Flag indicating the outcome of current automeshing task

    // TRUE if seed conflict occured in current meshing task
    bool _fixed_seed_conflict;

    // true if the seeds in conflict are internal to the selected regions
    bool _internal_seed_conflict;

    //  true if the seeds in conflict are along interfaces with meshed regions
    bool _interface_seed_conflict;

    //  true if the seeds in conflict are along interfaces with meshed bottom-up regions
    bool _interface_seed_conflict_bu;

    bool _ip_solver_failed;     // TRUE if the solver failed for an unknown reason

    bool _seed_prop_failed; // TRUE if failed to propagate densities to unseeded edges.

    bool _sweep_meshing_failed;

    bool _sweep_meshing_failed_due_vt;

    bool _map_meshing_failed;

    bool _mesh_tech_failed;     // TRUE if meshing techniques failed to mesh some face

    bool _mesh_merging_failed;  // TRUE if mesh merging failed at some point;

    bool _auto_subdiv_failed;   // TRUE if the autosubdivision failed somewhere

    bool _tri_meshing_failed;   // TRUE if the tri meshing algorithm failed to mesh a face

    bool _tet_meshing_failed;   // TRUE if the tet meshing algorithm failed to mesh a cell

    bool _af_meshing_failed;    // if advancing front meshing failed

    bool _gk_skin_host_failure; // TRUE if skin is gasket and host is non-gasket.

    bool _mix_hex_tet;          // TRUE if parts is to be meshed with mix hex/tet.
    bool _mix_shape;            // TRUE if parts is to be meshed with mix shape hex/tet, hex/wedge, tet/wedge

    bool _memory_failure;        // TRUE if unable to allocate memory

    bool _boundary_failed;

    bool _interrupted;

    // the meshing procedures sets this flag. It allows the mesh
    // generator to test whether it is doing a resume meshing
    // task. In that case, IntPro does not have to be applied
    bool resume_meshing;

    // flag to indicate whether to apply IntPro or not. When meshing is
    // resumed the set of regions that are being meshed may be different
    // (due to incremental meshing) so we may need to reapply IntPro
    bool applyIntPro;

    // For 3D problems this could be a mixed bag of
    // faces and cells, if for example we failed
    // to mesh a swept cell because the top face failed to
    // autosubdivide.

    gmlListComponent _non_meshable_gc_list;

    // array of part instances that their seeds are over-constraints
    omuVarrayInt overConstrPIDs;

    // List of part names where failure occurred
    cowListString _failedParts;

    // operators - not implemented
    mutMeshOutcome& operator=(const mutMeshOutcome&);
    bool operator==(const mutMeshOutcome&) const;
    bool operator!=(const mutMeshOutcome&) const;

};

#endif  // #ifdef mutMeshOutcome_h