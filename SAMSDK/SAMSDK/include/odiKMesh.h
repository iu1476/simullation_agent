/* -*- mode: c++ -*- */
#ifndef odiKMesh_h
#define odiKMesh_h

// Begin Local includes

#include <bmeMesh.h>

#include <odiKModelShortcut.h>

#include <odiKTypes.h>
#include <odiKTypeTable.h>

#include <dtuDatumContainer.h>
#include <dtuDatumEnums.h>
#include <odiKElementArgList.h>
#include <rgnCSetDataList.h>
#include <rgnCResEnum.h>
#include <odiKSubsetStruct.h>
#include <nexDynamicCast.h>
#include <cowArrayCOW.h>
#include <cowBtreeString2ListInt.h>
#include <cowIntTableString.h>
#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class dtuDatum;
class dtuDatumCsys;

// Class definition for odiKMesh

class odiKMesh : public bmeMesh
{
    friend class odiKModel;

public:

    odiKMesh(const odiKModelShortcut& modelSC, int meshIndex);

    odiKMesh();
    odiKMesh(const odiKMesh&);
    ~odiKMesh();

    // Class methods
    int MeshIndex() const { return meshIndex; }
    int NumUserElements() const;
    uint NumRegion() const { return numRegion; }

    // Load nodes and elements from user generated (non-odb) orphan mesh
    void DefineNodes(bmeNodeData& nodes);
    void DefineElements(odiKElementArgList& elements);

    // This method accepts element connectivities in mesh index form rather 
    // than user label form
    void DefineElementsFromMeshIndices(odiKElementArgList& elements);
    void addNodes(const cowListInt& labels,
        const cow2DArrayDouble& coords,
        ddrDdbContainer& ddbCont,
        const QString& setName = QString(),
        bool unsorted = false);
    void addElements(const QString& type,
        const cowListInt& labels,
        const cow2DArrayInt& connectivity,
        ddrDdbContainer& ddbCont,
        const QString& userType = QString(),
        const QString& setName = QString());

    void addElements(const odiKElementArg& elArg,
        ddrDdbContainer& ddbCont,
        const QString& setName = QString(),
        bool useNodeIndices = false);

    rgnCSetData Elset(const QString& name,
        const cowListInt& setmembers,
        bool isInternal);
    int Set(const rgnCSetData& nsetData);// from a different database
    rgnCSetData Nset(const QString& name,
        const cowListInt& setmembers,
        bool isInternal,
        bool isUnsorted = false);
    rgnCSetData Surface(const QString& name,
        const odiKSubsetStructList& subsets,
        bool isInternal);
    void CreateInternalElements(const QString& elemType,
        int elementLabel,
        int nodeLabel,
        rgnCSetData& inputSet,
        ddrDdbContainer& ddbCont);
    const rgnCSetData& ConstSetData(const QString& setName,
        resSetTypeEnm setType) const;
    bool hasSet(const QString& setName, resSetTypeEnm setType) const;
    rgnCSetData modifyElementSetLabels(const QString& setName,
        const cowListInt& labels,
        bool internal = false,
        bool unsorted = false);
    rgnCSetData modifySurfaceSetLabels(const QString& setName,
        const odiKSubsetStructList& subsets,
        bool internal = false);
    rgnCSetData modifyNodeSetLabels(const QString& setName,
        const cowListInt& labels,
        bool internal = false,
        bool unsorted = false);

    odiKModelShortcut ModelShortcut() const { return modelSC; }

    // parallel V2 coding - retrieve set container for shortcuts
    const rgnCSetDataList& ConstSetData() const { return setList; }
    rgnCSetDataList& SetData() { return setList; }

    // This indicates whether the mesh contains any supported elements
    bool HasSupportedShape() const;

    // Keep track of whether mesh has any elements that can be
    // swept or extruded.
    bool CanSweep() const { return  canSweep; }
    bool CanExtrude() const { return  canExtrude; }
    bool HasAnalyticalRigidSurface() const { return hasAnalyticalRigidSurface; }
    bool HasTwistedElement() const { return hasTwistedElement; }
    bool Has2DElement() const { return has2DElement; }
    bool HasDiscrete2DElement() const { return hasDiscrete2DElement; }
    bool HasCaxaElement() const { return hasCaxaElement; }
    bool HasBeamLikeElement() const { return hasBeamLikeElement; }
    bool HasContinuumShell() const { return hasContinuumShell; }
    bool HasAxisymShellElement() const { return hasAxisymShellElement; }
    bool Has2DAxiSymmetricElements() const { return has2DAxiSymmetricElements; }

    virtual typTypeTag DynTypeId() const;
    static typTypeTag  TypeId() { return  TYP_TIX_odiKMesh; }

    // DDB interface stuff
    virtual odiKMesh* Copy() const;

    // Datums
    void CreateDatumCsys(const QString& name,
        const gslPoint& origin,
        const gslVector& xAxis,
        const gslVector& yAxis,
        const gslVector& zAxis,
        dtuDatumCsysType type);
    void CreateDatumCsys(const QString& name,
        const dtuDatumCsys& objectToCopy);
    void DeleteDatumCsys(const QString& name);
    dtuDatumContainer& GetDatums() { return datums; }
    const dtuDatumContainer& ConstGetDatums() const { return datums; }
    QString datumNameFromID(int datumId) const;

public: // Database interface

    odiKMesh(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

protected:

    int meshIndex; // 240, 60
    uint numRegion; // 244£¬61

    // This reference is needed to obtain the odb file descriptor
    odiKModelShortcut modelSC; // 248

    // Now a 3D mesh may have 2D element
    bool canSweep, // 280
        canExtrude, // 281
        hasAnalyticalRigidSurface, // 282
        hasTwistedElement, // 283
        has2DElement, // 284
        hasDiscrete2DElement, // 285
        hasCaxaElement, // 286
        hasBeamLikeElement, // 287
        hasContinuumShell, // 288
        hasAxisymShellElement, // 289
        // exclude internal and ars elements	
        has2DAxiSymmetricElements; // 290

    rgnCSetDataList setList; // 296

        // Datums
    dtuDatumContainer datums; // 376
    cowIntTableString datumID2Name; // 448

    cowBtreeString2ListInt setMap; //464

    bool mapUpdated; // 512

    void InitializeDatumMap();

    void SetTestFlag(const bmeElementClass* clsPtr);

    // This creates any set or surface (including mixed surfaces)
    rgnCSetData AnySet(const QString& name,
        const odiKSubsetStructList& subsetStructList,
        resSetTypeEnm type,
        bool internal,
        bool unsorted = false);

    void modifySetSubsets(rgnCSetData& set,
        resSetTypeEnm type,
        const odiKSubsetStruct& subsetStruct,
        bool internal = false,
        bool unsorted = false);
    int getSetIndex(const QString& setName,
        resSetTypeEnm type) const;

    void loadSetsMap();
private:

    clsUid m_ClsUid; // 520
};

COWARRAYCOW2_DECL(odiKMesh, cowVirtual);

#endif // #ifndef odiKMesh_h