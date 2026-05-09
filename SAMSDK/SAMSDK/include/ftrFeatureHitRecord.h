/* -*- mode: c++ -*- */
#ifndef ftrFeatureHitRecord_h
#define ftrFeatureHitRecord_h

// Begin local includes
#include <g3dPoint.h>
#include <gdyHitRecord.h>
#include <omuVarrayInt.h>
// End local includes

class ftrFeatureHitRecord : public gdyHitRecord
{
public:

    // Constructor, Destructor
    ftrFeatureHitRecord(uint feat_id);
    ftrFeatureHitRecord(uint feat_id, uint inst_id);
    ftrFeatureHitRecord(uint feat_id, uint inst_id, float depth);
    ftrFeatureHitRecord(uint feat_id, uint inst_id, float depth,
        const g3dPoint& sample);
    ftrFeatureHitRecord(const ftrFeatureHitRecord&);

    virtual ~ftrFeatureHitRecord();

    // operators
    ftrFeatureHitRecord& operator=(const ftrFeatureHitRecord&);
    bool operator==(const ftrFeatureHitRecord&) const;
    bool operator!=(const ftrFeatureHitRecord&) const;
    virtual bool IsEqual(const gdyHitRecord& other)const;

    // Access methods
    uint FeatureId() const;
    uint InstanceId() const;

    // Set methods
    void SetInstanceId(uint instId);

private:

    omuVarrayInt feat_ids; // 32

};

#endif /* ftrFeatureHitRecord_h */