#ifndef odpKFrame_h
#define odpKFrame_h

#include <resFrameShortcut.h>
#include <odmFrame.h>

class odpKScalarSet;

class odpKFrame : public odmFrame
{
public:
	odpKFrame(odmStep*, resFrameShortcut, int, bool);
	odpKFrame(odmStep*, const odpKFrame&);
	virtual ~odpKFrame();

public:
	ddbFrame constDdbFrame() const;
	const resFrame& constFrame() const;
	const resFrameShortcut& frameShortcut() const { return m_shortcut; }

public:
	virtual odmFrame* getAssociatedFrame();
	virtual bool rotateForCyclicSymmetry(odmDataSet*, const odmDataSet*, const g3dXForm&, bool, int, bool);
	virtual const odmDataSet* createEmptyDataSet(const odmVariableRef&);
	virtual const odmDataSet* extractNodalField(const odmVariableRef&, bool, bool);
	virtual const odmDataSet* createElementDataSet(const odmVariableRef&, bool, const odmDataSet*, const bmeFEMElemList*);
	virtual const odmDataSet* extractSurfaceField(const odmVariableRef&);
	virtual const odmDataSet* extractVectorSurfaceField(const odmVariableRef&);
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
	virtual const odmDataSet* createXFEMDataSets(const odmVariableRef&, bool, bool, bool);
	virtual const odmDataSet* createNforcDataSet(const odmVariableRef&);
	virtual bool setRotationQuat(const odmDataSet*, int, const odmVector&, float[4]);

private:
	const odmDataSet* createElementDataSet(const odmVariableRef&);
	const odmDataSet* createRMSDataSet(const odmVariableRef&, bool, const odpKScalarSet*, const bmeFEMElemList*);

private:
	resFrameShortcut m_shortcut; // 256
};


#endif