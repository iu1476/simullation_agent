/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odiKPartInstance.h
//
// Description:
//

#ifndef odiKPartInstance_h
#define odiKPartInstance_h

// Begin Local includes

#include <odiKBaseInstance.h>
#include <odiKPart.h>
#include <odiKRigidBodyList.h>
#include <odiKSubsetStruct.h>
#include <clsUid.h>
#include <ptoCPartAttributeList.h>
#include <rgnCSetDataList.h>
#include <cowBtreeString2ListInt.h>
#include <shpAnalyticSurface.h>
// SECTION: Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class ptoCSectionAssignment;
class ptoCConnectorOrientation;
class odiKMesh;
class shpAnalyticRigidSurfaceData;
// SECTION: Class definition for odiKPartInstance

class odiKPartInstance : public odiKBaseInstance
{
public:
    odiKPartInstance(const odiKModelShortcut& modelShortcut,
        const odiKAssemblyShortcut& _assemblyParent,
        const QString& _partInstanceName,
        const QString& _partName,
        int _meshIndex,
        const cowListFloat& _transform,
        int sectorIndex = 0); // 0 based with datum sector index as 0
    virtual ~odiKPartInstance();
    virtual odiKBaseInstance* Copy() const;

    odiKMesh& Mesh();
    const odiKMesh& ConstMesh() const;
    int MeshIndex() const { return meshIndex; }

    const odiKPart& ConstPart() const;
    odiKPart& GetPart();
    // Assembly flag
    bool IsAssemblyInstance() const { return sectorIndex == -1; }

    int Set(const rgnCSetData& nsetData);// from a different database

    rgnCSetData Nset(const QString& name,
        const cowListInt& setmembers,
        bool internal,
        bool unsorted = false);
    rgnCSetData Elset(const QString& name,
        const cowListInt& setmembers,
        bool internal);
    rgnCSetData Surface(const QString& name,
        const odiKSubsetStructList& subsets,
        bool internal);
    bool hasSet(const QString& name, resSetTypeEnm type) const;
    const rgnCSetData& SetData(const QString& setName, resSetTypeEnm setType) const;
    rgnCSetDataList& SetData() { return setList; }
    const rgnCSetDataList& ConstSetData() const { return setList; }

    void AssignSection(const ptoCSectionAssignment& sectionAssign,
        const ddrDdbContainer& ddbCont);
    const ptoCSectionAssignment& ConstGetSectionAssignment(int index) const;

    int NumSectionAssignments() const { return sectionAssignments.Size(); }

    ptoCPartAttributeList& GetSectionAssignment() {
        return sectionAssignments;
    }
    const ptoCPartAttributeList& ConstGetSectionAssignment() const {
        return sectionAssignments;
    }

    void AssignMaterialOrientation(const ptoCMaterialOrientation& orient, const ddrDdbContainer& ddbCont);
    
    ptoCPartAttributeList& GetMaterialOrientation() 
    {
        return materialOrientations;
    }

    const ptoCPartAttributeList& ConstGetMaterialOrientation() const 
    {
        return materialOrientations;
    }

    void AssignRebarOrientation(const ptoCMaterialOrientation& orient, const ddrDdbContainer& ddbCont);
    
    ptoCPartAttributeList& GetRebarOrientation() 
    { 
        return rebarOrientations; 
    }

    const ptoCPartAttributeList& ConstGetRebarOrientation() const 
    {
        return rebarOrientations;
    }

    void AssignBeamOrientation(const ptoCBeamOrientation& orient, const ddrDdbContainer& ddbCont);
    
    ptoCPartAttributeList& GetBeamOrientation() 
    { 
        return beamOrientations; 
    }
    
    const ptoCPartAttributeList& ConstGetBeamOrientation() const 
    {
        return beamOrientations;
    }

    void AssignConnectorOrientation(const ptoCConnectorOrientation& conorient, const ddrDdbContainer& ddbCont);
    
    ptoCPartAttributeList& GetConnectorOrientation() 
    {
        return connectorOrientations;
    }

    const ptoCPartAttributeList& ConstGetConnectorOrientation() const 
    {
        return connectorOrientations;
    }

    odiKRigidBodyList& GetRigidBodies() 
    {
        return rigidBodies;
    }

    const odiKRigidBodyList& ConstGetRigidBodies() const 
    {
        return rigidBodies;
    }

    virtual bool IsPartInstance() const;

    static typTypeTag TypeId() { return TYP_TIX_odiKPartInstance; }
    virtual typTypeTag DynTypeId() const;
    virtual QString TypeName() const;

    void SetSolverInput(const QString& kwd) { solverInput = kwd; }
    QString SolverInput() const { return solverInput; }
    void AssertValidARS() const;
    QString GetArsElementType() const;
    QString GetRnodeElementType() const;
    bool hasAnalyticSurface() const { return analyticSurface.HasValue(); }
    const shpAnalyticSurface& ConstGetAnalyticSurface() const;
    shpAnalyticSurface& GetAnalyticSurface();
    void SetAnalyticSurface(shpAnalyticSurface* ars) { analyticSurface = ars; };
    void SetAnalyticSurfaceFromOldArs(const shpAnalyticRigidSurfaceData& oldProfile);

public: // Database interface
    odiKPartInstance(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void CowDtor(clsIntCOW* cow);

private:
    void loadSetsMap();

protected:
    odiKPartInstance(const odiKPartInstance& copy);
    void VerifyRegion(const rgnCRegion& region, const ddrDdbContainer&);

    rgnCSetData AnySet(const QString& name,
        const odiKSubsetStructList& subsetStructList,
        resSetTypeEnm type,
        bool internal,
        bool unsorted = false);
    // Data members
    int meshIndex; // 192, 48
    int sectorIndex; // 196, 49
    rgnCSetDataList setList; // 200
    ptoCPartAttributeList sectionAssignments; // 280
    ptoCPartAttributeList materialOrientations; // 344
    ptoCPartAttributeList rebarOrientations; // 408
    ptoCPartAttributeList beamOrientations; // 472
    ptoCPartAttributeList connectorOrientations; // 536
    QString solverInput; // 600
    shpAnalyticSurfaceCOW analyticSurface; // 616
    odiKRigidBodyList rigidBodies; // 632
    cowBtreeString2ListInt setMap; // 680
    bool isSetLoaded; // 728

private:

    clsUid m_ClsUid; // 736
};

COWCOW2_DECL(odiKPartInstance, cowVirtual);

#endif // #ifndef odiKPartInstance_h