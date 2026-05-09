/* -*- mode: c++ -*- */
#ifndef odiKPart_h
#define odiKPart_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <QString>
#include <cowArrayCOW.h>
#include <bdoTypes.h>
#include <omuPrimEnum.h>
#include <odiKTypeTable.h>
#include <ptoCPartAttributeList.h>
#include <odiKModelShortcut.h>
#include <shpAnalyticSurface.h>
#include <odiKRigidBodyList.h>
#include <clsUid.h>
#include <clsIntCOW.h>

//
// SECTION: Forward declarations
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class ptoCSectionAssignment;
class ptoCMaterialOrientation;
class ptoCBeamOrientation;
class ptoCConnectorOrientation;

typedef omuPrimEnum<bdoSpace, 2> bdoSpacePE;      // Objects 1-instances already
typedef omuPrimEnum<bdoAnalysis, 2> bdoAnalysisPE;// used in ptsK_SymConst

//
// SECTION: Class definition for odiKPart
//

class odiKPart
{
public:
    odiKPart(odiKModelShortcut& modelSC,
        const QString& partName,
        bdoSpace partSpace = bdo_Unknown_Space,
        bdoAnalysis partType = bdo_Unknown_Analysis);
    ~odiKPart();
    virtual odiKPart* Copy() const;

    //
    // Class methods
    //
    const odiKModelShortcut& ModelShortcut() const;

    inline const QString& PartName() const;
    inline bdoSpace PartSpace() const;
    inline bdoAnalysis PartType() const;
    inline void SetPartType(bdoAnalysis type);
    inline void SetPartSpace(bdoSpace space);

    bool operator == (odiKPart& rhs);
    bool operator != (odiKPart& rhs);

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId() { return TYP_TIX_odiKPart; }
    QString TypeName() const;

    inline void SetMeshIndex(const int index);
    inline int GetMeshIndex() const;
    inline bool hasMesh() const;

    void AssignSection(const ptoCSectionAssignment& sectionAssign, const ddrDdbContainer& ddbCont);
    const ptoCSectionAssignment& ConstGetSectionAssignment(int index) const;

    int NumSectionAssignments() const { return sectionAssignments.Size(); }

    ptoCPartAttributeList& GetSectionAssignment() { return sectionAssignments; }
    const ptoCPartAttributeList& ConstGetSectionAssignment() const { return sectionAssignments; }

    void AssignMaterialOrientation(const ptoCMaterialOrientation& orient, const ddrDdbContainer& ddbCont);
    ptoCPartAttributeList& GetMaterialOrientation() { return materialOrientations; }
    const ptoCPartAttributeList& ConstGetMaterialOrientation() const { return materialOrientations; }

    void AssignRebarOrientation(const ptoCMaterialOrientation& orient, const ddrDdbContainer& ddbCont);
    ptoCPartAttributeList& GetRebarOrientation() { return rebarOrientations; }
    const ptoCPartAttributeList& ConstGetRebarOrientation() const { return rebarOrientations; }

    void AssignBeamOrientation(const ptoCBeamOrientation& orient, const ddrDdbContainer& ddbCont);
    ptoCPartAttributeList& GetBeamOrientation() { return beamOrientations; }
    const ptoCPartAttributeList& ConstGetBeamOrientation() const { return beamOrientations; }

    void AssignConnectorOrientation(const ptoCConnectorOrientation& conorient, const ddrDdbContainer& ddbCont);

    ptoCPartAttributeList& GetConnectorOrientation()
    {
        return connectorOrientations;
    }

    const ptoCPartAttributeList& ConstGetConnectorOrientation() const
    {
        return connectorOrientations;
    }

    QString SolverInput() const { return solverInput; }
    void SetSolverInput(const QString& kwd) { solverInput = kwd; }

    void AssertValidARS() const;

    bool hasAnalyticSurface() const
    {
        return analyticSurface.HasValue();
    }

    const shpAnalyticSurface& ConstGetAnalyticSurface() const;

    shpAnalyticSurface& GetAnalyticSurface();

    void SetAnalyticSurface(shpAnalyticSurface* ars)
    {
        analyticSurface = ars;
    };
    odiKRigidBodyList& GetRigidBodies()
    {
        return rigidBodies;
    }

    const odiKRigidBodyList& ConstGetRigidBodies() const
    {
        return rigidBodies;
    }
    QString GetArsElementType() const;
    QString GetRnodeElementType() const;
public: // Database interface
    odiKPart(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void CowDtor(clsIntCOW* cow);

protected:
    odiKModelShortcut modelSC; // 8, 1
    QString partName; // 40, 5; 48, 6
    bdoSpacePE partSpace; // 56
    bdoAnalysisPE partType; // 112
    ptoCPartAttributeList sectionAssignments; // 168
    ptoCPartAttributeList materialOrientations; // 232
    ptoCPartAttributeList rebarOrientations; // 296
    ptoCPartAttributeList beamOrientations; // 360
    ptoCPartAttributeList connectorOrientations; // 424
    QString solverInput; // 488, 61; 496, 62
    shpAnalyticSurfaceCOW analyticSurface; // 504
    odiKRigidBodyList rigidBodies; // 520

    odiKPart(const odiKPart& copy);
    void VerifyRegion(const rgnCRegion& region, const ddrDdbContainer& ddbCont);

private:
    int meshIndex; // 568, 142

    clsUid m_ClsUid; // 576
};

//
// SECTION: Inlines
//

inline const QString& odiKPart::PartName() const
{
    return  partName;
}

inline bdoSpace odiKPart::PartSpace() const
{
    return  partSpace;
}

inline bdoAnalysis odiKPart::PartType() const
{
    return  partType;
}

inline void odiKPart::SetPartType(bdoAnalysis type)
{
    partType.SetValue(type);
}

inline void odiKPart::SetPartSpace(bdoSpace space)
{
    partSpace.SetValue(space);
}

inline const odiKModelShortcut& odiKPart::ModelShortcut() const
{
    return  modelSC;
}

inline void odiKPart::SetMeshIndex(const int index)
{
    meshIndex = index;
}

inline int odiKPart::GetMeshIndex() const
{
    return meshIndex;
}

inline bool odiKPart::hasMesh() const
{
    return (meshIndex >= 0);
}

// instantiators for class odiKPart
COWARRAYCOW2_DECL(odiKPart, cowVirtual);

#endif // #ifndef odiKPart_h