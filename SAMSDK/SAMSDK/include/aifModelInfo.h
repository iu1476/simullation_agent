/*   -*- mode: c++ -*-   */
#ifndef aifModelInfo_h
#define aifModelInfo_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifModelInfo
//
// Description: Class containing required model data
//

// Includes

// Begin local includes
#include <aifJob.h>
#include <akwModelInfo.h>
#include <asoKAssembly.h>
#include <cowIntTableInt.h>
#include <cowMapString2Int.h>
#include <cowMapUint2Int.h>
#include <QString>
#include <dtmCDatumRef.h>
#include <ftrFeatureList.h>
#include <kprCTypeUtils.h>


// Forward Declarations
class bmeMesh;


// Class Definition

class aifModelInfo : public akwModelInfo
{
public:

    aifModelInfo(const aifJob& theJob);
    virtual ~aifModelInfo();

    virtual const akwJob& Job() const { return job.ConstGet(); }
    virtual const asoKAssembly* Assy() const { return &assy.ConstGet(); }
    virtual bool V6Format() const;
    virtual bool IsAbaqus() const;
    virtual int AssyElementOffsets(const QString& instName) const;
    virtual int AssyNodeOffsets(const QString& instName) const;
    virtual int GetNewNodeIndex(const QString& instName, bool update = true);
    virtual int GetNewElementIndex(const QString& instName, bool update = true);
    virtual QString InstanceName(int pid) const;
    virtual QString GetOrientationName(const dtmCDatumRef&,
        double rotAngle = 0.,
        QString eoName = "") const;
    virtual void DeleteCache();

    // Retrieve connector element user labels
    cowIntTableInt& GetConnectorLabels() { return connectorElementLabels; }
    const cowIntTableInt& ConstGetConnectorLabels() const { return connectorElementLabels; }

    // Retrieve approximate number of nodes for teaching license
    virtual int TeachingNodes() const { return nodeTotal; }
    virtual const kprCAnalysisProductEnm AnalysisProduct() const;

    virtual bool UseNodeLabels() const;
    virtual bool UseElemLabels() const;

    // static data members
    static const char* RefPtSuffix();
    static const char* AttachmentPtSuffix();

    // Accessor for cached attachment tables
    //   Note that the client should NOT clean up attLineData/attPointData
    //   The aif and akw code will take care of it.
    virtual bool AttachmentDataFromInstance(int instId, utlBtreeInt2Ptr*& attLineData, utlBtreeInt2Ptr*& attPointData) const;

    virtual bool VertexSurfacePairsFromInstance(int instId, const ftrFeatureList& flist, const QString& subName, utlBtreeInt2String*& pairData) const;
    
    virtual void SetAbaqusVersion();

private:
    akwJobCOW job;  //336
    asoKAssemblyCOW assy;   //352
    // todo, 368    akwOptimizationProcessCOW
    bool v6Format; // 344  //384
    bool isAbaqus; // 344  //384

    cowMapString2Int assyElementOffsets; // 392
    cowMapString2Int assyNodeOffsets; // 416

    // For the v5.x assembly node/element numbering
    int nextNodeIndex, nextElemIndex; // 440, 110; 444, 111
    bool nodeConflictsExist, elemConflictsExist; // 408; 409

    // todo
    // 448, cowMapString2Int 
    // 472, cowMapString2Int 

    cowMapUint2Int attachmentNodeOffsets;   // 496

    // For the v6.x assembly node/element numbering
    cowMapString2Int specialElementOffsets; // 520
    cowMapString2Int specialNodeOffsets; // 544

    int nodeTotal; // 568, 142

    // Keep track of connector numbering for set generation
    cowIntTableInt connectorElementLabels; // 576

    void InitV5(const ftrFeatureList& flist, const omuVarrayInt& instIds);
    void InitV6(const ftrFeatureList& flist, const omuVarrayInt& instIds);

    // To find the max label for orphan mesh part
    int FindMaxElemLabel(const ftrFeatureList& flist, int instId);
    int FindMaxNodeLabel(const ftrFeatureList& flist, int instId);

    // To set the input file format
    void SetAIFSolverVersion();

private:
    // Suppress Copy constructor and = operator
    aifModelInfo(const aifModelInfo&);
    aifModelInfo& operator=(const aifModelInfo&);
};

#endif /* aifModelInfo_h */
