/* -*- mode: c++ -*- */
#ifndef odpKUtilsh
#define odpKUtilsh

//
// Begin local includes
//

/*
#include <odmVariable.h>
#include <odpCSymConst.h>
#include <ddbStep.h>
*/
#include <omuPrimStrDictionary.h>
#include <omuVarrayPtr.h>
#include <ddbModel.h>

//
// SECTION: Forward declarations
//
class QString;
class gdyCompositeHitSet;
class odpCResultOptionsCTX;
class odpCMirrorOptionsCTX;
class omuArguments;
class omuPrimTuple;
class odiKModel;
class odmModel;
class odiCVariableDesc;
class odiCCategorySpec;

class odpKUtils
{
public:
    static void CreateModelFromIntObj(omuArguments& args, omuVarrayPtr&, const QString&);

    static bool GetFrameFromIntObj(
        const odmModel*,
        omuArguments&,
        int&,
        int&,
        bool&,
        const QString&
    );

    static bool GetFieldFromIntObj(
        const odmModel*,
        omuArguments&,
        QString&,
        int&,
        int&,
        bool&,
        const QString&
    );

    static void GetStepInfoFromStepName(
        const odmModel*,
        const QString& stepName,
        int&,
        int&,
        bool&
    );

    static void GetPathName(
        const QString& name,
        QString& path,
        bool tf
    );

    // Methods for variable selection 
    // arguments processing.
    // These will basically allow the
    // translation of command arguments
    // to variable selections valid
    // in the given model, step and frame
    /* todo
    static bool ExtractVarSelectionList(
        omuPrimTuple& varSelTuple,
        const odmModel& model,
        int stepIndex,
        int frameIndex,
        odmVariableRefList& varRefList,
        bool issueFatalErrors = true,
        bool useDefaultCat = false);

    static void ExtractSingleVariable(
        omuPrimTuple& singleVarTuple,
        const odmModel& model,
        int stepIndex,
        int frameIndex,
        odmVariableRefList& varRefList,
        bool issueFatalErrors,
        bool useDefaultCategory);

    static bool ExtractVarDesc(
        QString& varLabel,
        resOutputPositionEnm outputPos,
        const odmModel& model,
        int stepIndex,
        int frameIndex,
        odiCVariableDesc& varDesc);

    static bool ExtractStepVarSelectionList(
        omuPrimTuple& varSelTuple,
        const odmModel& model,
        int stepIndex,
        const omiBlkBitVect& framemask,
        odmVariableRefList& varRefList,
        bool issueFatalErrors = true,
        bool useDefaultCat = false);

    static void ExtractStepSingleVariable(
        omuPrimTuple& singleVarTuple,
        const odmModel& model,
        int stepIndex,
        const omiBlkBitVect& framemask,
        odmVariableRefList& varRefList,
        bool issueFatalErrors,
        bool useDefaultCategory);

    static bool ExtractStepVarDesc(
        QString& varLabel,
        resOutputPositionEnm outputPos,
        const odmModel& model,
        int stepIndex,
        const omiBlkBitVect& framemask,
        odiCVariableDesc& varDesc);

    static void SetCatMap(const odmModel& model,
        const odiCVariableDesc& varDesc,
        omuPrimTuple& refineTuple,
        omuPrimTuple& plyTuple,
        omuPrimStrDictionary& sectPtDict,
        odmVariableRefList& varRefList,
        bool issueFatalErrors,
        bool useDefaultCategories);

    static void ExtractCategorySpecs(
        const odmModel& model,
        omuPrimStrDictionary& sectPtDict,
        const odiCCategoryDescMap& catDescMap,
        odiCCategorySpec**& catSpecs,
        int& numCatSpec,
        bool issueFatalErrors = true,
        bool useDefaultCategory = false,
        bool isEnvelope = false);
    static void ExtractPlySpecs(
        const odmModel& model,
        omuPrimTuple& plyTuple,
        const odiCCategoryDescMap& catDescMap,
        odiCCategorySpec**& catSpecList,
        int& numCatSpec
    );
    */
    static void ExtractPlySpecs(
        const odmModel& model,
        const QString& plyLabel,
        odmPlyResultLocationEnm plyLocEnm,
        const odiCCategoryDescMap& catDescMap,
        odiCCategorySpec**& catSpecList,
        int& numCatSpec);
    /* todo
    static void ProcessRefinementTuple(
        int numCatInModel,
        omuPrimTuple& refineTuple,
        const odiCVariableDesc& varDesc,
        odiCCategorySpec**& catSpecs,
        int numCatSpec,
        odmVariableRefList& varRefList,
        bool issueFatalErrors);

    static QString VarSelTupleAsString(
        omuPrimTuple& varSelTuple);

    static QString SingleVarSelTupleAsString(
        omuPrimTuple& varSelTuple);

    static void ProcessNodeExpression(
        const odiKModel& model,
        const QString& nodeExp,
        odiKBaseInstanceShortcut& partInstanceSC,
        int& nodeId);

    static ddbStep ConstDdbStep(
        const odiKModel& model,
        int  stepIndex);

    static QString ComplexXYLabel(resComplexDisplayEnm numForm,
        double complexAngle);

    static bool CheckForComplex(
        QString& positionDesc,
        resComplexDisplayEnmPE& numForm,
        double& complexAngle);

    static bool CheckValidSteps(
        const QString& fileName,
        QString& stepLabel,
        cowListInt& validSteps);

    static void BustCsysNamesToVec(const cowListString& csysList,
        const odiKModel& model,
        bool isUser,
        gdyCompositeHitSet& hitset);
    static void BustCsysNamesToVec(const cowListString& csysList,
        const odiKModel& model,
        bool isUser,
        omiBlkBitVect& vec);
    static void BustVecToCsysNames(const odiKModel& model,
        bool isUser,
        const omiBlkBitVect& vec,
        cowListString& csysNames);
    static void InitDatumBits(const odiKModel& model,
        omiBlkBitVect* odbVec,
        omiBlkBitVect* userVec);


    static void ProcessMirrorOptions(odpCMirrorOptionsCTX&,
        omuArguments&);
    */
    
    static void ProcessResultOptions(
            odpCResultOptionsCTX&,
            omuArguments&
        );

    static const odiKModel& ConstGetModel(const QString& fileName);
    static odiKModelShortcut ConstGetModelShortcut(const QString& fileName);
};

#endif  // #ifdef odpKUtilsh
