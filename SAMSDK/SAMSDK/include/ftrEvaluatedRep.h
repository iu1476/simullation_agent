/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: ftr_EvaluatedRep.h
// 
// Description:
//
//    This file contains the definition of the ftr_EvaluatedRep class.
//


#ifndef ftrEvaluatedRep_h
#define ftrEvaluatedRep_h
//
// Includes
//

// Begin local includes

#include <bdoTypes.h>
#include <cowMap.h>
#include <cowListInt.h>
#include <gslPersistentMatrix.h>
#include <omuAtom.h>
#include <omuxoObjTable.h>
#include <omuxoObjVarray.h>
#include <omuVarrayInt.h>
#include <typTypeTag.h>
#include <clsIntCOW.h>
#include <clsUid.h>
#include <idbUtils.h>
// Forward Declarations

class ftrEvaluatedData;
class ftrFeatureList;
class omuPrimTuple;
class omiBlkBitVect;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Instantiators for the typed versions of omu_VarrayPtr and omu_TablePtr

OMUxoOBJVARRAY_DECL(ftrEvaluatedData, ftrEvaluatedDataVarray);

OMUxoOBJTABLE_DECL(ftrEvaluatedDataVarray, ftrEvaluatedDataTable);


// since we just instantiated a table of ftr_EvaluatedDataVarray, and ObjTables hold
// pointers, we need to instantiate the operators that take ftr_EvaluatedDataTable
// pointers.



//// Instantiators for the typed versions of omu_ObjTable
OMUxoOBJTABLE_DECL(gslPersistentMatrix, ftrMatrixTable);


// Class definition
//
class ftrEvaluatedRep
{

public:

    // Constructor, Destructor
    ftrEvaluatedRep();
    virtual ~ftrEvaluatedRep();

    // copy constructor
    // not to be called!!!!
    ftrEvaluatedRep(const ftrEvaluatedRep&);

    ftrEvaluatedRep(const ftrEvaluatedRep&,
        const ftrFeatureList& flist);

    // Add-Remove Methods
    void Add(uint instanceId, ftrEvaluatedData*);
    
    void SetTransform(uint instanceId, const gslMatrix&);

    bool RemoveGeom(uint instanceId, ftrEvaluatedData* out = 0);
    void Delete();

    // Get methods
    ftrEvaluatedData* GetGeom(uint instanceId) const;

    // Query 
    void GetTypes(uint instanceId, omuVarrayInt*) const;
    void GetIds(omuVarrayInt*) const;
    void GetIds(omiBlkBitVect*) const;

    
    const gslMatrix& GetTransform(uint instanceId) const;
    
    bool IsEmpty() const; // empty if instance table has 0 entries

    bool HasCorruptedGeometry() const;
    bool HasCorruptedGeometry(int instId) const;

    void SetGranularity(int granularity);

    void SetContext(int featId);

    bool RestoreFromCache(QVector<int>& toRegen, QVector<int>& regenerated);

    bool Integrity() const;

    void ResetToLastStoredState(int earliestOutOfDateFeatureId,
        const omiBlkBitVect& instancesToBeModified);

    // if list is null, store for all instances
    void AddIntermediateState(int featureId,
        const cowListInt* modifiedInstanceIds = 0);
    void ClearIntermediateStates();
    void DeleteState(int stateId);
    void MinimizeMemoryInStoredStates() const;

    /// is a cache stored for each instance id at the given stateId?
    bool StateExists(int stateId, const omiBlkBitVect& instanceIds)const;

    /// is a cache stored for any instance id at the given stateId?
    bool StateExists(int stateId)const;

    //////////////////////////////////////////////////////////////////////////
// Messaging/database interface

    virtual typTypeTag DynTypeId() const;

    static typTypeTag TypeId();

    ftrEvaluatedRep* DeepCopy() const 
    {
        return (ftrEvaluatedRep*)DDBDeepCopyPtr(this, DynTypeId());
    }

    //////////////////////////////////////////////////////////////////////////
    // Messaging/database interface
    ftrEvaluatedData* GetDataByType(uint instanceId, omuAtom t) const;

    bool RemoveDataByType(uint instanceId, omuAtom t, ftrEvaluatedData* out = 0);
public: // make it private 

    // instanceId -> omu_Varray of ftrEvaluatedData*
    ftrEvaluatedDataTable   edata_table;

    // table of transforms 
    ftrMatrixTable transform_table; // instanceId->gsl_Matrix
private:
    static ftrEvaluatedData* First(const ftrEvaluatedRep*);
    static ftrEvaluatedData* Next(const ftrEvaluatedRep*, bool first = false);


public:

    // Messaging/Database interface
    static void CowDtor(clsIntCOW*);
    ftrEvaluatedRep(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};


#endif  // #ifdef ftr_EvaluatedRep_h
