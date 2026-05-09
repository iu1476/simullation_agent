/* -*- mode: c++ -*- */
#ifndef sctKCompositeLayupProc_h
#define sctKCompositeLayupProc_h

// Includes
// Begin local includes
#include <bdoTypes.h>
#include <cowListFloat.h>
#include <cowListString.h>
#include <cowMapInt2String.h>
#include <cowMapString2String.h>
#include <gdyCompositeHitSet.h>
#include <modCProcedure.h>
#include <omiIntTablePtr.h>
#include <omuArguments.h>
#include <ptoCCompositeLayup.h>

// Forward Declarations
class dtuDatumCsys;
class gdyScene;
class gslVector;
class modCDialogStep;
class modCErrorStep;
class modCStep;
class modCWarningStep;
class pslCsysPickStep;
class pslPickStep;
class rgnKSelectRegionStep;

enum
{
    sctK_CreateStepSeqNo,
    sctK_EditorStepSeqNo,
    sctK_RegionStepSeqNo,
    sctK_CsysStepSeqNo,
    sctK_TemporaryRegionStepSeqNo,
    sctK_MaterialStepSeqNo,
    sctK_PlyOrientationStepSeqNo,
    sctK_PlyCsysStepSeqNo,
    sctK_DiscreteDialogStepSeqNo,
    sctK_DiscreteNormalRegionStepSeqNo,
    sctK_DiscreteNormalDatumStepSeqNo,
    sctK_DiscretePrimaryRegionStepSeqNo,
    sctK_DiscretePrimaryDatumStepSeqNo,

    sctK_mixedDiscreteRegionErrorStepSeqNo,
    sctK_discreteNormalNoStepErrorStepSeqNo,
    sctK_discreteNormalUnpickedErrorStepSeqNo,
    sctK_discreteNormalMixedShellSidesErrorStepSeqNo,
    sctK_RegionWarningStepSeqNo,
    sctK_SystemWarningStepSeqNo,
    sctK_WarningStepSeqNo,
    sctK_ErrorStepSeqNo
};

enum
{
    sctK_CL_INVALID_PLY_REGIONS,
    sctK_CL_INVALID_PLY_SYSTEM,
    sctK_CL_UNDISPLAYED_PLY_REGIONS,
    sctK_CL_LAST_MESSAGE
};

enum
{
    sctK_SHOW_PLY_ORIENTATION, sctK_SHOW_REF_ORIENTATION, sctK_SHOW_NO_ORIENTATION
};

const bool enableCancel = true;
const bool enableBackup = false;

class sctKCompositeLayupProc : public modCProcedure
{
public:
    sctKCompositeLayupProc();
    ~sctKCompositeLayupProc();

    virtual void OptionDataHook(const modCStep&);
    virtual void ValueChangedHook(const modCStep& step);
    virtual void StepTerminatedHook(const modCStep& step);
    virtual void BackupHook(const modCStep& step);
    virtual void HighlightDiscreteOrientations(bool onOff);
    virtual void ShowDiscreteNormalDirection();
    virtual void ShowDiscretePrimaryDirection();

private:
	const ptoKPart* CurrentPart() const;
	bool GetPickedRegions();

	enum sctKCompositeLayupErrorEnm
	{
		NO_PART_IN_VIEWPORT = 0,
		NO_SECTIONS_IN_MODEL,
		INVALID_REGION_DIM,
		MIXED_REGIONTYPES_SELECTED,
		NO_3D_SECTIONS,
		NO_2D_SECTIONS,
		NO_1D_SECTIONS,
		NO_SECTION_ON_RIGID_PART,
		NO_3D_2D_1D_SECTIONS,
		NO_3D_1D_SECTIONS,
		NO_2D_1D_SECTIONS,
		NO_3D_2D_SECTIONS,
		NO_MULTIPLE_SECTION_ASSIGNS_ON_EULERIAN,
		NO_ZERO_CELL_PARTS_IN_EULERIAN,
		NO_SUBSTRUCTURE
	};

protected:
    modCDialogStep* editorStep; // 1840, 230
    modCDialogStep* materialStep; // 1848£¬ 231
    modCDialogStep* plyOrientStep; // 1856, 232
    modCDialogStep* discreteDialogStep; // 1864, 233
    pslCsysPickStep* csysStep; // 1872, 234
    pslCsysPickStep* plyCsysStep; // 1880, 235
    pslPickStep* normalDatumStep; // 1888, 236
    pslCsysPickStep* primaryDatumStep; // 1896, 237
    modCErrorStep* errorStep; // 1904, 238
    modCWarningStep* warningStep; // 1912, 239
    rgnKSelectRegionStep* regionStep; // 1920, 240
    rgnKSelectRegionStep* normalRegionStep; // 1928, 241
    rgnKSelectRegionStep* primaryRegionStep; // 1936, 242
    rgnKSelectRegionStep* oldNormalRegionStep; // 1944, 243
    rgnKSelectRegionStep* oldPrimaryRegionStep; // 1952, 244

    bool regionEdited; // 1960
    bool csysEdited; // 1961
    bool inCreateMode; // 1962
    bool highlightPlies; // 1963
    bool showDiscreteDirections; // 1964
    bool normalRegionEdited; // 1965
    bool normalDatumEdited; // 1966
    bool primaryRegionEdited; // 1967
    bool primaryDatumEdited; // 1968
    bool discreteDataEdited; // 1969
    bdoSpace partSpace; // 1972, 493
    QString csysName; // 1976, 247; 1984, 248
    QString efName; // 1992, 249; 2000, 250
    QString procedureName; // 2008, 251; 2016, 252
    QString eoName; // 2024, 253; 2032, 254
    const QString globalCsysName; // 2040, 255; 2048, 256
    int regionSpace; // 2056, 514
    int orientationDisplay; // 2060, 515
    int orientationDisplayOptions; // 2064, 516
	int regionType;
	int regionNum = 1;
	int tableNum;
	cowListString allRegionCmd;
	cowMapInt2String regionCmdMap;
	QString procName;
	int selectRow;
	QString selectName;
	QString selectRegionName;

    ptoCElementTypeConst elementType; // 2072
    cowMapInt2String regionName; // 2128
    cowListString userRgnNames; // 2152
    cowListString userPlySysNames; // 2184
    omiIntTablePtr regionSteps; // 2216
    omiIntTablePtr plyOrientSteps; // 2240
    ptoCMaterialOrientation orientation; // 2264
    gdyCompositeHitSet plyRegionHits; // 3064
    cowListString plyStrings; // 3128
    cowListInt plyIds; // 3160
    cowListInt tempPlyAxes; // 3192
    cowListFloat tempAddlRots; // 3224
    QString discreteOrientationArgs; // 3256, 407; 3264, 408
    //omuArguments discreteOrientationArgs;

    QString DatumCommand(const bool forPlies) const;
    QString GetCsysName(pslCsysPickStep* temp = 0) const;
    QString VectorAsString(const gslVector&) const;
    QString NormalRegionCommand() const;
    QString PrimaryRegionCommand() const;
    QString NormalDatumCommand() const;
    QString PrimaryDatumCommand() const;
    QString NormalName() const;
    QString NormalRegionName() const;
    QString NormalDatumName() const;
    QString PrimaryName() const;
    QString PrimaryRegionName() const;
    QString PrimaryDatumName() const;

	void CompositeLayupCommand(
		QString descriptName,
		cowListString plyNameList,
	    cowListString regionNameList,
	    cowListString materialNameList,
	    cowListDouble thicknessList,
	    cowListDouble orientationValueList,
	    cowListDouble angleList,
	    cowListInt numIntPointsList
	);

    dtuDatumCsys* GetReferenceOrientation();
    void CreateRegionStep(const QString& id, const int plyId);
    int DiscreteNormalRegionCheck();
    virtual void AddPliesAbove(
        const cowListInt& actionPlyList,
        const bool copyData = true
    );
    virtual void CopyPlyOrientStep(const void* step);
    virtual void CopyRegionStep(void* step, int destination);
    virtual void HighlightOrientation(const bool highlight = true);
    virtual void AddPliesBelow(
        const cowListInt& actionPlyList,
        const bool copyData = true
    );
    virtual void DeletePlies(const cowListInt& actionPlyList);
	bool GenerateCommandString(const cowListString& editorCmd);
    virtual void GenerateCommandString(
        const QString& editorCmd,
        const bool,
        QString& cmd
    );
    virtual void HighlightPlyRegions(
        const cowListInt& actionPlyList,
        const cowListFloat& plyRots,
        const cowListInt& plyAxes
    );
    virtual void InvertPlies(const cowListInt& actionPlyList);
    virtual void MovePliesDown(const cowListInt& actionPlyList);
    virtual void MovePliesUp(const cowListInt& actionPlyList);
    virtual void PatternPlies(omuPrimTuple& data);
    virtual void ReadFromFile(omuPrimTuple& data);
    virtual void  StartCsysSelectionStep(const int stepNo);
    virtual void StartEditorStep(const QString&, const QString&);
    virtual void StartEditorStep(const QString& proc, const int type,
        const int editType, const float orient, const QString& name,
        const int axis, const int addRotType, const float angle,
        const QString& addField);
    virtual void StartEditorStep(const int&);
    virtual void StartMaterialSelectionStep(cowListString actionList);
    virtual void StartPlyCsysSelectionStep(const cowListInt);
    virtual void StartPlyOrientationSelectionStep(cowListString actionList, cowListInt);
    virtual void StartRegionSelectionStep(const cowListString& actionList, const cowListInt& plies);
    virtual void StartWarningDialogStep(const int warning, const cowListString& plyIds);
    virtual void ErrorStep(const int errorNo);
    virtual void StartDiscreteDialogStep(const QString& proc);
    virtual void StartDiscreteNormalDatumStep();
    virtual void StartDiscreteNormalRegionStep();
    virtual void StartDiscretePrimaryDatumStep();
    virtual void StartDiscretePrimaryRegionStep();

    virtual int CancelOKHook(int unsavedGuiData, QString& outConfirmationMsg)
    {
        return unsavedGuiData ? BAILOUT_SAVE : BAILOUT_OK;
    }
};

#endif //sctKCompositeLayupProc_h