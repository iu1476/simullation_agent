/* -*- mode: c++ -*- */
#ifndef visKDisplayGroupInstanceCat_h
#define visKDisplayGroupInstanceCat_h

//
// Begin Local Includes
//
#include <dgbKDisplayGroupInstanceCat.h>
#include <odpCEnums.h>
#include <odpCOdbPlotOptionsCTX.h>
#include <cowListInt.h>
#include <cowMap.h>
#include <omiBlkBitVect.h>

//
// SECTION: Forward Declarations
//
class visKSceneState;
class visKDisplayGroupInstance;
class dgbKDisplayGroup;
class visCPlotModeCTX;
class odpCDisplayCTX;
class bmeFEMElemList;
class bmeFEMNodeList;
class odmModel;

class visKPlotOptionsStruct
{
public:
	visKPlotOptionsStruct(
		odpCOdbPlotOptionsCTX _ctx,
		bool _lock
	) 
		:	plotOptionsCTX(_ctx),
			lock(_lock) 
	{

	}

	odpCOdbPlotOptionsCTX plotOptionsCTX;
	bool lock;
};

COWMAP_ITER_DECL(QString, visKPlotOptionsStruct, visKPlotOptionsMap);

//
// SECTION: Class definition
//

class visKDisplayGroupInstanceCat : public dgbKDisplayGroupInstanceCat
{
public:
	visKDisplayGroupInstanceCat(
		visKSceneState*,
		const odmModel* model,
		int stepIndex,
		bool userDefStep,
		const cowListInt& activeSectors,
		visKDisplayGroupInstanceCat* obj = 0);
	~visKDisplayGroupInstanceCat();

	virtual int StepIndex() const;
	virtual bool UserDefStep() const;

	bool IsValueBased() const { return isValueBased; }
	bool IsLocked() const;

	void Synchronize(int, bool);
	void SetUnlockedDGDisplay(const odpCDisplayCTX& displayCTX);
	void SetUnlockedDGContext(const visCPlotModeCTX& plotModeCTX);
	bool ComputeUpdateRequirements(bool& hasContour,
		bool& hasSymbol,
		bool& hasOrient,
		bool& useDeformedShape,
		bool& hasUndefAndDef,
		bool& useElemLabel,
		bool& useNodeLabel,
		bool& errorFaceLblsOnWireframe);

	//
	// Get a display group by index and name
	//
	const visKDisplayGroupInstance* Retrieve(int id) const
	{
		return (const visKDisplayGroupInstance*)(dgbKDisplayGroupInstanceCat::Retrieve(id));
	}

	const visKDisplayGroupInstance* Retrieve(const QString& name) const
	{
		return (const visKDisplayGroupInstance*)(dgbKDisplayGroupInstanceCat::Retrieve(name));
	}

	visKDisplayGroupInstance* GetInstance(int id)
	{
		return (visKDisplayGroupInstance*)(dgbKDisplayGroupInstanceCat::GetInstance(id));
	}

	// Create Display Group.
	int Create(dgbKDisplayGroup* displayGroup,
		float featureAngle,
		const odpCDisplayCTX* displayCTX = 0,
		const visCPlotModeCTX* plotModeCTX = 0);

	//
	// Update the display group
	// The existing Display Group (DG) Id is passed in so that the "Update"
	// method can check to see if any other objects
	// refer to this DG. If not, then this DG object is updated with
	// the values. If others refer to it, then a new DG object
	// is created.

	bool UpdateParameters(int stepIndex,
		bool userDefStep,
		const cowListInt& val);
	bool UpdateParameters(const cowListInt& val);
	void SetRecomputeAll();

	void UpdateEdges();

	void ResetDisplayEntity();
	void ResetSpecifiedEntity();

	bool DisplayInst(int piId) const;
	void DisplayInst(omiBlkBitVect& bitVect) const;

	bool DisplayClass(int piId,
		int classIndex) const;

	bool DisplayElement(int piId,
		int classIndex,
		int elemIndex) const;
	void DisplayElement(int piId,
		bmeFEMElemList& meshElement) const;
	void ActiveElements(int piId,
		bmeFEMElemList& elemList) const;

	void DisplayElement(bmeFEMElemList**) const;

	bool DisplayMeshElement(int piId,
		int meshElmId) const;

	bool DisplayNode(int piId,
		int nodeIndex,
		bool useSurf = false) const;
	void DisplayNode(int piId,
		bmeFEMNodeList& bitVect) const;

	bool ActiveNode(int piId,
		int nodeIndex) const;
	void ActiveNode(int piId,
		bmeFEMNodeList& actNds) const;
	void ActiveNode(bmeFEMNodeList**) const;

	void DisplayDatumCsysOdb(int instId, omiBlkBitVect&) const;
	void DisplayDatumCsysUser(int instId, omiBlkBitVect&) const;

	bool SpecifiedElement() const { return specifiedElement; }
	bool SpecifiedSurface() const { return specifiedSurface; }
	bool SpecifiedNode() const { return specifiedNode; }

	bool HasDisplayElement() const { return hasDisplayElement; }
	bool HasDisplaySurface() const { return hasDisplaySurface; }
	bool HasDisplayNode() const { return hasDisplayNode; }
	bool HasDisplayDatum() const { return hasDisplayDatum; }
	bool HasDisplayConstraint() const { return hasDisplayConstraint; }
	bool HasDisplayInst() const
	{
		return hasDisplayElement || hasDisplaySurface || hasDisplayNode || hasDisplayDatum || hasDisplayConstraint;
	}
	bool HasDisplayBody() const;

	bool ChangedDGs() const { return changedDGs; }
	bool ChangedInsts() const { return changedInsts; }
	bool ChangedClasses() const { return changedClasses; }

	void AddAssocElements();

	const visKSceneState* SceneState() const { return sceneState; }

	void FillContourCTX(odpCContourCTX&) const;
	void FillSymbolCTX(odpCSymbolCTX&) const;

	virtual bool IsCompatible(expDgTypeEnm) const;
	virtual void ClearAll();

	virtual dgbKDisplayGroup* InitializeDG();

	omuPrimitive* Summary() const;

	// trigger GUI to update
	void FireQuery() const;

	void ResetChangedDGs() { changedDGs = false; }
	unsigned int ModifyCount()const { return modifyCount; }
	void SetDisplayEntity(bool, bool, bool, bool, bool);

	void AllowUpdates(bool flag);
	void ForceUpdate();

protected:
	void DGChanged();
	void DGDeleted(int id);
	void DGRenamed();

	void SetSpecifiedEntity(bool, bool, bool);
	void SetEntityChanged(bool, bool);
	void ResetEntityChanged();

	QString ObserverName();

	virtual void SetLockInMap(const QString&, bool);

private:
	visKSceneState* sceneState; // 104, 13

	bool specifiedElement; // 112
	bool specifiedSurface; // 113
	bool specifiedNode; // 114
	bool hasDisplayElement; // 115
	bool hasDisplaySurface; // 116
	bool hasDisplayNode; // 117
	bool hasDisplayDatum; // 118
	bool hasDisplayConstraint; // 119

	bool changedDGs; // 120
	bool changedInsts; // 121
	bool changedClasses; // 122

	bool allowUpdates; // 123
	bool needsUpdate; // 124
	unsigned int modifyCount; // 128, 32

	const odmModel* m_model; // 136, 17

	// Step for this display group
	int m_stepIndex; // 144, 36
	bool m_userDefStep; // 148

	// map to keep track of all previously drawn dg instances
	visKPlotOptionsMap plotOptionsMap; // 152

	void UpdateDGInstances();

	// flag whether a leaf in a dg in value-based
	bool isValueBased; // 176
	void ComputeIsValueBased();
};

#endif // #ifdef visKDisplayGroupInstanceCat_h