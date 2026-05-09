/* -*- mode: c++ -*- */
#ifndef odiCStepFrameDesc_h
#define odiCStepFrameDesc_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <cowListString.h>
#include <cowListFloat.h>
#include <omiBlkBitVect.h>
#include <omuPrimEnum.h>
//
// SECTION: Forward declarations
//
class omuPrimTuple;

//
// SECTION: Class definition
//
enum odiCStepDomainEnm
{
	odiC_TIME,
	odiC_FREQUENCY,
	odiC_MODAL,
	odiC_ARC_LENGTH
};

class odiCStepFrameDesc
{
public:
	odiCStepFrameDesc(const QString& m_stepName,
		const QString& m_stepDesc,
		float stepTime,
		float stepPeriod,
		float stepUserPeriod,
		odiCStepDomainEnm stepDomain,
		const QString& defaultFrameLabel,
		const cowListString& frameList,
		const cowListFloat& frameValues,
		const omiBlkBitVect& activeFrames,
		const bool userDefined = false);
	odiCStepFrameDesc(const odiCStepFrameDesc&);
	odiCStepFrameDesc();
	~odiCStepFrameDesc();

	odiCStepFrameDesc& operator=(const odiCStepFrameDesc&);

	bool operator==(const odiCStepFrameDesc&) const;
	bool operator!=(const odiCStepFrameDesc&) const;
	bool operator<(const odiCStepFrameDesc& rhs) const;
	bool operator>(const odiCStepFrameDesc& rhs) const;

	QString StepName() const { return m_stepName; }
	QString StepDesc() const { return m_stepDesc; }
	bool UserDefined() const { return m_userDefined; }
	float StepTotalTime() const { return m_totalTime; }
	float StepPeriod() const { return m_period; }
	float StepUserPeriod() const { return m_userPeriod; }
	odiCStepDomainEnm StepDomain() const { return m_domain; }

	const QString& DefaultFrame() const { return m_defaultFrame; }
	const cowListString& FrameList() const { return m_frameList; }
	const cowListFloat& FrameValues() const { return m_frameValues; }
	const omiBlkBitVect& ActiveFrames() const { return m_activeFrames; }

	int DefFrameId() const;

	// Methods for packing/unpacking a tuple.
	omuPrimTuple* PackTuple() const;
	static odiCStepFrameDesc UnpackTuple(omuPrimTuple& stepFrameTuple);

protected:

private:
	QString m_stepName; // 0, 0; 8, 1
	QString m_stepDesc; // 16, 2; 24, 3
	float m_totalTime; // 32, 8
	float m_period; // 36, 9
	float m_userPeriod; // 40, 10
	odiCStepDomainEnm m_domain; // 44, 11
	bool m_userDefined; // 48
	QString m_defaultFrame; // 56, 7; 64, 8
	cowListString m_frameList; // 72, 9; 80, 10
	cowListFloat m_frameValues; // 88, 11; 96, 12
	omiBlkBitVect m_activeFrames; // 104
};

//
// SECTION: Class definition for odiCStepFrameDescList
//
#include <cowList.h>
COWLIST_DECL(odiCStepFrameDesc, odiCStepFrameDescList);

#endif /* odiCStepFrameDesc_h */