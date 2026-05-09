/* -*- mode: c++ -*- */
#ifndef odpKOdbToolset_h
#define odpKOdbToolset_h

//
// Begin Local Includes
//
#include <cowListString.h>
#include <cowListInt.h>
#include <cowBtree.h>

#include <odiCStepFrameDesc.h>

#include <odiKModelShortcut.h>

#include <odpCBasicOptionsCTX.h>
#include <odpKPytModule.h>

#include <omiSingleton.h>

#include <gdyCompositeHit.h>
#include <cowMapString2String.h>
#include <ddbModel.h>
#include <rgnCSetData.h>
#include <rgnCSetDataList.h>
#include <utlBtreeString2Ptr.h>
#include <utlBtreeString2Int.h>
#include <utlBtreeInt2Ptr.h>
#include <cowBtreeString2ListInt.h>
/*todo
#include <kseCSectionLayerList.h>
*/
//
// SECTION: Forward Declarations
//

class odpKOdbToolsetClient;
class ddbHistory;
class odpKDdbToolsetClient;
class bmeFEMElemList;
class smgScene;
class odmModel;
class diaDiagnosticData;
class diaAttempt;
class diaStep;
class utlRegionMassProps;

class odpKOdbToolsetClient;
typedef odpKOdbToolsetClient* odpKOdbToolsetClientP;
COWLIST_ITER_DECL(odpKOdbToolsetClientP, odpKOdbToolsetClientList);

typedef const diaDiagnosticData* diaDiagnosticDataPtr;
COWBTREE_DECL(QString, diaDiagnosticDataPtr, diaDiagnosticDataMap);

class odpKOdbToolsetData
{
public:
	odpKOdbToolsetData();
	~odpKOdbToolsetData();

	odiCStepFrameDescList stepFrameDescList;
	rgnCSetData cachedTmpSet;
	bool builtSteps;
	bool builtSections;
	bool builtSectionOffset;
	utlBtreeString2Int sectionTree;
	cowListString sectionList;
	cowListString layupList;
	cowListString plyList;
	cowBtreeString2ListInt materialTree;

	bool hasBeamTrussSection;
	int hasMassElements;
	int hasAxiElements;

	// Composite layer pointer indexed by [instanceId][classIndex][elemClassIndex]
	/*todo
	const kseCSectionLayerList**** elemAttr;
	*/
	bool*** elemSymm; // whether the layer list is symmetric
	const odiKInstanceContainer* instanceContainer;
	bool builtCompositeLayers;
};

//
// SECTION: Class definition
//

class odpKOdbToolset : public omiSingleton<odpKOdbToolset>
{
	friend class omiSingleton<odpKOdbToolset>;

public:
	~odpKOdbToolset();

	//
	// Get Python module of the toolset
	//
	pyoModule* PytModule() { return pytModule; }

	// Add/remove clients. Return code indicates success/failure.
	bool AddClient(odpKOdbToolsetClient* client);
	odpKOdbToolsetClient* GetClient(uint clientIndex);
	bool RemoveClient(odpKOdbToolsetClient* client);
	void RemoveAllClients();

	void CreateOdmModel(const odiKModel&, odmModel** = 0);

	void RefreshScene(int vp);
	void UpdateScene();
	void UpdateSceneForDatum(bool edit, const QString& name);
	void UpdateSceneForDeleteDatum(const QString& name);
	void UpdateModelForFieldOutput(const QString&);

	// Perform any additional operations on the newly opened database
	// and notify clients.
	void RespondToOpenOdb(const QString& fileName);

	void RespondToCloseOdb(const QString& fileName);

	// Respond to updated database and notify clients.
	void RespondToUpdateOdb(const QString& fileName);

	// Respond to active frame changes and notify clients.
	void RespondToActiveFramesChange(const odmModel*);

	const odpCBasicOptionsCTX& ConstDefaultBasicOptionsCTX() const { return defaultBasicOptionsCTX; }
	void SetDefaultBasicOptionsCTX(const odpCBasicOptionsCTX& defaultCTX);

	const odpCBasicOptionsCTX& ConstBasicOptionsCTX(int odbToolsetClientId,
		smgScene*) const;
	void SetBasicOptionsCTX(int odbToolsetClientId,
		smgScene* scene,
		const odpCBasicOptionsCTX& basicOptionsCTX);
	void NewBasicOptions(int odbToolsetClientId, smgScene* scene);

	void ResetFieldModel(int odbToolsetClientId,
		smgScene*);

	// List of active sets.
	cowListString ActiveElementSets(
		const odiKModelShortcut& modelSC,
		int stepIndex,
		bool internal = false);
	cowListString ActiveNodeSets(
		const odiKModelShortcut& modelSC,
		int stepIndex,
		bool internal = false);
	cowListString ActiveSurfaceSets(
		const odiKModelShortcut& modelSC,
		int stepIndex,
		bool internal = false);

	int NumActiveSets(const odiKModelShortcut& modelSC,
		odpCSetTypeEnm setType,
		bool internal = false);

	bool HasActiveSet(const odiKModelShortcut& modelSC,
		odpCSetTypeEnm setType,
		const QString& key,
		bool internal = false);

	// List of section based sets
	cowListString ElementTypes(const odiKModelShortcut& modelSC);

	int NumSections(const odiKModelShortcut& modelSC);
	bool HasSection(const odiKModelShortcut& modelSC, const QString& key);
	cowListString SectionAssignments(const odiKModelShortcut& modelSC,
		bool needToFetchSectionOffset = false);
	int NumLayups(const odiKModelShortcut& modelSC);
	bool HasLayup(const odiKModelShortcut& modelSC, const QString& key);
	cowListString Layups(const odiKModelShortcut& modelSC);
	int NumPlies(const odiKModelShortcut& modelSC);
	bool HasPly(const odiKModelShortcut& modelSC, const QString& key);
	cowListString Plies(const odiKModelShortcut& modelSC);

	int NumMaterials(const odiKModelShortcut& modelSC);
	bool HasMaterial(const odiKModelShortcut& modelSC, const QString& key);
	cowListString MaterialAssignments(const odiKModelShortcut& modelSC);

	// simple access to datum list for model tree
	int NumDatumCsys(const odiKModelShortcut& modelSC) const;
	bool HasDatumCsys(const odiKModelShortcut& modelSC,
		const QString& key) const;
	cowListString DatumCsysList(const odiKModelShortcut& modelSC) const;
	omuPrimitive* DatumCsysSummary(const odiKModelShortcut& modelSC) const;

	// simple access to step list for model tree
	int StepListSize(const odmModel* model);
	bool StepListMember(const odmModel* model, const QString& key);
	cowListString StepList(const odmModel* model);
	omuPrimitive* StepSummary(const odmModel* model);

	int FramesListSize(const odmModel* model, const QString& stepName);
	int FrameListMember(const odmModel* model, const QString& stepName, const QString& key);
	cowListString FrameList(const odmModel* model, const QString& stepName);
	omuPrimitive* FrameSummary(const odmModel* model, const QString& stepName);

	int NumFieldVariables(const odmModel* model,
		const QString& stpName,
		int frmIdx);
	bool FieldVariableListMember(const odmModel* model,
		const QString& stpName,
		int frmIdx,
		const QString& fldVar,
		odiCVariableDesc& desc);
	cowListString FieldVariableLabelList(const odmModel* model,
		const QString& stpName,
		int frmIdx);
	omuPrimitive* FieldOutputSummary(const odmModel* model,
		const QString& stpName,
		int frmIdx);

	int NumRawFieldVariables(const odmModel* model,
		const QString& stpName,
		int frmIdx);
	bool RawFieldVariableListMember(const odmModel* model,
		const QString& stpName,
		int frmIdx,
		const QString& fldVar,
		odiCVariableDesc& desc);
	cowListString RawFieldVariableLabelList(const odmModel* model,
		const QString& stpName,
		int frmIdx);
	omuPrimitive* RawFieldOutputSummary(const odmModel* model,
		const QString& stpName,
		int frmIdx);

	//simple access to set lists for picking
	cowListString SetList(
		const odiKModelShortcut& modelSC,
		gdyCompHitType hitType,
		bool needToFetchSectionOffset = false);

	//Access to region definitions for section based sets
	const rgnCSetData& GetElemTypeSet(const QString& etype,
		const odiKModel& model);
	const rgnCSetData& GetSectionAssignSet(const QString& section,
		const odiKModel& model);
	rgnCSetDataList GetLayupSet(const QString& layup,
		const odiKModel& model);
	rgnCSetDataList GetPlySet(const QString& ply,
		const odiKModel& model);
	void GetLayupSet(const QString& layup,
		const odmModel* model,
		int meshIndex,
		omiBlkBitVect& vect);
	void GetPlySet(const QString& ply,
		const odmModel* model,
		int meshIndex,
		omiBlkBitVect& vect);

	const rgnCSetData& GetMaterialAssignSet(const QString& material,
		const odiKModel& model);

	void GetMaterialAndSection(const odiKModel& model,
		const QString& piName,
		int classId, int classElemId,
		QString& material, QString& section);

	void GetMassPropInfo(const odiKModel& model,
		const utlBtreeInt2Ptr& meshTree,
		int numEnt,
		double userDensity,
		double userThickness,
		utlRegionMassProps& allProp,
		bool& elemsSkipped,
		int& errorMask);

	const odiCStepFrameDescList& StepFrameDescList(const QString& persName);

	// Step/Frame browsing.
	void FirstFrameOfPrevStep(
		const QString& fileName,
		int curStepIndex,
		int curFrameIndex,
		const cowListInt& steplist,
		int& prevStepIndex,
		int& prevFrameIndex) const;

	void FirstFrameOfNextStep(
		const QString& fileName,
		int curStepIndex,
		int curFrameIndex,
		const cowListInt& steplist,
		int& nextStepIndex,
		int& nextFrameIndex) const;

	void PrevFrame(
		const QString& fileName,
		int curStepIndex,
		int curFrameIndex,
		int frameDecrement,
		const cowListInt& steplist,
		int& prevStepIndex,
		int& prevFrameIndex) const;

	void NextFrame(
		const QString& fileName,
		int curStepIndex,
		int curFrameIndex,
		int frameIncrement,
		const cowListInt& steplist,
		int& nextStepIndex,
		int& nextFrameIndex) const;

	void FirstFrameOfStep(
		const QString& fileName,
		int curStepIndex,
		int curFrameIndex,
		int& beginFrameIndex) const;

	void LastFrameOfStep(
		const QString& fileName,
		int curStepIndex,
		int curFrameIndex,
		int& endFrameIndex) const;

	void FirstFrameOfAnalysis(
		const QString& fileName,
		int& firstStepIndex,
		int& firstFrameIndex) const;

	void LastFrameOfAnalysis(
		const QString& fileName,
		int& lastStepIndex,
		int& lastFrameIndex) const;

	void GetStepListFromTuple(const QString& fileName,
		omuPrimTuple& tuple,
		cowListInt& list,
		const QString& historyVarLabel = "") const;
	void UpdateActiveFrames(const QString& fileName);

	const odiKModel& ConstGetModel(const QString& fileName) const;

	// methods to store and update history data on ddb
	void UpdateHistoryLists(const odiKModel&);

	int StepHistoryLabelListKey(const QString& label,
		const QString& fileName,
		int stepIndex) const;

	int NumHistoryVariables(const odiKModelShortcut&);
	bool HasHistoryVariable(const odiKModelShortcut&, const QString&);
	const QString& HistoryVariableLegend(const odiKModelShortcut&, const QString&);
	cowListString HistoryVariableLabelList(const odiKModelShortcut&);
	cowListString HistoryVariableLegendList(const odiKModelShortcut&);

	bool HistoryIsComplex(const odiKModel&);

	// this method does not check to see if label exists in the list
	const QString& HistoryVariableLegend(const QString& fileName,
		const QString& label) const;

	void CleanupHistoryData(const QString&);

	const diaDiagnosticData* GetDiagnosticData(const QString& fileName) const;

	omuPrimitive* extractData(const diaAttempt&, omuArguments&);
	omuPrimitive* extractContactData(const diaAttempt&, omuArguments&);
	omuPrimitive* extractStepData(const diaStep&, omuArguments&);

public:
	void buildStepData(odmModel* model, odiCStepFrameDescList& descList);

private:
	// List of toolset clients
	odpKOdbToolsetClientList clientList; // 0
	uint nextClientReference; // 32, 8

	// Low-level DDB toolset interface
	odpKDdbToolsetClient* ddbToolsetClient; // 40, 5

	odpKPytModule* pytModule; // 48, 6 python module

	odpCBasicOptionsCTX defaultBasicOptionsCTX; // 56

	cowListString BuildSetList(
		const odiKModel& model,
		int stepIndex,
		resSetTypeEnm setType,
		bool internal);

	cowMapString2String invLabelSymbolToGuiMap; // 544
	cowMapString2String invLabelGuiToSymbolMap; // 568

	// Hide this.
	odpKOdbToolset();

	odiCStepFrameDescList GetStepFrameDescList(const QString& fileName) const;

	void AddDataTreeMember(const QString& fileName);
	void RemoveDataTreeMember(const QString& fileName);
	void BuildSectionData(const QString& fileName,
		bool needToFetchSectionOffset = false);
	QString VerifySectionData(const odiKModelShortcut& modelSC,
		bool needToFetchSectionOffset = false);
	void BuildCompositeLayerData(const QString& fileName);
	QString VerifyCompositeLayerData(const odiKModelShortcut& modelSC);

	void BuildStepData(const QString& fileName);

	void UpdateModel();
	void GenerateHistoryLabels(const ddbHistory&, QString&, QString&, bool);

	utlBtreeString2Ptr historyData; // 592, 74
	diaDiagnosticDataMap mdiagDataMap; // 608, 76

	void ReadDiagnosticData(const QString& fileName);

	void GetMassPropInfo(const odiKMesh& mesh,
		const kseCSection& sect,
		const mdlRepository& matCntr,
		const mdlRepository& prCntr,
		const bmeFEMElemList* filt,
		const int* elemMapList,
		const double* vectorList,
		double userDensity,
		double userThickness,
		utlRegionMassProps&,
		bool& elemsSkipped,
		int& errorMask);

};

#endif // #ifdef odpKOdbToolset_h
