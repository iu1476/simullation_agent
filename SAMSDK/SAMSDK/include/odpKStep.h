#ifndef odpKStep_h
#define odpKStep_h

#include <resStepShortcut.h>
#include <resFrameShortcut.h>
#include <odmStep.h>

class ddbSterp;

class odpKStep : public odmStep
{
public:
	odpKStep(odmInstance*, const odpKStep&);
	odpKStep(odmInstance*, resStepShortcut, bool, int);
	virtual ~odpKStep();

public:
	ddbStep constDdbStep() const;
	const resStep& constResStep() const;
public:
	odmFrame* getFrame(const resFrameShortcut&);

public:
	virtual int appendFrames();
	virtual void processBaseCoords();
	virtual void processCaxaCoords();
	virtual void processBaseRotations();
	virtual void processBeamNormals();
	virtual const odmDataSet* getShapeOptCoords(const odmStep*, int) const;

public:
	virtual void releaseFrame(int);
	virtual odmVariable* createAssociatedVariable(const odmVariableRef&, int);
	virtual bool setRotationQuat(int, float[4]);

public:
	virtual void defaultStepPeriod();

	void processExcludedElems();

private:
	resStepShortcut m_shortcut; // 248, 31

};

#endif // !odpKStep_h
