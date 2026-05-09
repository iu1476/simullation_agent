/* -*- mode: c++ -*- */
#ifndef mesEvaluatedData_h
#define mesEvaluatedData_h

// Begin local includes


#include <ftrEvaluatedData.h>
#include <omuAtom.h>
#include <typTypeTag.h>
#include <clsUid.h>

class ftrFeatureList;
class gdyDisplayData;
class gdyDisplayRep;
class gslMatrix;
class gslPoint;
class bmeMesh;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class mesEvaluatedData : public ftrEvaluatedData
{
public:

    ////////////////////////////////////////////////
    mesEvaluatedData(int instId);

    virtual ~mesEvaluatedData();
    mesEvaluatedData(const mesEvaluatedData&);

    virtual omuAtom Type() const;
    virtual omuAtom DisplayType() const;

    virtual ftrEvaluatedData* Copy(const ftrFeatureList&) const = 0;

    virtual void Delete();

    virtual gslBBox GetBBox(int suppressed_datums,
        const gslBBox& geom_box) = 0;

    // Constuct display model
    virtual void AppendDisplayData(gdyDisplayRep* display_rep,
        const ftrFeatureList* flist,
        uint inst_id,
        gslBBox& geom_box,
        const gslMatrix& trans) = 0;

    virtual const bmeMesh* ConstGetMesh(const ftrFeatureList*) const = 0;
    virtual bmeMesh* GetMesh(ftrFeatureList*) = 0;
    virtual void SetMesh(bmeMesh* mesh, ftrFeatureList*) = 0;
    virtual void DeleteMesh() = 0;
    virtual bool MeshExists(const ftrFeatureList*) const = 0;
    virtual void SetTheoryOnGMs(const bdoTheory& theory) {};

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    mesEvaluatedData* DeepCopy() const
    {
        return (mesEvaluatedData*)(this->ftrEvaluatedData::DeepCopy());
    }

private:

    ////////////////////////////////////////////////
    // Prevent copying and assignment.
    mesEvaluatedData& operator=(const mesEvaluatedData&);


public:

    // Messaging/Database interface
    mesEvaluatedData(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef mesEvaluatedData_h