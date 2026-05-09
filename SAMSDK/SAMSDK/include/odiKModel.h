/* -*- mode: c++ -*- */
#ifndef odiKModel_h
#define odiKModel_h

// Begin Local includes
#include <bdoTypes.h>
#include <mdlRepository.h>
#include <mdlModel.h>

#include <odiKElementArgList.h>
#include <odiKModelShortcut.h>
#include <odiKInstanceContainer.h>
#include <odiKAssemblyContainer.h>
#include <odiKPartContainer.h>
#include <odiKMeshContainerFwd.h>
#include <odiKSuppDataContainer.h>
#include <odiKBaseInstanceShortcutTable.h>

#include <dtuDatumContainer.h>
#include <dtuDatumEnums.h>

#include <odiCStepFrameDesc.h>
#include <odiCVariableDesc.h>
#include <odiCEnums.h>
#include <odiKModelSectorDefinition.h>

#include <odiKUtils.h>

#include <ddrModel.h>

#include <cowList.h>
#include <clsxpListString.h>
#include <cowBtreeStringInt.h>
#include <cowIntTableString.h>
#include <cowListUint.h>
#include <cowListFloat.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <cowIntTableInt.h>
#include <rgnCSetDataShortcut.h>

#include <nexExceptionHandling.h>
#include <nexTextException.h>

#include <typTypeTag.h>

#include <clsUid.h>
#include <clsxp1DArrayListInt.h>

//
// SECTION: Forward declarations
//
// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class odiKMesh;
class bmeNodeData;
class dtuDatum;
class odiKAssembly;
class odiKPartInstance;
class dtuDatumCsys;
class gslDot;
class shpArsDataHolder;

// SECTION: Class definition

class odiKModel : public ddrModel
{
private:
    // Shortcut to the model.
    odiKModelShortcut modelSC; // 104, 13

    // ODB file identifier. Should be unique for every ODB.
    // Used to verify that the model in memory is the same as the
    // one on disk.
    int odbFileId; // 136, 34

    // if true orphan meshes with only one part will be read.
    bool onePart; // 140

    // Model sector definition data member
    odiKModelSectorDefinition sectorDefinition; // 144

    // This data member is only used to create temporary strings for WIP.
    QString wipString; // 448, 56; 456, 57

    int createTime; // 464, 116
    int modTime; // 468, 117
    QString createTimeStr; // 472, 59; 480, 60
    QString modTimeStr; // 488, 61; 496, 62

    int odbMajorVersionNum; // 504, 126
    int odbMinorVersionNum; // 508, 127

    QString modelTitle; // 512, 64; 520, 65
    QString analysisVersion; // 528, 66; 536, 67

    double absoluteZero; // 544, 68
    double stefanBoltzmann; // 552, 69
    mdlModel::FormulationEnm waveFormulation; // 560, 140
    QString restartJob; // 568, 71; 576, 72
    QString restartStep; // 584, 73; 592, 74
    int restartIncrement; // 600, 150
    bool endRestartStep; // 604
    QString globalJob; // 608, 76; 616, 77
    bool shellToSolid; // 624

    QString solverInput; // 632, 79; 640, 80

    //Used by AFC to write errors/warnings to the input file
    //before the heading keyword, so that the input file will not run
    QString topLevelSolverInput; // 648, 81; 656, 82

    // Static data member for turning on/off generation of
    // WIP messages for all objects. Used in compFilOdb
    // program. Note that it really only needs to be used
    // on informational WIP messages which will be journaled
    // (e.g. Landmarks, Verbose)
    static bool generateWipMessages;

    odiCStepFrameDescList stepFrameDescList; // 664

    // Should be removed once multiple parts for cyc is supported
    bool tmperalHackFlagForCyclicSymmetry; // 696

    //Should be made a persistent data member in 6-0
    cowListString m_cycSymmTieCons; // 704

protected:
    odiKModel(const odiKModel& model);

    // This is the total number of assemblies (& instances) in whole model.
    int totalNumAssemblyInstance; // 736, 184

    // This is the total number of parts (& instances) in whole model.
    int totalNumPartInstance; // 740, 185
    int numSectorPartInstance; // 744, 186

    // This is the total number of meshes to read from an ODB. It
    // will become the size of the meshContainer.
    int totalNumOdbMesh; // 748, 187

    int numSet; // 752, 188
    int numNodeSet; // 756, 189
    int numElemSet; // 760, 190

    int numUserElem; // 764, 191
    int numTotalElem; // 768, 192
    int numNode; // 772, 193

    int maxNumDim; // 776, 194

    // Map of partInstance path to id. Useful for storing
    // arrays of part data indexed by partInstance
    cowBtreeStringInt partInstancePathToIdMap; // 784

    void GeneratePartInstancePathToIdMap();

    cowIntTableInt partInstanceIdToMeshIdMap; // 800

    odiKBaseInstanceShortcutTableCOW partInstanceSCMap; // 816

    cowIntTableString datumID2Name; // 832

    // Holds all assemblies (not instances, but assemblies)
    odiKAssemblyContainer assemblyContainer; // 848

    // Holds all meshes except meshes
    odiKMeshContainer meshContainer; // 928

    // Holds all parts
    odiKPartContainer partContainer; // 1008

    // Holds all supplemental element data
    odiKSuppDataContainer suppElemDataContainer; // 1088

    dtuDatumContainer datums; // 1160

    bool canSweep; // 1232
    bool canExtrude; // 1233
    bool constructionOk; // 1234

    // This is set to true if a fatal error should be issued
    // if the model contains unsupported elements.
    const bool unsupportedShapeIsFatal; // 1235

    // This is true if the model contains any supported element
    bool hasSupportedShape; // 1236

    // Used to track whether this model's odb file is valid. Set by the VerifyFile
    // method (see below). If this flag is true, then this object should be cleaned up.
    bool isObsolete; // 1237

    // State flags to keep track of when we need to recompute/reload geometry information
    bool needNodeLabel; // 1238
    bool needElemLabel; // 1239

    void InitializeDatumMap();

    void PrintModelSummary() const;

    double avgElemLn; // 1240
    //Vector denoting active degrees of freedom in model cldof.cmn
    clsxp1DArrayListInt dofVec; // 1248

private:
    void GeneratePartInstanceMapInfo(const odiKPartInstance& instance);

public:
    // Does nothing but initialize pointers.
    odiKModel(
        const QString& fileName,
        const QString& modelName,
        const odiKModelShortcut& modelSC,
        bool onlyOnePart,
        bool loadGeometry,
        bool loadSteps,
        bool unsupportedShapeIsFatal
    );

    // Constructor for creating a model from scratch w/o an odb
    odiKModel(
        const QString& fileName,
        const QString& modelName,
        const odiKModelShortcut& modelSC
    );

    // Default constructor - needed for object materialization
    odiKModel();

    // Database interface
    odiKModel(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    // Allocate memory and read data.
    void  ConstructData() const;

    // Static method for turning on/off generation
    // of WIP messages.
    static  void  GenerateWipMessages(bool  value = true);

    // Public destructor.
    ~odiKModel();

    const odiKModelShortcut& ModelShortcut() const { return  modelSC; }

    int OdbFileId() const { return odbFileId; }

    bool IsObsolete() const { return  isObsolete; }
    void SetIsObsolete(bool  isObs) { isObsolete = isObs; }

    bool Ok() const { return constructionOk; }

    // Keep track of whether any element class in model can be swept or extruded.
    bool CanSweep() const { return  canSweep; }
    bool CanExtrude() const { return  canExtrude; }

    // Construction
    odiKPartInstance& PartInstanceFromNodesAndElements(
        const QString& newPartInstanceName,
        bmeNodeData& nodes,
        odiKElementArgList& elements,
        cowListFloat  transform = cowListFloat(),
        bdoSpace space = bdo_3D_Space,
        bdoAnalysis type = bdo_DeformableBody_Analysis);

    odiKPartInstance& PartInstanceFromPart(
        const QString& existingPartName,
        const QString& newPartInstanceName,
        int  meshIndex,
        const cowListFloat& transform,
        int sectorIndex = 0);

    odiKPart& PartFromNodesAndElements(
        const QString& newPartName,
        bmeNodeData& nodes,
        odiKElementArgList& elements,
        int& newMeshIndex,
        bdoSpace space,
        bdoAnalysis type);

    odiKMesh& MeshFromNodesAndElements(
        bmeNodeData& nodes,
        odiKElementArgList& elements,
        int& newMeshIndex);
    odiKMesh& NewEmptyMesh();
    // Data access
    QString analyticPartInstNameFromArsElement(int meshIndex, int classIndex, int elemIndex) const;
    shpArsDataHolder analyticSurface(int meshIndex, int classIndex, int elemIndex) const;
    bool isAnalyticSurfaceExtrudeType(int meshIndex, int classIndex, int elemIndex) const;
    odiKBaseInstanceShortcut MeshIdx2PartSC(int meshIndex) const;
    QString MeshIdx2PartInstName(int meshIndex) const;
    int PartInstId2MeshId(int partInstId) const;
    void UpdateCanExtrude();//extrudable elements may have been added to some mesh.
    int MapPartInstanceSCToId(const odiKBaseInstanceShortcut& partInstanceSC) const;
    odiKBaseInstanceShortcut MapIdToPartInstanceSC(int odbPartInstanceIndex) const;

    odiKAssembly& RootAssembly();
    const odiKAssembly& ConstRootAssembly() const;

    odiKAssembly& Assembly(const QString& assemblyName);
    const odiKAssembly& ConstAssembly(const QString& assemblyName) const;

    const odiKAssemblyContainer& ConstAssemblyContainer() const;
    odiKAssemblyContainer& AssemblyContainer();

    odiKPart& Part(const QString& partName, bdoSpace space, bdoAnalysis type);

    odiKPart& Part(const QString& partName);
    const odiKPart& ConstPart(const QString& partName) const;

    const odiKPartContainer& ConstPartContainer() const;
    odiKPartContainer& PartContainer();

    odiKMesh& Mesh(int meshIndex);
    const odiKMesh& ConstMesh(int meshIndex) const;

    const odiKMeshContainer& ConstMeshContainer() const;
    odiKMeshContainer& MeshContainer();

    // This is needed to interface with the ODB.
    odiKBaseInstanceShortcut OdbHackPartInstIndexToShortcut(int odbPartInstanceIndex) const; // TODO: Obsolete.
    const odiKSuppDataContainer& ConstSuppDataContainer() const;
    odiKSuppDataContainer& SuppDataContainer();


    // Datums
    void CreateDatumCsys(const QString& name,
        const gslPoint&,            // origin
        const gslVector&,           // x-axis
        const gslVector&,           // y-axis
        const gslVector&,           // z-axis
        dtuDatumCsysType typ);

    void CreateDatumCsys(const QString& name,
        const dtuDatumCsys&);
    void DeleteDatumCsys(const QString& name);
    void CreateDatumCsys3Nodes(const QString& name,
        int instance1,
        int instance2,
        int instance3,
        int node1,
        int node2,
        int node3,
        dtuDatumCsysType type,
        bool nodesOnCircle);
    void CreateDatumCsys6dofNode(const QString& name,
        int instanceID,
        int nodeLabel,
        dtuDatumCsysType);

    dtuDatumContainer& GetDatums() { return datums; }
    const dtuDatumContainer& ConstGetDatums() const { return datums; }
    const dtuDatum& Datum(const QString&) const;
    const dtuDatum& Datum(const int&) const;

    // Number of assembly (instances) in whole model.
    int  TotalNumAssemblyInstance() const;
    int  TotalNumAssembly() const;

    // Number of part instances, parts & meshes in whole model
    int  TotalNumPartInstance() const;
    int  TotalNumPart() const;
    int  TotalNumMesh() const;

    int  NumElemSet() const;
    int  NumNodeSet() const;
    int  NumElem() const;
    int  NumUserElem() const;

    int  NumNode() const;

    int  MaxNumDim() const;

    double AvgElemLn() const;
    void SetAvgElemLn(double& AvgElLn);

    void DofVec(cowListInt& dofvec) const { dofvec = dofVec; }
    void SetDofVec(cowListInt& dofvec) { dofVec = dofvec; }

    int  StepNumber(int  stepIndex) const;
    int  StepIndex(int  stepNumber) const;
    int  DefaultStepIndex() const { return NumSteps() - 1; }

    void  SetNeedNodeLabel(bool  flag = true) { needNodeLabel = flag; }
    bool  NeedNodeLabel() const { return  needNodeLabel; }

    void  SetNeedElemLabel(bool  flag = true) { needElemLabel = flag; }
    bool  NeedElemLabel() const { return  needElemLabel; }

    // DNOTE: The step/frame description is stored with the model,
    // as it is a state independent object.
    const odiKModelSectorDefinition& ConstModelSectorDefinition() const { return sectorDefinition; }
    odiKModelSectorDefinition& ModelSectorDefinition() { return sectorDefinition; }

    odiKModelSectorDefinition& DefineCyclicSymmetry(calCSymmetryTypeEnm symType,
        g3dVector ptA,
        g3dVector ptB,
        int numSectors);
    bool  HasSectorDefinition() const { return !tmperalHackFlagForCyclicSymmetry && sectorDefinition.GetSymmetryType() != calC_NONE_SYMMETRY; }
    bool ModelHasElementsRelatedToAxisymmetry() const;

    QString  CreateTime() const { return  createTimeStr; }
    QString  ModifyTime() const { return  modTimeStr; }

    void        SetModelTitle(const QString& mTitle) { modelTitle = mTitle; }
    QString  ModelTitle() const { return  modelTitle; }

    void        SetAnalysisVersion(const QString& aVersion) { analysisVersion = aVersion; }
    QString  AnalysisVersion() const { return  analysisVersion; }

    int  OdbMajorVersionNumber() const { return  odbMajorVersionNum; }
    int  OdbMinorVersionNumber() const { return  odbMinorVersionNum; }

    bool HasSupportedShape() const { return hasSupportedShape; }

    void GenerateOtherPartInstancesFromDatumSector();

    double GetAbsoluteZero() const { return absoluteZero; };
    void SetAbsoluteZero(double az) { absoluteZero = az; }

    double GetStefanBoltzmann() const { return stefanBoltzmann; }
    void SetStefanBoltzmann(double sb) { stefanBoltzmann = sb; }

    mdlModel::FormulationEnm GetWaveFormulation() const
    {
        return waveFormulation;
    }
    void SetWaveFormulation(mdlModel::FormulationEnm wf)
    {
        waveFormulation = wf;
    }

    const QString& GetRestartJob() const { return restartJob; }
    void SetRestartJob(const QString& rj) { restartJob = rj; }

    const QString& GetRestartStep() const { return restartStep; }
    void SetRestartStep(const QString& rs) { restartStep = rs; }

    int GetRestartIncrement() const { return restartIncrement; }
    void SetRestartIncrement(int ri) { restartIncrement = ri; }

    bool GetEndRestartStep() const { return endRestartStep; }
    void SetEndRestartStep(bool ers) { endRestartStep = ers; }

    const QString& GetGlobalJob() const { return globalJob; }
    void SetGlobalJob(const QString& gj) { globalJob = gj; }

    bool GetShellToSolid() const { return shellToSolid; }
    void SetShellToSolid(bool sts) { shellToSolid = sts; }

    QString SolverInput() const { return solverInput; }
    void SetSolverInput(const QString& kwd) { solverInput = kwd; }

    void SetTopLevelSolverInput(const QString& header) { topLevelSolverInput = header; };
    //QString TopLevelSolverInput() const { return topLevelSolverInput; };
    QString TopLevelSolverInput() const;

    void SetCyclicSymmTieConstraints(const cowListString& tieConstraintNames);

    bool HasCyclicSymmetry(const QString& tieConstraintName) const;

    void UpdateNumNodes(int numNodes) { numNode += numNodes; }
    void UpdateNumElements(int numElem) { numTotalElem += numElem; }
    void UpdateNumUserElements(int numElem) { numUserElem += numElem; }

    QString datumNameFromID(const int& datumId) const;

    virtual ddrModel* Copy() const;

    // needed for dynamic casting and repository
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    clsUid m_ClsUid; // 1296
};

inline int odiKModel::TotalNumAssemblyInstance() const
{
    return totalNumAssemblyInstance;
}

inline int odiKModel::TotalNumAssembly() const
{
    return assemblyContainer.Size();
}

inline int odiKModel::TotalNumPartInstance() const
{
    return totalNumPartInstance;
}

inline int odiKModel::TotalNumPart() const
{
    return partContainer.Size();
}

inline int odiKModel::TotalNumMesh() const
{
    return meshContainer.Size();
}

inline int odiKModel::NumElemSet() const
{
    return numElemSet;
}

inline int odiKModel::NumNodeSet() const
{
    return numNodeSet;
}

inline int odiKModel::NumElem() const
{
    return numTotalElem;
}

inline int odiKModel::NumUserElem() const
{
    return numUserElem;
}

inline int odiKModel::NumNode() const
{
    return numNode;
}

inline int odiKModel::MaxNumDim() const
{
    return maxNumDim;
}

inline double odiKModel::AvgElemLn() const
{
    return avgElemLn;
}

inline odiKAssembly& odiKModel::RootAssembly()
{
    return assemblyContainer.Get("rootAssembly");
}

inline const odiKAssembly& odiKModel::ConstRootAssembly() const
{
    return assemblyContainer.ConstGet("rootAssembly");
}

inline const odiKAssemblyContainer& odiKModel::ConstAssemblyContainer() const
{
    return  assemblyContainer;
}

inline odiKAssemblyContainer& odiKModel::AssemblyContainer()
{
    return  assemblyContainer;
}

inline const odiKMeshContainer& odiKModel::ConstMeshContainer() const
{
    return meshContainer;
}

inline odiKMeshContainer& odiKModel::MeshContainer()
{
    return meshContainer;
}

inline const  odiKPartContainer&
odiKModel::ConstPartContainer() const
{
    return partContainer;
}

inline odiKPartContainer& odiKModel::PartContainer()
{
    return partContainer;
}

inline const odiKSuppDataContainer& odiKModel::ConstSuppDataContainer() const
{
    return suppElemDataContainer;
}

inline odiKSuppDataContainer& odiKModel::SuppDataContainer()
{
    return suppElemDataContainer;
}

inline odiKAssembly& odiKModel::Assembly(const QString& assemblyName)
{
    return assemblyContainer.Get(assemblyName);
}

inline const odiKAssembly& odiKModel::ConstAssembly(const QString& assemblyName) const
{
    return assemblyContainer.ConstGet(assemblyName);
}

inline odiKPart& odiKModel::Part(const QString& partName)
{
    return partContainer.Get(partName);
}

inline const odiKPart& odiKModel::ConstPart(const QString& partName) const
{
    return partContainer.ConstGet(partName);
}

#endif // #ifndef odiKModel_h