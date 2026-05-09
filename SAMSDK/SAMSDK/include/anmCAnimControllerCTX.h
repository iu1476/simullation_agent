/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: anmCAnimControllerCTX.h
// 
// Description:
//
// 
//

#ifndef anmCAnimControllerCTX_h
#define anmCAnimControllerCTX_h

//
// SECTION: System includes
//
#include <QString>
//
// Begin Local Includes
//
#include <anmCEnums.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

class anmCAnimControllerCTX
{
public:
	anmCAnimControllerCTX();
	anmCAnimControllerCTX(const anmCAnimControllerCTX& context);
	~anmCAnimControllerCTX();

	const anmCAnimControllerCTX& operator=(const anmCAnimControllerCTX& context);
	bool operator==(const anmCAnimControllerCTX&) const;
	bool operator!=(const anmCAnimControllerCTX&) const;

	void SetTimerInstalled(const bool value) { m_timerInstalled = value; }
	void SetType(const anmCAnimType value) { m_type = value; }
	void SetStartTime(const unsigned int st) { m_startTime = st; }
	void SetEndTime(const unsigned int et) { m_endTime = et; }
	void SetForward(const bool value) { m_forward = value; }
	void SetState(const anmCAnimState value) { m_state = value; }

	void SetCurrentModelTime(float time) { m_currentModelTime = time; }
	void SetCurrentFrameIdx(int idx) { m_currentFrameIdx = idx; }
	void SetCurrentFrameIncr(int incr) { m_currentFrameIncr = incr; }
	void SetMinModelTime(float time) { m_minModelTime = time; }
	void SetMaxModelTime(float time) { m_maxModelTime = time; }
	void SetNumActiveFrames(int num) { m_numActiveFrames = num; }
	void SetStartFrame(int num) { m_startFrame = num; }

	bool TimerInstalled() const { return m_timerInstalled; }
	anmCAnimType Type() const { return m_type; }
	unsigned int StartTime() const { return m_startTime; }
	unsigned int EndTime() const { return m_endTime; }
	bool Forward() const { return m_forward; }
	anmCAnimState State() const { return m_state; }

	float CurrentModelTime() const { return m_currentModelTime; }
	int CurrentFrameIdx() const { return m_currentFrameIdx; }
	int CurrentFrameIncr() const { return m_currentFrameIncr; }
	float MinModelTime() const { return m_minModelTime; }
	float MaxModelTime() const { return m_maxModelTime; }
	int NumActiveFrames() const { return m_numActiveFrames; }
	int StartFrame() const { return m_startFrame; }

protected:

private:

	// - type is the animation type. Value is ScaleFactor or TimeHistory
	// - forward indicates whether the animation frames are incrementing or
	// decrementing when the mode is set to Swing.
	// - state is the animation state. Value is Play or Stop
	// - timerInstalled indicates that the rate of animation has been computed
	// based on the value of frameRate

	bool m_timerInstalled; // 0
	bool m_forward; // 1
	anmCAnimState m_state; // 4, 1
	anmCAnimType m_type; // 8, 2
	unsigned int m_startTime; // 12, 3
	unsigned int m_endTime; // 16, 4 DNOTE: In clock-ticks 
	//(i.e. divide by CLK_TCK for seconds)

	int m_startFrame; // 20, 5
	int m_numActiveFrames; // 24, 6
	int m_currentFrameIdx; // 28, 7
	int m_currentFrameIncr; // 32, 8
	float m_currentModelTime; // 36, 9
	float m_minModelTime; // 40, 10
	float m_maxModelTime; // 44, 11
};

#endif /* anmCAnimControllerCTX_h */