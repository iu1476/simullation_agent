/* -*- mode: c++ -*- */
#ifndef asoFCollector_h
#define asoFCollector_h

//
// Includes
//

// Begin local includes
#include <gslPersistentVector.h>
#include <gslPersistentMatrix.h>
#include <ftrFeature.h>
#include <clsxp1DArrayListInt.h>

#include <typTypeTag.h>
#include <asoFTransformData.h>
#include <clsUid.h>


//
// Constants
//

//
// Forward Declarations
//
class aioostream;
class asoFCollector;
class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

/// local class
///
/// asoFCollectorData
///
class asoFCollectorData
{
    friend class asoFCollector;
public:
    // build from a collector
    asoFCollectorData(const asoFCollector* c);

private:
    // no need for _instId
    gslPoint _transPoint;
    gslVector _rotAxis;
    gslVector _transAxis;
    int _tdof;
    int _rdof;
};

///
/// asoFCollector
///

class asoFCollector : public ftrFeature
{
    friend class asoFCollectorData;

public:

    // Constructors

    asoFCollector(ftrFeatureList* fl, int instId);

    // Destructor

    virtual ~asoFCollector();


    // Copy
    virtual ftrFeature* Copy() const;

    virtual QString GetDescription() const;
    virtual QString GetSpecDescription() const;

    // Member functions
    int GetInstId() const { return _instId; };

    // Set methods
    void SetData(const asoFCollectorData c);
    void Set0TState(const gslPoint& tPoint);
    void Set1TState(const gslVector& tAxis, // maybe gslStLine ?
        const gslPoint& tPoint);
    void Set2TState(const gslVector& normalAxis, // maybe gslPlane ?
        const gslPoint& tPoint);
    void Set3TState();

    void Set0RState();
    void Set1RState(const gslVector& rAxis);
    void Set3RState();

    int GetTransDOF() const { return _tdof; };
    int GetRotDOF() const { return _rdof; };

    bool GetTransAxis(gslVector& axis, gslPoint& point) const;
    bool GetTransPlane(gslVector& axis, gslPoint& point) const;
    bool GetRotAxis(gslVector& axis) const;
    bool GetFixedPoint(gslPoint& point) const;

    // ftrFeature virutals
    virtual bool Regenerate(ftrFeatureList*);
    virtual void UpdateTimeStamps();
    virtual void Print(aioostream&) const;                // print details
    virtual bool OK() const;
    virtual void AddToGraph(depGraph& g) const;
    virtual bool IsDetachable() const; // is feature detachable?
    virtual FeatureWeight GetWeight() const { return ftr_ZERO; }

    // const and non-const access methods
    const cowListInt& ConstraintIds()const { return _constraintIds; }
    void AddConstraint(int featId);
    void RemoveConstraint(int featId);

    bool RegenerateConstraintsTogether()const
    {
        return _regenConstraintsTogether;
    }

    bool& RegenerateConstraintsTogether()
    {
        return _regenConstraintsTogether;
    }

    // returns true if no need to regenerate whole assembly
    // due a translation/rotation. This method will just change
    // the transform
    bool RegenerateTransformOnly();

    const gslMatrix& PreTransform()const { return _preTransform; }
    void SetPreTransform(const gslMatrix& xform) { _preTransform = xform; }

    void AppendTransform(const asoFTransformData& tData);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

private:
    int _instId; // 456, 114
    gslPoint _transPoint; // 464, 58
    gslPersistentVector _rotAxis; // 504, 63
    gslPersistentVector _transAxis; // 552, 69
    int _tdof; // 600, 150
    int _rdof; // 604, 151

    // list of constraints that the collector is responsible for
    clsxp1DArrayListInt _constraintIds; // 608, 152
    bool _regenConstraintsTogether; // 656

    // transformation before any constraints were applied
    gslPersistentMatrix _preTransform; // 664

    // transform data between every constraint.
    // size is numConstraints+1
    asoFArrayTransformDataArray _arrayTransDataArray; // 816

public:

    // Messaging/Database interface
    asoFCollector(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#include <ftrAccessor.h>
typedef ftrAccessor<asoFCollector>asoFCollectorAC;

#endif  // #ifdef asoFCollector_h