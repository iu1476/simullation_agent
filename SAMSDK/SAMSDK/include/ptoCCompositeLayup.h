/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
#ifndef ptoCCompositeLayup_h
#define ptoCCompositeLayup_h

// Begin local includes
#include <clsTypeAdapter.h>
#include <clsUid.h>
#include <clsxp1DArrayListDouble.h>
#include <cowArrayCOW.h>
#include <kseCGeometryShellSection.h>
#include <omuPrimEnum.h>
#include <ptoCCompositePlyCont.h>
#include <ptoCMaterialOrientation.h>
#include <ptoCPartAttribute.h>
#include <ptoCSectionAssignment.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <typTypeTag.h>

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class ptoCCompositeLayup : public ptoCPartAttribute
{
public:
    ptoCCompositeLayup();
    ~ptoCCompositeLayup();

    virtual ptoCPartAttribute* Copy() const;
    virtual const rgnCRegion& RegionRef() const;
    virtual rgnCRegion& RegionRef();
    virtual void AssertValid() const;         // Consistency checking

    enum ptoCElementType { SHELL, CONTINUUMSHELL, SOLID, BEAM };

    bool suppressed; // 24
    bool symmetric; // 25
    QString description; // 32, 4; 40, 5
    QString offsetField; // 48, 6; 56, 7
    ptoCCompositePlyContainer plies; // 64
    ptoCMaterialOrientation orientation; // 184
    kseCGeometryShellSection section; // 984
    ptoCSectionAssignment::ptoCOffsetDefinition offsetType; // 1144, 286
    ptoCSectionAssignment::ptoCThicknessAssignment thicknessAssignment; // 1148, 247
    clsxp1DArrayListDouble offsetValues; // 1152
    rgnCRegionList offsetRegions; // 1200
    ptoCElementType elementType; // 1240, 310

    // static data members
    static const char* nameCmd();
    static const char* containerCmd();
    static const char* constructorCmd();
    static const char* setValuesCmd();
    static const char* sectionCmd();
    static const char* sectionConstructorCmd();
    static const char* orientationCmd();
    static const char* orientationConstructorCmd();
    static const char* descriptionCmd();
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();
    static const char* offsetValuesCmd();
    static const char* offsetRegionsCmd();
    static const char* elementTypeCmd();
    static const char* deletePliesCmd();
    static const char* symmetricCmd();
    static const char* thicknessAssignmentCmd();

    virtual bool IsSuppressed() const { return suppressed; }

    void Suppress();
    void Resume();
    double TotalThickness() const;
    int PlyCount() const;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    static void* Ctor(clsReadVisitor& rv);
    ptoCCompositeLayup(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid; // 1248
};

typedef omuPrimEnum<ptoCCompositeLayup::ptoCElementType, 1> ptoCElementTypeConst;

CLSTYPEADAPTER_DECL(ptoCCompositeLayup, ptoCCompositeLayupAdapter);
COWARRAYCOW2_DECL(ptoCCompositeLayup, cowVirtual);

pntPrettyPrint& operator<<(pntPrettyPrint& pp, const ptoCCompositeLayup* ptr);
pntPrettyPrint& operator<<(pntPrettyPrint& pp, const ptoCCompositeLayup& obj);

#endif