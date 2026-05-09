/* -*- mode: c++ -*- */
#ifndef skcRelation_h
#define skcRelation_h

//
// Includes
//
// Begin local includes

#include <typTypeTag.h>

#include <clsUid.h>
#include <omuPrimEnum.h>

// End local includes

class skcSketch;
class skcEntity;
class omiBlkBitVect;
typedef void dnode;

class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

enum skcMatch
{
    skc_FULL,
    skc_PARTIAL,
    skc_NONE
};

enum skcRelationStatus 
{
    skc_Valid,
    skc_Invalid
};

typedef omuPrimEnum<skcRelationStatus, 1> skcRelationStatusConst;
//
// Base class definition
//

class skcRelation
{
public:
    // so only Sketch can assign id
    friend class skcSketch;
    // Constructors, Destructor
    skcRelation();
    skcRelation(const skcRelation&);
    virtual ~skcRelation();

    virtual bool Drawable() const = 0;

    virtual int GetNmrEntities()const = 0;
    virtual const skcEntity* ConstGetEntity(int i)const = 0;

    // find if the relation refers to any vertex of geom in the specified list
    skcMatch RefersTo(const skcSketch& sketch,
        const omiBlkBitVect& vertIds,
        const omiBlkBitVect& geomIds)const;

    // Member functions
    int GetID() const;
    void SetID(int id);
    dnode* GetDcmNode()const;
    void SetDcmNode(dnode* node);

    void SetStatus(skcRelationStatus st) { _status = st; }
    skcRelationStatus GetStatus()const { return _status; }

    // messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    // Variables.  MUST be declared const since they're public

        //new database functions
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcRelation(const clsReadVisitor& rv);//new constructor for database

protected:

private:
    dnode* _dnode; // 8, 1
    int _id; // 16, 4
    skcRelationStatus _status; // 20, 5

private:
    clsUid m_ClsUid;

};
#endif  // #ifdef skcRelation_h