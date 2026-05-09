/* -*- mode: c++ -*- */
#ifndef odiKAssembly_h
#define odiKAssembly_h

// Begin Local includes
#include <odiKInstanceContainer.h>

#include <odiKAssemblyShortcut.h>
#include <odiKPartInstance.h>
#include <odiKSetStruct.h>

#include <nexDynamicCast.h>

#include <odiKModelShortcut.h>
#include <odiKBaseInstanceShortcut.h>
#include <odiKSubsetStruct.h>
#include <rgnCSetDataList.h>
#include <ptoCPartAttributeList.h>
#include <odiCEnums.h>
#include <rgnCResEnum.h>
#include <cowListString.h>
#include <cowBtreeString2ListInt.h>
#include <cowList.h>

#include <odiKRigidBodyList.h>
#include <odiKPretensSectList.h>
#include <clsUid.h>
#include <clsIntCOW.h>

//
// SECTION: Forward declarations
//
template <class T>
class cowList;
class odiKElementArg;
typedef cowList<odiKElementArg> odiKElementArgList;
class bmeNodeData;
class rgnCSetData;

class odiKAssemblyInstance;
class rgnCRegion;
class dtmCDatumRef;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class ptoCSectionAssignment;
class ptoCConnectorOrientation;

// SECTION: Class definition for odiKAssembly

class odiKAssembly
{
public:
    odiKAssembly(const QString& assemblyName,
        const odiKAssemblyShortcut& assemblySC,
        const odiKModelShortcut& modelSC);

    ~odiKAssembly();
    odiKAssembly* Copy() const;

    const QString& AssemblyName() const { return assemblyName; }
    odiKAssemblyShortcut AssemblyShortcut() const { return assemblySC; }

    odiKInstanceContainer& InstanceContainer() {
        return instanceContainer;
    }
    const odiKInstanceContainer& ConstInstanceContainer() const {
        return instanceContainer;
    }

    const odiKPartInstance& ConstPartInstance(const QString& iName) const {
        return dynamicCastRef(odiKPartInstance,
            instanceContainer.ConstGet(iName));
    }
    odiKPartInstance& PartInstance(const QString& iName) {
        return dynamicCastRef(odiKPartInstance, instanceContainer.Get(iName));
    }

    odiKBaseInstanceShortcut PartInstanceShortcut(const QString& instanceName) const;

    // Set access for DDB API
    const rgnCSetData& Elset(QString name,
        odiKSetStructList sets,
        bool Internal);

    const rgnCSetData& Nset(QString name,
        odiKSetStructList sets,
        bool Internal,
        bool Unsorted = false);
    int Set(const rgnCSetData& nsetData);// from a different database

    const rgnCSetData& Surface(QString name,
        odiKSurfStructList sets,
        bool Internal);
    rgnCSetData modifyElementSetLabels(const QString& setName,
        const odiKSetStructList& setStructs,
        bool internal = false,
        bool unsorted = false);
    rgnCSetData modifySurfaceLabels(const QString& setName,
        const odiKSurfStructList& setStructs,
        bool internal = false);
    rgnCSetData modifyNodeSetLabels(const QString& setName,
        const odiKSetStructList& setStructs,
        bool internal = false,
        bool unsorted = false);

    const rgnCSetDataList& ConstSetData() const { return setList; }
    rgnCSetDataList& SetData() { return setList; }

    // This method is non-const because
    // it may be necessary to load it if set is not already available.
    const rgnCSetData& SetData(const QString& setName, resSetTypeEnm setType);

    bool SetExists(const QString& setName, resSetTypeEnm setType) const;

    const rgnCSetData& ConstSetData(const QString& setName, resSetTypeEnm setType) const;

    void SetAssemblyName(const QString& name) { assemblyName = name; }

    // Assembly set list access methods...
    const cowListString& ElementSets(bool internal = false) const;
    const cowListString& NodeSets(bool internal = false) const;
    const cowListString& SurfaceSets(bool internal = false) const;

    // Assembly mesh creation
    int CreateAssemblyMesh(ddrDdbContainer& ddbCont,
        bmeNodeData& nodes,
        odiKElementArgList& elements);

    int MeshIndex() const { return meshIndex; }
    const odiKMesh& ConstMesh() const;
    odiKMesh& Mesh();

    odiKModelShortcut ModelShortcut() const { return modelSC; }

    void ParseFullSetLabel(
        const QString& fullSetLabel,
        QString& instanceName,
        QString& partialSetLabel) const;

    // Access to set data information from set full name.
    const rgnCSetData& ConstSetDataFromFullName(
        const QString& fullSetName,
        resSetTypeEnm  setType) const;

    static typTypeTag TypeId();
    typTypeTag DynTypeId() const;
    const QString& TypeName() const;

    void AssignSection(const ptoCSectionAssignment& sectionAssign);
    const ptoCSectionAssignment& ConstGetSectionAssignment(int index) const;

    int NumSectionAssignments() const { return m_sectionAssignments.Size(); }

    ptoCPartAttributeList& GetSectionAssignment() {
        return m_sectionAssignments;
    }
    const ptoCPartAttributeList& ConstGetSectionAssignment() const {
        return m_sectionAssignments;
    }

    void AssignConnectorOrientation(const ptoCConnectorOrientation& orient);
    ptoCPartAttributeList& GetConnectorOrientation() {
        return m_connectorOrientations;
    }
    const ptoCPartAttributeList& ConstGetConnectorOrientation() const {
        return m_connectorOrientations;
    }
    odiKRigidBodyList& GetRigidBodies() {
        return m_rigidBodies;
    }
    const odiKRigidBodyList& ConstGetRigidBodies() const {
        return m_rigidBodies;
    }
    odiKPretensionSectionList& GetPretensionSections() 
    {
        return m_pretensionSections;
    }
    const odiKPretensionSectionList& ConstGetPretensionSections() const 
    {
        return m_pretensionSections;
    }
    void SetSolverInput(const QString& kwd) { solverInput = kwd; }
    QString SolverInput() const { return solverInput; }

public: // Database interface

    odiKAssembly(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

protected:

    void modifySetSubsets(const odiKMesh& mesh,
        rgnCSetData& set,
        resSetTypeEnm type,
        const odiKSubsetStruct& subsetStruct,
        bool internal = false,
        bool unsorted = false);

    bool hasSet(const QString& setName, resSetTypeEnm setType) const;
    int getSetIndex(const QString& setName, resSetTypeEnm setType) const;
    void loadSetsMap();

    QString assemblyName; // 8, 1; 16, 2
    odiKAssemblyShortcut assemblySC; // 24
    odiKInstanceContainer instanceContainer; // 56

    odiKAssembly(const odiKAssembly&);

    // For assembly level sets (this scheme will only work
    // in the short term with no nested assemblies)
    rgnCSetDataList setList; // 128
    // Lists to keep element, node and surface sets list.
    // This is only used when there are no steps to allow
    // display group detailing.
    cowListString elementSetList; // 208
    cowListString nodeSetList; // 240
    cowListString surfaceSetList; // 272
    cowListString intElementSetList; // 304
    cowListString intNodeSetList; // 336
    cowListString intSurfaceSetList; // 368

    odiKModelShortcut modelSC; // 400

    int meshIndex; // 432

    ptoCPartAttributeList m_sectionAssignments; // 440
    ptoCPartAttributeList m_connectorOrientations; // 504
    QString solverInput; // 568, 71; 576, 72
    odiKRigidBodyList m_rigidBodies; // 584
    odiKPretensionSectionList m_pretensionSections; // 632

    // This maps from a set name to a list of indices into the setDataList
    // This is a list because different types of sets can use the same
    // label and because we have step dependent sets in which the
    // same label has different meanings depending on the step.
    cowBtreeString2ListInt setMap; // 680

    bool mapUpdated; // 728

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(odiKAssembly, cowVirtual);

#endif // #ifndef odiKAssembly_h
