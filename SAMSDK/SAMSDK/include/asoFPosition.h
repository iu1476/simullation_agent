/* -*- mode: c++ -*- */
#ifndef asoFPosition_h
#define asoFPosition_h

//
// Includes
//


// Begin local includes
#include <ftrFeature.h>
#include <QString>
#include <clsxpListInt.h>
#include <omuPrimEnum.h>
#include <typTypeTag.h>
#include <clsUid.h>

//
// Constants
//

//
// Forward Declarations
//
class gslMatrix;
class gslFace;
class gslStLine;
class gslPlane;
class gslDot;

class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//

class asoFPosition : public ftrFeature
{
public:

    enum asoFPositionType
    {
        CONS_MATE,
        CONS_ALIGN,
        CONS_CONTACT
    };

    // Constructors

    asoFPosition(ftrFeatureList* fl, uint instId);

    // Destructor

    virtual ~asoFPosition();


    // Copy
    virtual ftrFeature* Copy() const;

    // Operators 

    asoFPosition& operator=(const asoFPosition&);
    bool operator==(const asoFPosition&) const;
    bool operator!=(const asoFPosition&) const;

    // Member functions

    virtual void SetOutOfDate(bool outofdate = true, bool updateTime = true);
    virtual int GetEditedInstance(bool geometry_change) const;
    virtual bool IsSatisfied();

    ///
    // Suppresses the position feature.
    //
    // user_supp - Flag to indicate if the feature is suppressed by the user
    //             or not.
    //
    void Suppress(bool user_supp = true);

    void Resume();


    uint GetParentInstId() const { return _instId; };
    cowListInt GetFixedParentInstIds() const { return _fixedInstIds; };
    virtual bool Regenerate(ftrFeatureList*);
    virtual QString GetDescription()const;
    virtual QString GetSpecDescription() const;
    virtual bool EditableInLockedList() const;

    virtual bool OK() const;
    virtual void UpdateTimeStamps();
    virtual FeatureWeight GetWeight() const { return ftr_ZERO; }

    bool IsDetachable() const;

    int GetCollectorId() const;


    void AddToGraph(depGraph& g) const;


protected:

    void ApplyTransform(const gslMatrix& delta);
    void AppendParents(const gslPlane* plane);
    void AppendParents(const gslStLine* edge);
    void AppendParents(const gslDot* dot);

    cowListInt FindParentInstIds(const ftrFeatureList& flist, int featId);
    QString CreateName() const;

    bool CheckCorrectOrder();

    void CheckMovableAndFixedInstances() const;

    uint _instId; // 456, 114
    clsxpListInt _fixedInstIds; // 464
    asoFPositionType _type; // 504, 126

public:

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    asoFPosition(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

typedef omuPrimEnum<asoFPosition::asoFPositionType, 1> asoFPositionTypeConst;

#include <ftrAccessor.h>
typedef ftrAccessor<asoFPosition>asoFPositionAC;

#endif  // #ifdef asoFPosition_h