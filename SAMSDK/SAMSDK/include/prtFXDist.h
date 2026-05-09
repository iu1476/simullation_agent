/* -*- mode: c++ -*- */
#ifndef prtFXDist_h
#define prtFXDist_h

//
// Includes
//


// Begin local includes
#include <gslVector.h>
#include <typTypeTag.h>
#include <idbUtils.h>
#include <omuPrimEnum.h>
#include <clsUid.h>

class gslPlane;
class ftrFeature;
class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Constants
//
// Method types
enum DistMethod
{
    BLIND,
    THRU_ALL
};

//
// Class definition
//

class prtFXDist
{
public:
    // Constructors, Destructor
    prtFXDist(const double);                    // BLIND method

    prtFXDist(const ftrFeature&);                  // THRU_ALL method

    // the only one who should really call next one is ifilt constructor,
    // since it sets the feature, plane and sketch
    prtFXDist() : _ok(false), _flip(false) { }

    ~prtFXDist();

    // Operators 
    bool operator==(const prtFXDist&) const;
    bool operator!=(const prtFXDist&) const;

    // Member functions
    bool Regenerate(const ftrFeatureList* flist,
        const ftrFeature* ownerFeature,
        const gslPlane& plane);

    double Distance() const;
    void SetDistance(const double);

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;

    static typTypeTag TypeId();


    prtFXDist* DeepCopy() const
    {
        return (prtFXDist*)DDBDeepCopyPtr(this, DynTypeId());
    }


    // Variables.  MUST be declared const since they're public

protected:

private:

    bool RegenerateThruAll(const ftrFeatureList* flist,
        const ftrFeature* ownerFeature,
        const gslPlane& plane);

    double                _distance; // 8, 1
    DistMethod            _method; // 16, 4
    bool                  _flip; // 20

    bool                  _ok; // 21


public:

    // Messaging/Database interface
    prtFXDist(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

typedef omuPrimEnum<DistMethod, 1> prtFDistMethodConst;

#endif  // #ifdef prtFXDist_h