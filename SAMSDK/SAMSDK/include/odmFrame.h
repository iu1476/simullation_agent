#ifndef odmFrame_h
#define odmFrame_h

#include <utlBtreeString2Int.h>
#include <g3dXForm.h>
#include <odmDataSet.h>

class odmStep;
class odmTransformData;

class odmFrame
{
public:
	odmFrame(odmStep*, int, bool);
	odmFrame(odmStep*, const odmFrame&);
	virtual ~odmFrame();

public:
	const odmStep* constGetStep() const { return m_step; }
	odmStep* getStep() { return m_step; }

public:
	utlBtreeString2Int& RawVarDescMap(int&);

	const odmBaseDataSet* constGetBaseDataSet(const odmKeyRef&) const;
	const odmDataSet* constGetDataSet(const odmVariableRef&) const;
	bool getDataSetRange(const odmVariableRef&, const bmeFEMListSet*, odmDataSetRange&) const;

	const odmBaseDataSet* constGetAssociatedBaseSet(const odmKeyRef&) const;
	const odmDataSet* constGetAssociatedSet(const odmVariableRef&) const;

public:
	void holdDataSet(const odmKeyRef&);
	void releaseDataSet(const odmKeyRef&);
	const odmDataSet* createDataSet(const odmVariableRef&, bool, bool, bool);

public:
	virtual odmFrame* getAssociatedFrame() = 0;
	virtual bool rotateForCyclicSymmetry(odmDataSet*, const odmDataSet*, const g3dXForm&, bool, int, bool) = 0;
	virtual const odmDataSet* createEmptyDataSet(const odmVariableRef&) = 0;
	virtual const odmDataSet* extractNodalField(const odmVariableRef&, bool, bool) = 0;
	virtual const odmDataSet* createElementDataSet(const odmVariableRef&, bool, const odmDataSet*, const bmeFEMElemList*) = 0;
	virtual const odmDataSet* extractSurfaceField(const odmVariableRef&) = 0;
	virtual const odmDataSet* extractVectorSurfaceField(const odmVariableRef&) = 0;
	virtual void loadBcMasks(uint*&, uint*&);
	virtual bool hasBCs();

	virtual void defaultPrimaryVariable(
		QString& varLabel, 
		resOutputPositionEnm outpos = res_UNDEFINED_POSITION,
		resDataTypeEnm dataTye = res_ENUMERATION, 
		bool tf = true
	) const;

	virtual void defaultDeformedVariable(
		QString& varLabel,
		resOutputPositionEnm outpos = res_UNDEFINED_POSITION,
		resDataTypeEnm dataTye = res_ENUMERATION
	) const;

	virtual void generateTransformData(odmTransformData*);
	virtual void insertDataSet(const odmKeyRef&, odmBaseDataSet*);
	virtual void removeDataSet(const odmKeyRef&);
	virtual void buildFrameLabel();
	virtual void buildVariableDesc();
	virtual const odmDataSet* createXFEMDataSets(const odmVariableRef&, bool, bool, bool) = 0;
	virtual const odmDataSet* createNforcDataSet(const odmVariableRef&) = 0;
	virtual bool setRotationQuat(const odmDataSet*, int, const odmVector&, float[4]);

public:
	void loadVarDesc() const;

public:
	int getFramId() const { return m_frameId; }

	QString nodalForceVarKey() const { return m_nodalForceVarKey; }
	QString stressVarKey() const { return m_stressVarKey; }
	QString heatFluxVarKey() const { return m_heatFluxVarKey; }
	QString sectionForceVarKey() const { return m_sectionForceVarKey; }
	QString sectionMomentVarKey() const { return m_sectionMomentVarKey; }
	QString connectorOrientVarKey() const { return m_connectorOrientVarKey; }
	QString getFrameLabel() const;
	
	bool isDummyFrame() const { return m_isDummyFrame; }
	float getTime() const { return m_time; }
	int getIncrementNumber() const { return m_incrementNumber; }

	const utlBtreeString2Int& getAssocVarMap() const { return m_assocVarMap; }

protected:
	odmStep* m_step; // 8, 1
	int m_frameId; // 16, 4
	odmKeyRefDSTree m_datasetMap; // 24
	QString m_nodalForceVarKey; // 48, 6; 56, 7
	QString m_stressVarKey; // 64, 8; 72, 9
	QString m_heatFluxVarKey; // 80, 10; 88, 11
	QString m_sectionForceVarKey; // 96, 12; 104, 13
	QString m_sectionMomentVarKey; // 112, 14; 120, 15
	QString m_connectorOrientVarKey; // 128, 16; 136, 17
	QString m_frameLabel; // 144, 18; 152, 19

	bool m_isVarDescLoaded; // 160
	bool m_isDummyFrame; // 161

	float m_time; // 164, 41;
	int m_incrementNumber; // 168, 42
	utlBtreeString2Int m_rawVarDescMap; // 176
	int m_numVarDesc; // 228, 57
	utlBtreeString2Int m_assocVarMap; // 240
};

#endif