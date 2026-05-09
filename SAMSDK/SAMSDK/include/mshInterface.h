/* -*- mode: c++ -*- */
#ifndef mshInterface_h
#define mshInterface_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes

#include <typTypeTag.h>
#include <gslPoint.h>
#include <clsUid.h>

//
// Constants
//

//
// Class definition
//


class ftrFeatureList;

class mshDiscreteFace;
class mshDiscreteFaceArray;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class mshInterface
{
public:

    // Constructors, Destructor

    mshInterface();
    mshInterface(const mshInterface&);
    mshInterface(const mshDiscreteFace*, const mshDiscreteFace*);

    virtual ~mshInterface();

    // Operators

    bool operator==(const mshInterface&) const;
    bool operator!=(const mshInterface&) const;
    mshInterface& operator=(const mshInterface&);

    // Member functions

        // update using the descriptors and the  given feature
    void Update(const mshDiscreteFace*,
        const mshDiscreteFace*);

    virtual void UpdateIdFromPtr();

    void GetInterfaceData(const mshDiscreteFace*& df1,
        const mshDiscreteFace*& df2) const;

    void Rewire(const mshDiscreteFaceArray* dfl);

    // update using the descriptors and the  given feature.
    // return true is update is successful.
    bool Update(ftrFeatureList* fl,
        uint id,
        const mshDiscreteFaceArray* dfl);

    double AdjustDistance() const { return adjustDistance; }

    // simple validity test
    bool IsValid() const;

    uint GetFaceId() const { return faceId; }
    uint GetFirstCellId() const { return cellId1; }
    uint GetSecondCellId() const { return cellId2; }


    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    mshInterface* DeepCopy() const;



private:

    // the two discrete entities that make the interface
    // The first one should be set to the finer one, so later it can 
    // be used as the slave in tie conatct
    const mshDiscreteFace* interface[2];

    // support for persistency
    uint faceId;
    uint cellId1;
    uint cellId2;

    int       _acisVersion;
    gslPoint _facePoint;
    gslPoint _cell1Point;
    gslPoint _cell2Point;

    //HACK: mixed dimension will get rid of this
    uint gmPid;

    // distance to adjust slave to master
    double adjustDistance;


public:

    // Messaging/Database interface
    mshInterface(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef mshInterface_h