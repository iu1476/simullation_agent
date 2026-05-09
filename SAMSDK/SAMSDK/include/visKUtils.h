/* -*- mode: c++ -*- */
#ifndef visKUtils_h
#define visKUtils_h

//
// Begin local includes
//

#include <visKTypes.h>
#include <odmVariable.h>
#include <odiKBaseInstanceShortcut.h>
#include <odiKModelShortcut.h>
#include <g3dTypes.h>
#include <g3dCamera.h>
#include <g3dXForm.h>
#include <g3dGeomUtils.h>
#include <QString>
#include <bmgShpUserOptions.h>
#include <cowListString.h>
#include <cowListInt.h>
#include <cowListListInt.h>
#include <utiCoordCont3D.h>
/*
#include <diaEnums.h>
#include <diaStep.h>
#include <odiCCategoryDesc.h>
#include <odiCCategorySelection.h>
#include <odmVectorSet.h>
*/
#include <utlBtreeString2Ptr.h>

//
// SECTION: Forward declarations
//
class omuPrimitive;
class omuPrimTuple;
class omuArguments;
class ddbFrame;
class odpCDisplayBodyCTX;
class odpCCommonCTX;
class odpCScaleCoordCTX;
class odpCBasicOptionsCTX;
class odpCResultOptionsCTX;
class odpCSweepExtrudeBasicCTX;
class gdyCompositeHitSet;
class visKSceneControl;
class visKSceneState;
class odmModel;
class odiKModel;
class odiKMesh;
class bmeFEMEdgeList;
class bmeNodeData;
class bmeElementClass;
class odiCVariableDesc;
class odiCCategorySpec;
class odiCCategorySelection;
class g3dColor;
class g3dPoint;
class g3dVector;
class dtuDatumCsys;
class odmScalarSetRange;
class gslVector;
class gslPoint;
class visKPickItemsStep;
class atrString;
class gdrRenderer;
class diaStep;
class diaAttempt;
class gslMatrix;

//
// SECTION: Class definition for visKUtils
//

class visKUtils
{
public:
    ~visKUtils();

    static visKUtils* Instance();

    //////////////////////
    // Basic utilities
    // TODO: These need to migrate to the infrastructure

    static int CheckCurrentViewport();
    static bool ViewportAllocated(int viewportId);
    /* todo
    int* OrdinalArray() { return ordinalArray; }
    uint* CardinalArray() { return cardinalArray; }
    bool* BoolArray() { return boolArray; }
    g3dColor* ColorArray() { return colorArray; }
    g3dVector* NormalArray() { return normalArray; }
    float* ScalarArray() { return scalarArray; }
    g3dVector* VectorArray() { return vectorArray; }
    g3dPoint* VertexArray() { return vertexArray; }

    g3dCamera& VpCamera() { return vpCamera; }

    bmgShpUserOptions ConstructUserOptions( const odpCCommonCTX &genPlotCTX,
         const odpCBasicOptionsCTX &basOptsCTX,
         const odpCSweepExtrudeBasicCTX &sweepOptsCTX,
                        bool useArs = false );

    bool TranslateHitSetIntoId(const visKSceneControl *,
       const gdyCompositeHitSet* hitSet,
                unsigned int &instId,
                unsigned int &entId);

    bool TranslateHitSetIntoId(const visKSceneControl *,
       const gdyCompositeHitSet* hitSet,
                QString &instName,
                unsigned int &entId);

    bool TranslateHitSetIntoCoordinates(const visKSceneControl *,
        const gdyCompositeHitSet* hitSet,
        double &x, double &y, double &z,
        bool useScaledCoord = false);

    int MapId( const odiKModelShortcut &modelSC,
            const odiKBaseInstanceShortcut &partInstanceSC,
            int classId,
            int elemId );
    int MapId( const odiKModelShortcut &modelSC,
            const odiKBaseInstanceShortcut &partInstanceSC,
            int nodeId );
            */

    void UnMapId(
        int objId,
        const odmModel* model,
        int& instId,
        int& classId,
        int& elemId,
        int& nodeId
    );
    /*
    // used for user-defined frame variable extraction
    bool ExtractVarSelectionList(
       omuPrimTuple& varSelTuple,
       const odmModel &model,
       int stepIndex,
       int frameIndex,
       bool userStep,
       odmVariableRefList& variableList,
       bool issueFatalErrors = true );

    bool ExtractVarSelectionList(
       omuPrimTuple& varSelTuple,
       const odmModel &model,
       const QString& stepLabel,
       const QString& frameLabel,
       odmVariableRefList& variableList,
       bool issueFatalErrors = true );

    void ExtractSingleVariable(
       omuPrimTuple& singleVarTuple,
       const odmModel &model,
       const QString& stepLabel,
       const QString& frameLabel,
       odmVariableRefList& variableList,
       bool issueFatalErrors );

    bool ExtractVarDesc(
       const QString& varLabel,
       resOutputPositionEnm outputPos,
       const odmModel &model,
       const QString& stepLabel,
       const QString& frameLabel,
       odiCVariableDesc& varDesc,
    bool issueFatalErrors );
    */
    void SetVariableFromCTX(
    odmVariable* var,
    bool isDeformedVar,
    resComplexDisplayEnm complexDisp,
    float angle,
    const odpCResultOptionsCTX &opts,
    const odmRegionKeyRef &regionKeyRef);
    /*
    // used for display group expression expansion
    void ExpandEditListToUserItemList(
       const cowListString& labelList,
       cowListInt& userItemLabelList );


    int ConvertBcTypeNameToEnum( const QString &bcTypeName ) const;
    */
    // Utility to set model transform
    g3dXForm SetUpModelXForm(
       const odpCScaleCoordCTX &scaleCTX,
       const g3dVector &deformedOffset
    );
    /*
    bool VariableValidForSector( const odmVariable &var );

    cowListString IdsExpFromListInt( const cowListInt &itemList );

    // edge list methods
    cowListString EdgeExpFromListInt( const cowListInt &itemList,
         const cowListInt &edgeList );
    void EdgeListFromExp( cowListListInt &edgeList,
       const cowListString &piNameList,
       const cowListString &piEdgeStrs,
       const odiKModel *model );

    void EdgeListPropagate( const odiKBaseInstanceShortcut &piSC,
       const odiKMesh &mesh,
       cowListInt &objList,
       cowListInt &edgList );
    void EdgeListFixForEndNode( unsigned int nodeIndex,
       const odiKMesh &mesh,
       cowListInt &objList,
       cowListInt &edgList,
       int featPickPos );

    void EdgeListSetValidEdges( const odiKMesh &mesh );
    void EdgeListShortestDistance( unsigned int nodeIndex,
        const odiKBaseInstanceShortcut &piSC,
        const odiKMesh &mesh,
        cowListInt &objList,
        cowListInt &edgList );

    float GetModelDimension( const bmeNodeData &nodeData );
    */
    enum G3dPtCompareEnum { MINONLY, MAXONLY, MINANDMAX };

   // Scope the enum name to circumvent linking errors on DEC/Alpha
    static void G3dPtMaxMin(
        g3dPoint&,
        g3dPoint&,
        const g3dPoint&,
        visKUtils::G3dPtCompareEnum = visKUtils::MINANDMAX
    );
    /* todo
    static void DeduceMirrorXform(int& numGhosts,
        const dtuDatumCsys& seedMirror,
        g3dXForm*& xfm, g3dXForm*&,
        bool reflectAboutXY,
        bool reflectAboutXZ,
        bool reflectAboutYZ,
        g3dPoint* boxMin,
        g3dPoint* boxMax);
    static void DeduceFloorTileXform(const dtuDatumCsys& floorTileCsys,
        g3dXForm*& xfm, g3dXForm*& ,
        int nx, int ny, int nz,
        float deltaX, float deltaY, float deltaZ,
        bool fillGap,
        int& numGhosts,
        g3dPoint* boxMin,
        g3dPoint* boxMax);
    static void DeduceWindmillXform(const dtuDatumCsys& windmillCsys,
        g3dXForm*& xfm, g3dXForm*&,
        int axis,
        float angle,
        int num,
        int& numGhosts,
        g3dPoint* boxMin,
        g3dPoint* boxMax);
    */
    void CheckAttributesConsistency( omuArguments &, const odpCCommonCTX & );
    
    void ProcessCommonOpts( omuArguments &,
       odpCCommonCTX *, odpCCommonCTX *,
       visKSceneState *state,
       bool isSuperimp = false );
    /*
    void ProcessDisplayBodyOpts( omuArguments &, odpCDisplayBodyCTX &,
        odpCCommonCTX &, odpCCommonCTX & );
        */

    bool GetMinMaxInfo(
        const visKSceneState*,
        const odmScalarSetRange&,
        float&,
        float&,
        QString&,
        QString&,
        bool,
        omuPrimitive*&,
        float* = 0,
        bool = true
    );

    void GetMinMaxVector(
        g3dVector &dirVect,
       const g3dPoint &bBoxMax,
       const g3dPoint &bBoxMin,
       const g3dPoint &endPt,
       bool min 
    );
    /*

    static void FillDataFromStep( unsigned int &,
        QString &,
        unsigned int &,
        int &,
        visKPickItemsStep *,
        const odiKModel *model);

    void DisplayCoordSystemTriad(const dtuDatumCsys *sys,
        gdrRenderer &renderer,
        float triadSize,
        const QString &name ="");

    static void visKCalc3dNorLinStress( const float *, const float *, int,
         double, double, double, double,
         int,
         double &, double &, double & );
    static void visKCalc3dS22LinStress( const float *, const float *, int,
         double, double, double, double,
         int,
         double &, double &, double & );
    static void visKCalc3dS33LinStress( const float *, const float *, int,
         double, double, double, double,
         int,
         double &, double &, double & );
    static void visKCalc3dS12LinStress( const float *, const float *, int,
         double, double, double, double,
         int,
         double &, double &, double & );

    void visKextractDataFromDiagAttempt(const diaAttempt &attempt,
         diaFieldVariableEnum var,
         diaFieldCriterionEnum cri,
         float *&absc,
         float *&ord,
         int &length);
    void visKextractDataFromDiagAttempt(const diaAttempt &attempt,
         diaConstraintVariableEnum var,
         diaConstraintCriterionEnum cri,
         float *&absc,
         float *&ord,
         int &length);

    void visKextractDataFromDiagStep(const diaStep &,
        diaIncrementStatsEnum stat,
        float *&absc,
        float *&ord,
        int &length);

    void visKextractDataFromDiagStepXpl(const diaStep &,
        diaIncrementXplStatsEnum stat,
        float *&absc,
        float *&ord,
        int &length);

    void visKextractContactDataFromDiagAttempt(const diaAttempt &,
         diaContactDiagnosticTypeEnum cType,
         diaContactCriterionEnum cri,
         float *&absc,
         float *&ord,
         int &length);

    static void TransformVector(const odmVector& resultant,
       odmVector& comp1,
       odmVector& comp2,
       odmVector& comp3,
       const gslMatrix& datum,
                   odmVector& components);

    static void ResolveNormalTangential(gslVector localX,
        const odmVector& ResultantForce,
        odmVector& Comp1Force,
        odmVector& Comp2Force,
        odmVector& Comp3Force,
        const odmVector& ResultantMoment,
        odmVector& Comp1Moment,
        odmVector& Comp2Moment,
        odmVector& Comp3Moment,
                       odmVector& ForceComponents,
                       odmVector& MomentComponents,
                       odmVector& Axis1,
                       odmVector& Axis2,
                       odmVector& Axis3);
                       */
    void createInstanceRegions(
        odmModel &model,
        const odmRegionKeyRef& keyRef
    );
    /* todo
    static QString createVariableLabel( const odmVariable &var,
            const visKSceneState *ss,
            resComplexDisplayEnm numForm,
         double complexAngle,
            bool addComputation,
         bool fromXY = false );

    bool VarExistsInClass(const odmVariable *variable,
       const bmeElementClass &clsObj);
       */
    const odiCVariableDesc *CheckVarAvail(
        const utlBtreeString2Ptr &varDescMap,
         const QString &varLabel,
         resOutputPositionEnm &outputPosition
    );
    /*
    void CreateVariable(const odiCVariableDesc *varDesc,
      const odmModel *model,
      visKSceneState *sceneState,
      const odmVariableRef &currentVar,
      odmVariableRef &newVariable);
    */

private:
    visKUtils();
    /*
    int MapAssembly(
       const odiKAssembly &assembly,
       const odiKBaseInstanceShortcut &instanceSC );
    int UnMapAssembly(
       int objId,
       const odiKAssembly &assembly,
       odiKBaseInstanceShortcut &instanceSC );
      */

    void GetMinMaxLoc(
        odmPositionEnm position,
        const visKSceneState* state,
        const odmInstance& pi,
        const bmeElementClass& elemCls,
        int nodePos,
        int elemPos,
        bool useDeformed,
        float& x, float& y, float& z
    );

    void GetMinMaxVector(
       g3dVector &dirVect,
       const g3dPoint &endPt,
       const gslPoint &planePt,
       const gslVector &norm1,
       const gslVector &norm2,
       const gslVector &norm3,
       const gslVector &dir,
       const gslPoint &origin
    );
       // Mapping function state
    odiKBaseInstanceShortcut prevInstanceSC;
    int prevCnt;

    // singleton static pointer
    static visKUtils* theInstance;

    // The following are used in the visKPartInstancePDO to buffer output
    // primitive data.
    int ordinalArray[visKMaxBufferLength];
    uint cardinalArray[visKMaxBufferLength];
    bool boolArray[visKMaxBufferLength];
    g3dColor colorArray[visKMaxBufferLength];
    g3dVector normalArray[visKMaxBufferLength];
    float scalarArray[visKMaxBufferLength];
    g3dVector vectorArray[visKMaxBufferLength];
    g3dPoint vertexArray[visKMaxBufferLength];

    // This camera is used in the State and Title blocks.
    g3dCamera vpCamera;

    // valid edges when determining shortest distance path
    bmeFEMEdgeList* validEdges;

};

#endif // #ifdef visKUtils_h