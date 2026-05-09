/* -*- mode: c++ -*- */
#ifndef visKVisualizationModule_h
#define visKVisualizationModule_h

//
// Begin local includes
//
#include <dgbCEnums.h>
#include <mduKModule.h>

#include <visCViewerOptionsCTX.h>
#include <visCEnums.h>

#include <omuPrimTuple.h>
#include <gdyCompositeHitSet.h>
#include <cowListString.h>
#include <cowListListInt.h>
#include <cowBtree.h>

#include <visKSpectrum.h>

//
// SECTION: Forward declarations
//
class QString;
class smgSceneManager;
class visKSceneManager;
class cmdKProtoType;
class visKXYToolsetClient;
/*
class dsrKDetailToolsetClient;
*/
class visKSectionToolsetClient;
class visKAnimClient;
class visKDGToolsetClient;
class visKOdbToolsetClient;
class visKPathToolsetClient;
class visKFreeBodyToolsetClient;
class visKProbeToolsetClient;
class visKDiagnosticToolsetClient;
class visKStreamToolsetClient;
class visKScene;
class visKDGVarResultExtractor;
class dgtKDisplayGroupInstance;


COWBTREE_DECL(QString, visKSpectrumCOW, visKSpectrumMap)


//
// SECTION: Class definition
//

class visKVisualizationModule : public mduKModule
{
public:
    visKVisualizationModule();
    ~visKVisualizationModule();

    void Initialize();
    void Terminate();
    void New();

    visKXYToolsetClient* XYToolsetClient() { return  xyToolsetClient; }
    // todo, dsrKDetailToolsetClient* DetailToolsetClient() { return detailToolsetClient; }
    visKSectionToolsetClient* SectionToolsetClient() { return sectionToolsetClient; }
    visKAnimClient* AnimClient() { return  animClient; }
    visKDGToolsetClient* DGToolsetClient() { return  dgToolsetClient; }
    visKOdbToolsetClient* OdbToolsetClient() { return  odbToolsetClient; }
    visKPathToolsetClient* PathToolsetClient() { return  pathClient; }
    visKFreeBodyToolsetClient* FreeBodyToolsetClient() { return  freeBodyClient; }
    visKProbeToolsetClient* ProbeToolsetClient() { return  probeToolsetClient; }
    visKDiagnosticToolsetClient* DiagnosticToolsetClient() { return diagnosticToolsetClient; }

    // Interface for access to the sole object of this class:

    static visKVisualizationModule* Module();

    // Interface for data access:

    smgSceneManager* GetSceneManager();

    visKScene* GetCurrentScene();

    visKSceneManager& SM();

    // interface for visualization picking expression
    void ClearPickingExpression() { pickingExpression = omuPrimTuple(0); }
    void SetPickingExpression(const omuPrimTuple& pickExp, bool fromOA = false)
    {
        pickingExpression = pickExp; picksFromOASel = fromOA;
    }
    const omuPrimTuple& GetPickingExpression() const
    {
        return pickingExpression;
    }
    bool GetPicksFromOASelectionsFlag() const { return picksFromOASel; }
    void SetPickingType(dgbCSelectTypeEnm seltype)
    {
        pickingType = seltype;
    }
    dgbCSelectTypeEnm GetPickingType() const
    {
        return pickingType;
    }

    void ClearPickPathLists() {
        pathPiNameList.Clear();
        pathPiObjList.Clear();
        pathPiEdgeList.Clear();
    }
    cowListString& PathPiNameList() { return pathPiNameList; }
    cowListListInt& PathPiObjList() { return pathPiObjList; }
    cowListListInt& PathPiEdgeList() { return pathPiEdgeList; }
    const cowListString& PathPiNameList() const { return pathPiNameList; }
    const cowListListInt& PathPiObjList() const { return pathPiObjList; }
    const cowListListInt& PathPiEdgeList() const { return pathPiEdgeList; }

    // Save picked items for later highlighting.
    void CacheHitSet(const gdyCompositeHitSet* hits) { cachedHitSet = *hits; }
    void ClearCachedHitSet() { cachedHitSet.ClearAll(); }
    const gdyCompositeHitSet* GetCachedHitSet() const { return &cachedHitSet; }

    void SetViewerContextCTX(const visCViewerOptionsCTX& opts) { viewerOptions = opts; }
    const visCViewerOptionsCTX& ViewerOptionsCTX() const { return viewerOptions; }

    const visKSpectrumMap& GetSpectrumDictionary() const { return spectrumMap; }
    visKSpectrumMap& GetSpectrumDictionary() { return spectrumMap; }

private:
    // the sole object of this class
    static visKVisualizationModule* theModule;

    visKXYToolsetClient* xyToolsetClient;    // 72, 9 Client for xy plotting toolset
    // todo, dsrKDetailToolsetClient* detailToolsetClient; // 80, 10
    visKSectionToolsetClient* sectionToolsetClient; // 80, 10
    visKDGToolsetClient* dgToolsetClient; // 88, 11 Client for display group toolset
    visKAnimClient* animClient;      // 96, 12 Client for animation toolset
    visKPathToolsetClient* pathClient;      // 104, 13 Client for path toolset
    visKFreeBodyToolsetClient* freeBodyClient; // 112, 14

    visKProbeToolsetClient* probeToolsetClient; // 120, 15 Client for probe toolset
    visKStreamToolsetClient* streamToolsetClient; // 128, 16 Client for stream toolset
    visKDiagnosticToolsetClient* diagnosticToolsetClient; // 136, 17 Client for diagnostic toolset
    visKOdbToolsetClient* odbToolsetClient; // 144, 18 Client for ODB files.
    visKDGVarResultExtractor* varResExtract; // 152, 19 the variable result 
    // extractor for dg usage

    gdyCompositeHitSet cachedHitSet;  // 160 whatever picked most recently

    dgbCSelectTypeEnm pickingType; // 224, 56
    omuPrimTuple pickingExpression; // 232 the current picking expression
    cowListString pathPiNameList;  // 392 path portion being edited
    cowListListInt pathPiObjList;  // 424 path portion being edited
    cowListListInt pathPiEdgeList;  // 456 path portion being edited
    bool picksFromOASel;  // 488 true if the current picking expression is based on picks acquired from object-action selections

    visCViewerOptionsCTX viewerOptions; // 492

    // Member:
    visKSceneManager* sm; // 504, 63 scene manager of the module

    visKSpectrumMap spectrumMap; // 512

    // Copy constructor and operators with no definitions:
    visKVisualizationModule(const visKVisualizationModule&);
    visKVisualizationModule& operator=(const visKVisualizationModule&);
    int operator==(const visKVisualizationModule&) const;
    int operator!=(const visKVisualizationModule&) const;
};

//
// Inline methods
//

inline visKVisualizationModule* visKVisualizationModule::Module()
{
    return (theModule);
}

inline visKSceneManager& visKVisualizationModule::SM()
{
    return (*sm);
}

#endif  // #ifdef visKVisualizationModule_h