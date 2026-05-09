/* -*- mode: c++ -*- */
#ifndef ftrEvaluatedData_h
#define ftrEvaluatedData_h

//
// Includes
//


// Begin local includes
#include <bdoTheory.h>
#include <bdoTypes.h>
#include <cowListInt.h>
#include <gslPoint.h>
#include <gslBBox.h>
#include <omuAtom.h>
#include <typTypeTag.h>
#include <clsUid.h>
#include <idbUtils.h>

class gdyDisplayRep;
class ftrFeatureList;
class gslMatrix;
class bmeMesh;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Base class definition
//

class ftrEvaluatedData
{
public:

    // Constructor, Destructor
    ftrEvaluatedData(uint instId);
    virtual ~ftrEvaluatedData();

    // Copy Methods
    virtual ftrEvaluatedData* Copy(const ftrFeatureList& flist) const = 0;

    virtual void Recreate() {}
    virtual bool Integrity() const { return true; }
    virtual omuAtom Type() const = 0;
    virtual omuAtom DisplayType() const = 0; // type of display object

    /// Virtual methods for mesh;  needed for dependency reasons
    virtual const bmeMesh* ConstGetMesh(const ftrFeatureList*)const { return 0; }
    virtual bmeMesh* GetMesh(ftrFeatureList*) { return 0; }
    virtual void SetMesh(bmeMesh* mesh, ftrFeatureList*) {};
    virtual void DeleteMesh() {}
    virtual bool MeshExists(const ftrFeatureList*) const { return false; }
    virtual void ClearTransientMeshData() {}
    virtual void ClearTransientGeometryData() {}
    virtual void ComputeTransientGeometryData() {}

    // Write our geometry to appropriate catalogs.
    // InitCatalogs is called when the featurelist start regenerating from 
    // the first feature. Update catalog is called when at least the base feature 
    // has successfully regenerated.
    virtual void SetTheoryOnGMs(const bdoTheory& theory) {};

    /// Constuct display model
    
    virtual void AppendDisplayData(gdyDisplayRep* display_rep,
                   const ftrFeatureList* flist,
                   uint inst_id,
                   gslBBox& geom_box,
                   const gslMatrix& trans
                   );
    virtual void UpdateDisplayData(gdyDisplayRep* display_rep,
                const ftrFeatureList* flist,uint inst_id
                );

    virtual void PushFeatureIds(uint instanceId) {};
    // Ref Node
    virtual bool HasRefNode() const { return false; }
    virtual gslPoint GetRefNode() const { return gslPoint(0.0,0.0,0.0); }

    virtual bool HasGeometry(bool include_refpoints)const { return false; }

    // Time stamp
    double TimeStamp() const { return timeStamp; }
    void UpdateTimeStamp();
    void SetTimeStamp(double t) { timeStamp = t; }
    virtual gslBBox GetBBox(int suppressed_datums, const gslBBox& geom_box) = 0;


    virtual bool HasCorruptedGeometry() const { return false; }
    virtual void SetGranularity(int granularity) {}
    virtual void SetOutOfDate(int featId) {}

    virtual void ResetToLastStoredState(int earliestOutOfDateFeatureId);
    virtual void AddIntermediateState(int featureId);
    virtual void ClearIntermediateStates();
    virtual void DeleteState(int stateId);
    virtual bool StateExists(int stateId)const;
    virtual void MinimizeMemoryInStoredStates() const;

    virtual bool SetContext(int featId) { return false; }
    virtual void Delete() {};

    uint GetInstId() const { return _instId; }

    virtual typTypeTag DynTypeId() const;

    static typTypeTag TypeId();

    ftrEvaluatedData* DeepCopy() const 
    {
        return (ftrEvaluatedData*)DDBDeepCopyPtr(this, DynTypeId());
    }

    virtual bool SetCurrentAcisVersion(int acis_version) { return true; }
    virtual void ResetCurrentAcisVersion() { ; }
    virtual int GetCurrentAcisVersion() const { return 0; }
    virtual void UpdateValidityOnGM() { ; }
    virtual void GenerateFacetsOnGM() { ; }

protected:

    uint _instId; // 8, 2

private:
    double timeStamp; // 16, 2

public:

    // Messaging/Database interface
    ftrEvaluatedData(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


#endif  // #ifdef ftr_EvaluatedData_h