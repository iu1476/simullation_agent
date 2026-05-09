#ifndef odmInstance_h
#define odmInstance_h

#include <utlBtreeString2Int.h>
#include <utlBtreeInt2Ptr.h>
#include <omiBlkBitVect.h>
#include <omuVarrayPtr.h>
#include <g3dXForm.h>
#include <odpCEnums.h>
#include <odmRegion.h>

class g3dStorage;
class ptoCPartAttributeList;
class bmeFEMNodeList;
class odmModel;
class odmSurfaceRegion;
class odmVariableRef;
class odmMesh;
class odmStep;
class odmDataSet;
class odmVectorSetRange;
class odmDisplayBody;

class odmInstance
{
public:
	odmInstance(
		odmModel*,
		const QString& path,
		const QString& name,
		int datumId,
		int sectorId,
		bool,
		const odmInstance*,
		odmMesh*,
		const g3dXForm&,
		bool,
		bool,
		int
	);

	virtual ~odmInstance();

public:
	odmModel* getOdmModel() { return m_model; }
	const odmModel* constGetOdmModel() const { return m_model; }
	const QString& datumInstPath() const { return m_path; }
	const QString& datumInstName() const { return m_name; }
	int getDatumIndex() const { return m_datumId; }
	int getSectorIndex() const { return m_sectorIdx; }
	const odmInstance* referenceInst() const { return m_reference; }

public:
	const odmMesh* constMesh() const { return m_mesh; }
	const g3dXForm& instanceXForm() const { return m_xForm; }
	const odmDataSet* constGetOriginalCoord() const { return m_originalCoords; }
	const odmDataSet* constGetBaseCoord(int) const;
	const odmDataSet* constGetBaseCoord(QString) const;

	const odmRegion* getDefaultRegion() const;
	odmRegion* getRegion(const odmRegionKeyRef&);
	const odmRegion* constGetRegion(const odmRegionKeyRef&) const;

public:
	void createDataSet(
		int stepIdx,
		bool iseUserStep,
		int frameIdx,
		const odmVariableRef&,
		bool,
		bool
	);
	
	void createEmptyDataSet(
		int stepIdx,
		bool isUserStep,
		int frameIdx,
		const odmVariableRef&
	);

	const odmRegion* createRegion(const odmRegionKeyRef&, const odmInstanceRegions&);

public:
	bool getCoordRange(int stepIdx, int frameIdx, const bmeFEMNodeList&, odmVectorSetRange&) const;

public:
	void processBaseCoords();

public:
	virtual void getScopedNodeInfo(const int*, int, QString&);
	virtual void getScopedNodeInfo(int, QString&);
	virtual void getScopedNodeInfo(int, QString&, int&);
	virtual void getScopedNodeInfo(int, g3dStorage&);
	virtual void RemoveNonActiveClasses(const QString&, int, bool, omiBlkBitVect&);
	// todo, constSetDataList();
	virtual void InitConstraintBits(odpCConstraintEnm, int, omiBlkBitVect&);
	virtual void BustConstrNamesToVec(const cowListString&, odpCConstraintEnm, omiBlkBitVect&);
	virtual void GetMaterialAssignVect(const cowListString&, omiBlkBitVect&);
	virtual void GetSectionAssignVect(const cowListString&, omiBlkBitVect&);
	// todo
	virtual void GetElemSetVect(const cowListString& setList, omiBlkBitVect& bvec) const;
	// todo
	virtual void extractInstRegion(bmeFEMNodeList**, bmeFEMElemList**) const;
	// todo
	virtual void processThickShellCoords(float, float, const odmRegionKeyRef&);
	virtual void processScopedDataDeform(int, bool, int, const odmVariableRef&);
	virtual void setStackDirection();
	// todo
	virtual void readSectAssign();
	virtual void readBeamOrient();

public:
	virtual int createSteps() = 0;
	const utlBtreeString2Int& odbStepMap() const { return m_odbStepMap; }
	int getNumSteps(bool tf) const;
	bool hasStep(int stepIndex, bool tf) const;
	const odmStep* constGetStep(int stepIndex, bool tf) const;
	const odmStep* constGetStep(QString key, bool tf) const;
	odmStep* getStep(int stepIndex, bool tf);
	odmStep* getStep(QString key, bool tf);
	int findStep(const QString& stepName, bool isUserStep) const;
	int getOptimizationStepId() const { return m_optimizationStepId; }

public:
	int consGetNumThickShellRegions() const { return m_numThickShellRegions; }

public:
	void setObjId(int&);
	int getObjId() const { return m_objId; }
	int numSectionAssigns() const { return m_numSectionAssigns; }
	bool isAssemblyInstance() const { return m_isAssemblyInstance; }
	bool hasInstanceData() const { return !m_isAssemblyInstance || m_isModelInstance; }
	bool isRootAssembly() const { return m_isRootAssembly; }
	bool hasScopedNodeData() const { return m_hasScopedNodeData; }
	bool hasNonActiveClasses() const { return m_hasNonActiveClasses; }

public:
	void update();

public:

	const ptoCPartAttributeList* GetSectAssignCntr()
	{
		if (!m_sectionAssigns)
			readSectAssign();
		return m_sectionAssigns;
	}

	const ptoCPartAttributeList* GetBeamOrientation()
	{
		if (!m_beamOrientations)
			readBeamOrient();
		return m_beamOrientations;
	}

	bool isDisplayBody() const { return m_DisplayBody != 0; }

protected:

	odmModel* m_model; // 8, 1
	const odmInstance* m_reference; // 16, 2
	QString m_path; // 24, 3; 32, 4
	QString m_name; // 40, 5; 48, 6
	int m_datumId; // 56, 14
	int m_sectorIdx; // 60, 15
	odmMesh* m_mesh; // 64, 8
	g3dXForm m_xForm; // 72, 

	utlBtreeString2Int m_odbStepMap; // 136, 17
	omuVarrayPtr m_odbSteps; // 152
	utlBtreeString2Int m_userStepMap; // 184
	omuVarrayPtr m_userSteps; // 200
	
	utlBtreeString2Int m_baseCoordMap; // 232
	omuVarrayPtr m_baseCoords; // 248
	int m_numStepCoordsProcessed; // 280, 70
	odmDataSet* m_originalCoords; // 288, 36

	utlBtreeInt2Ptr m_bottomThickShellCoords; // 296
	utlBtreeInt2Ptr m_topThickShellCoords; // 320
	int* m_thickShellRegions; // 344, 43
	int m_numThickShellRegions; // 352, 88

	odmSurfaceRegion* m_surfaceRegion;  // 464, 58
	odmRegionTree m_regions; // 472

	int m_numSectionAssigns; // 496, 124
	const ptoCPartAttributeList* m_sectionAssigns; // 504, 63
	const ptoCPartAttributeList* m_beamOrientations; // 512, 64
	odmDisplayBody* m_DisplayBody; // 520, 65

	bool m_isStepCoordProcessed; // 528
	bool m_isAssemblyInstance; // 529
	bool m_isModelInstance; // 530

	bool m_isRootAssembly; // 531
	bool m_hasScopedNodeData; // 532
	bool m_hasNonActiveClasses; // 533
	bool m_hasStackDirUnset; // 534

	int m_optimizationStepId; // 536, 134
	int m_objId; // 540, 135
};

#endif