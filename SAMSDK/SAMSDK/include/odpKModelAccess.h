#ifndef odpKModelAccess_h
#define odpKModelAccess_h

#include <ddbModel.h>
#include <odmModelAccess.h>

class odpKModelAccess : public odmModelAccess
{
public:
	odpKModelAccess(const odiKModelShortcut&);
	virtual ~odpKModelAccess();

public:
	virtual omuPrimitive* getAsPrimitive() const;

	virtual void buildStepData(odiCStepFrameDescList&);

	virtual const rgnCSetData* ConstSetData(const QString&, resSetTypeEnm) const;
	virtual void getStepLabel(int stepIndex, bool userStep, QString& stepLabel) const;
	virtual void getStepDescription(int stepIndex, bool userStep, QString& stepDescription) const;

private:
	odiKModelShortcut m_shortcut; // 224, 28
	ddrModelShortcut m_msc; // 256, 32
	ddbModel m_ddbModel; // 288

};

#endif