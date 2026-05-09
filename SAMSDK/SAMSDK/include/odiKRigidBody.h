/* -*- mode: c++ -*- */
#ifndef odiKRigidBody_h
#define odiKRigidBody_h

// Begin Local includes
#include <rgnCRegion.h>
#include <rgnCSetData.h>
#include <omuPrimEnum.h>
// SECTION: Forward declarations

// SECTION: Class definition for odiKRigidBody

class odiKRigidBody
{
public:
    odiKRigidBody(const rgnCSetData& rn);// required argument..

    odiKRigidBody();//needed for 1-D ArrayList
    odiKRigidBody(const odiKRigidBody& rhs);
    odiKRigidBody& operator=(const odiKRigidBody& rhs);

    bool operator==(const odiKRigidBody&) const;//for cow_ListCmp
    bool operator!=(const odiKRigidBody&) const;//for cow_ListCmp
    void AssertValid() const;//consistency check
    odiKRigidBody* Copy() const;
    
    enum PositionEnm 
    {
        INPUT,
        CENTER_OF_MASS
    };

    // Data members
    rgnCSetData referenceNodeSet; // 8 input file permits entry of a node_label or node_set
    rgnCRegion elements; // 200
    rgnCRegion tieNodes; // 320
    rgnCRegion pinNodes; // 440
    rgnCSetDataCOW analyticSurfaceSet; // 560 rigid body *MAY* have an analyticSurface
    PositionEnm position; // 576, 144
    bool isothermal; // 580

    // Default methods
    static inline PositionEnm positionDef();
    static inline bool isothermalDef();

    // command string methods
    static const char* positionCmd();
    static const char* isothermalCmd();
    static const char* referenceNodeCmd();
    static const char* elsetCmd();
    static const char* pinNodeSetCmd();
    static const char* tieNodeSetCmd();


    // ODB database interface
    odiKRigidBody(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


private:
    rgnCSetData copyNodeSet(const odiKRigidBody& rhs); // for copy and assignment

    clsUid m_ClsUid;
};

COWCOW_DECL(odiKRigidBody);

typedef omuPrimEnum<odiKRigidBody::PositionEnm, 1> odiKRigidBodyPositionConst;

// Default methods implementation

inline odiKRigidBody::PositionEnm odiKRigidBody::positionDef()
{
    return odiKRigidBody::INPUT;
}

inline bool odiKRigidBody::isothermalDef()
{
    return false;
}

#endif // #ifndef odiKRigidBody_h