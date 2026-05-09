/* -*- mode: c++ -*- */
#ifndef ptoCSectionAssignment_h
#define ptoCSectionAssignment_h

// Begin local includes

#include <clsTypeAdapter.h>
#include <clsUid.h>
#include <QString>
#include <ptoCPartAttribute.h>
#include <rgnCRegion.h>
#include <typTypeTag.h>
#include <gslPersistentVector.h>

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition
class ptoCSectionAssignment : public ptoCPartAttribute
{
public:
    ptoCSectionAssignment();
    ptoCSectionAssignment(const rgnCRegion&, const QString&, double offset = 0);

    enum ptoCOffsetDefinition 
    {
        MIDDLE_SURFACE, TOP_SURFACE, BOTTOM_SURFACE,
        SINGLE_SURFACE, MULTIPLE_SURFACE, OFFSET_FIELD, GEOMETRY_DEFINED
    };

    enum ptoCThicknessAssignment 
    {
        FROM_SECTION, FROM_GEOMETRY
    };

    enum methodEnm { N1_COSINES, CSYS, VECTOR };
    enum typeEnm { UNIFORM, FIELD };

    virtual ptoCPartAttribute* Copy() const;
    virtual const rgnCRegion& RegionRef() const;
    virtual rgnCRegion& RegionRef();
    virtual void AssertValid() const;

    void Suppress(const QString& stamp);
    void Resume();
    virtual bool IsSuppressed() const { return suppress; }
    QString SuppressionStamp() const { return suppressionStamp; }

    rgnCRegion region;
    QString sectionName, offsetField, offset1Field, offset2Field;
    double offset;
    gslPersistentVector offset1Vector;
    gslPersistentVector offset2Vector;

    ptoCOffsetDefinition offsetType;
    typeEnm offset1Type;
    typeEnm offset2Type;

    ptoCThicknessAssignment thicknessAssignment;



    methodEnm n1method;
    typeEnm n1type;
    gslPersistentVector n1;
    QString n1field;

    bool suppress;


    // Upon suppressing a connector section assignment, its 
    // orientation is suppressed.  An internal tag is set on both
    // the assignment and orientation to identify the relationship.
    // 
    // Connector orientations can only be suppressed internally.
    //
    // This parameter has no meaning if "suppress" is false
    QString suppressionStamp;

    static const char* regionCmd();
    static const char* sectionNameCmd();
    static const char* thicknessAssignmentCmd();
    static const char* offsetCmd();
    static const char* offset1VectorCmd();
    static const char* offset2VectorCmd();

    static const char* offsetFieldCmd();
    static const char* offset1FieldCmd();
    static const char* offset2FieldCmd();
    static const char* offsetTypeCmd();
    static const char* offset1TypeCmd();
    static const char* offset2TypeCmd();

    static const char* suppressCmd();
    static const char* resumeCmd();

    static const char* n1methodCmd();
    static const char* n1typeCmd();
    static const char* n1Cmd();
    static const char* n1fieldCmd();

    static const char* suppressedCmd();

    static inline double offsetDef();

public:
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    static void* Ctor(clsReadVisitor& rv);
    ptoCSectionAssignment(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};
typedef omuPrimEnum<ptoCSectionAssignment::ptoCOffsetDefinition, 1> ptoCOffsetDefinitionConst;
typedef omuPrimEnum<ptoCSectionAssignment::ptoCThicknessAssignment, 1> ptoCThicknessAssignmentConst;
typedef omuPrimEnum<ptoCSectionAssignment::methodEnm, 1> ptoCBeamOriMethodConst;
typedef omuPrimEnum<ptoCSectionAssignment::typeEnm, 1> ptoCBeamOriTypeConst;

CLSTYPEADAPTER_DECL(ptoCSectionAssignment, ptoCSectionAssignmentAdapter);

inline double ptoCSectionAssignment::offsetDef()
{
    return 0.0;
}
#endif
