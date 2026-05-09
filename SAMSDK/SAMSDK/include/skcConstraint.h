/* -*- mode: c++ -*- */
#ifndef skcConstraint_h
#define skcConstraint_h

//
// Includes
//
// Begin local includes

#include <typTypeTag.h>
#include <skcRelation.h>
#include <skcEntity.h>
#include <skcTypes.h>
#include <omiIntTableInt.h>
#include <clsxp1DArrayListInt.h>
#include <omuPrimEnum.h>
#include <clsIntCOW.h>

// End local includes

class skcSketch;
class skcVertex;
typedef void dnode;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

typedef omuPrimEnum<skcConstraintType, 1> skcConstraintTypeConst;

//
// Base class definition
//

class skcConstraint : public skcRelation
{
public:
    friend class skcSketch;    // so only Sketch can assign id

    // Constructors, Destructor
    skcConstraint(const skcConstraint&);
    skcConstraint(const skcEntity* entity1, const skcEntity* entity2, skcConstraintType consType, double param_val1 = -1.0, double param_val2 = -1.0);
    skcConstraint(const skcEntity* entity1, const skcEntity* entity2, const skcEntity* entity3, skcConstraintType consType);

    // for equal length
    skcConstraint(const skcVertex* vtx1, const skcVertex* vtx2,
        const skcVertex* vtx3, const skcVertex* vtx4);

    // for fixed
    skcConstraint(const skcEntity* entity1, skcConstraintType consType);

    virtual ~skcConstraint();

    skcConstraint* Copy()const;

    // Member functions
    void RecoverPointersFromIds(skcSketch& sketch);
    virtual int GetNmrEntities()const;
    virtual const skcEntity* ConstGetEntity(int i)const;

    bool RecreateDcmData(skcSketch& sketch);

    bool Drawable() const { return true; }

    // Inquiry functions
    const skcEntity* GetEntity1() const;
    const skcEntity* GetEntity2() const;

    skcConstraintType GetConstraintType()const { return _constraint_type; }

    /// Update geom/vertex ids given a map of old ids to new ids
    void UpdateEntityIds(const omiIntTableInt& geomMap, const omiIntTableInt& vertexMap);

    // Inquire parameter values
    double GetParamVal1() const { return _param_val1; }
    double GetParamVal2() const { return _param_val2; }
    //Set the parameter values...
    void SetParamVal1(double in) { _param_val1 = in; }
    void SetParamVal2(double in) { _param_val2 = in; }

    //Fix parameter value
    void FixParameterValue(skcSketch&);

    bool IsConstrainingAnyOfThese(
        const omiBlkBitVect& geom_ids,
        const omiBlkBitVect& vtx_ids,
        const skcSketch*);
    /// finds if the constraint is satisfied with the current location
    /// of the entities
    bool IsSatisfied()const;
    void setAutoConstrain(bool autocons) { _autoConstrain = autocons; }
    bool IsInternal()const;
    void SetInternal(bool tf) { _isInternal = tf; }

    void AddChildConstraint(int conId);
    int GetChildConstraint(int pos)const;
    cowListInt GetChildren()const;
    // messaging/database interface
    typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    //new database functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcConstraint(const clsReadVisitor& rv);//new constructor for database
    static void CowDtor(clsIntCOW* cow);

private:
    int _entityId1; // 32, 8
    int _entityId2; // 36, 9
    int _entityId3; // 40, 10
    int _entityId4; // 44, 11
    const skcEntity* _entity1; // 48, 6
    const skcEntity* _entity2; // 56, 7
    const skcEntity* _entity3; // 64, 8
    const skcEntity* _entity4; // 72, 9
    typTypeTag _entityType1; // 80, 20 Vertex or Geom
    typTypeTag _entityType2; // 84, 21 Vertex or Geom
    typTypeTag _entityType3; // 88, 22 vertex or geom
    typTypeTag _entityType4; // 92, 23 vertex or geom    
    skcConstraintType _constraint_type; // 96, 24
    double _param_val1; // 104, 13
    double _param_val2; // 112, 14
    bool _param1_fixed; // 120
    bool _param2_fixed; // 121
    bool _autoConstrain; // 122
    bool  _isInternal; // 123
    clsxp1DArrayListInt _childIds;// 128 used while deleting constraints.
private:
    clsUid m_ClsUid;
};

#endif  // #ifdef skcConstraint_h